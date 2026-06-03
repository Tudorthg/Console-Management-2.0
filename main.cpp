/**
 * @file main.cpp
 * @brief Game Console - Library & Store Management
 *
 * A C++ application that simulates a game store/library system.
 * All interaction is via command-line arguments (no std::cin).
 *
 * Usage:
 *   ./gamestore view_store
 *   ./gamestore view_library
 *   ./gamestore buy <game_name>
 *   ./gamestore remove <game_name>
 *   ./gamestore search <game_name>
 *   ./gamestore sort_by_size
 *   ./gamestore total_size
 *
 * Classes used:
 *   - Game          : base class (name, size)
 *   - OwnedGame     : derived from Game (adds purchase date)
 *   - GameCollection<T> : template container (STL vector)
 *   - FileManager   : static utility for file I/O
 */

#include <iostream>
#include <string>
#include <algorithm>
#include <numeric>
#include <iomanip>

#include "Game.h"
#include "OwnedGame.h"
#include "GameCollection.h"
#include "FileManager.h"
#include "Colors.h"

// ── File paths ─────────────────────────────────────────────────────────────
static const std::string STORE_FILE   = "store.txt";
static const std::string LIBRARY_FILE = "library.txt";

// ── Helpers ────────────────────────────────────────────────────────────────

void printHeader(const std::string& title) {
    std::cout << "\n--- " << title << " ---\n";
}

void printUsage(const char* prog) {
    printHeader("Game Console - Help");
    std::cout << Color::CYAN << "Usage:\n" << Color::RESET;
    std::cout << "  " << prog << " view_store\n";
    std::cout << "  " << prog << " view_library\n";
    std::cout << "  " << prog << " buy <game_name>\n";
    std::cout << "  " << prog << " remove <game_name>\n";
    std::cout << "  " << prog << " search <game_name>\n";
    std::cout << "  " << prog << " sort_by_size\n";
    std::cout << "  " << prog << " total_size\n";
}

// ── Commands ───────────────────────────────────────────────────────────────

/**
 * @brief Display all games available in the store.
 */
void cmdViewStore() {
    GameCollection<Game> store;
    if (!FileManager::loadGames(STORE_FILE, store)) {
        std::cerr << Color::RED << "Error: cannot open '" << STORE_FILE << "'.\n" << Color::RESET;
        return;
    }
    printHeader("Available Games in Store");
    int idx = 1;
    for (const auto& g : store) {
        std::cout << "  " << Color::YELLOW << std::setw(2) << idx++ << ". " << Color::RESET
                  << Color::CYAN << std::left << std::setw(22) << g.getName() << Color::RESET
                  << Color::GREEN << std::right << std::setw(4) << g.getSize() << " GB\n" << Color::RESET;
    }
    std::cout << "\n  Total: " << store.count() << " game(s).\n";
}

/**
 * @brief Display all games in the user's library.
 */
void cmdViewLibrary() {
    GameCollection<OwnedGame> library;
    FileManager::loadOwnedGames(LIBRARY_FILE, library);
    printHeader("Your Library");
    if (library.empty()) {
        std::cout << Color::RED << "  Your library is empty.\n" << Color::RESET;
        return;
    }
    int idx = 1;
    for (const auto& g : library) {
        std::cout << "  " << Color::YELLOW << std::setw(2) << idx++ << ". " << Color::RESET
                  << Color::GREEN  << std::left << std::setw(22) << g.getName() << Color::RESET
                  << Color::YELLOW << std::right << std::setw(4) << g.getSize() << " GB\n" << Color::RESET;
    }
    std::cout << "\n  Total: " << library.count() << " game(s).\n";
}

/**
 * @brief Purchase a game from the store and add it to the library.
 * @param gameName Name of the game to buy.
 */
void cmdBuy(const std::string& gameName) {
    GameCollection<Game> store;
    if (!FileManager::loadGames(STORE_FILE, store)) {
        std::cerr << Color::RED << "Error: cannot open store file.\n" << Color::RESET;
        return;
    }

    GameCollection<OwnedGame> library;
    FileManager::loadOwnedGames(LIBRARY_FILE, library);

    // Check already owned
    if (library.contains(gameName)) {
        std::cout << Color::RED << "You already own '" << Color::RESET
                  << Color::GREEN << gameName << Color::RESET
                  << Color::RED << "' in your library.\n" << Color::RESET;
        return;
    }

    // Find in store
    const Game* found = store.find(gameName);
    if (!found) {
        std::cout << Color::RED << "Game '" << gameName << "' not found in store.\n" << Color::RESET;
        return;
    }

    OwnedGame og(*found);
    library.add(og);
    FileManager::saveCollection(LIBRARY_FILE, library);
    std::cout << Color::GREEN << "'" << gameName << "' added to your library!\n" << Color::RESET;
}

/**
 * @brief Remove a game from the library.
 * @param gameName Name of the game to remove.
 */
void cmdRemove(const std::string& gameName) {
    GameCollection<OwnedGame> library;
    FileManager::loadOwnedGames(LIBRARY_FILE, library);

    if (!library.contains(gameName)) {
        std::cout << Color::RED << "Game '" << gameName << "' not found in your library.\n" << Color::RESET;
        return;
    }

    library.remove(gameName);
    FileManager::saveCollection(LIBRARY_FILE, library);
    std::cout << Color::GREEN << "'" << gameName << "' removed from your library.\n" << Color::RESET;
}

/**
 * @brief Search for a game in both store and library.
 * @param gameName Name to search for.
 */
void cmdSearch(const std::string& gameName) {
    GameCollection<Game> store;
    FileManager::loadGames(STORE_FILE, store);
    GameCollection<OwnedGame> library;
    FileManager::loadOwnedGames(LIBRARY_FILE, library);

    printHeader("Search: " + gameName);

    const Game* inStore = store.find(gameName);
    if (inStore)
        std::cout << Color::CYAN << "  [STORE]   " << Color::RESET << *inStore << "\n";
    else
        std::cout << Color::RED << "  Not found in store.\n" << Color::RESET;

    const OwnedGame* inLib = library.find(gameName);
    if (inLib)
        std::cout << Color::GREEN << "  [LIBRARY] " << Color::RESET << *inLib << "\n";
    else
        std::cout << Color::RED << "  Not in your library.\n" << Color::RESET;
}

/**
 * @brief Display library sorted by size (ascending).
 */
void cmdSortBySize() {
    GameCollection<OwnedGame> library;
    FileManager::loadOwnedGames(LIBRARY_FILE, library);
    printHeader("Library - Sorted by Size");
    if (library.empty()) {
        std::cout << Color::RED << "  Library is empty.\n" << Color::RESET;
        return;
    }

    // Copy to vector, sort, display
    auto items = library.getAll();
    std::sort(items.begin(), items.end(),
              [](const OwnedGame& a, const OwnedGame& b) {
                  return a.getSize() < b.getSize();
              });

    int idx = 1;
    for (const auto& g : items) {
        std::cout << "  " << Color::YELLOW << std::setw(2) << idx++ << ". " << Color::RESET
                  << Color::GREEN  << std::left << std::setw(22) << g.getName() << Color::RESET
                  << Color::YELLOW << std::right << std::setw(4) << g.getSize() << " GB\n" << Color::RESET;
    }
}

/**
 * @brief Display total disk space used by the library.
 */
void cmdTotalSize() {
    GameCollection<OwnedGame> library;
    FileManager::loadOwnedGames(LIBRARY_FILE, library);

    const auto& all = library.getAll();
    int total = std::accumulate(all.begin(), all.end(), 0,
        [](int sum, const OwnedGame& g) { return sum + g.getSize(); });

    std::cout << "\n  Total library size: "
              << Color::YELLOW << total << " GB" << Color::RESET << "\n";
}

// ── Entry point ────────────────────────────────────────────────────────────

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage(argv[0]);
        return 0;
    }

    std::string cmd = argv[1];

    if (cmd == "view_store") {
        cmdViewStore();
    } else if (cmd == "view_library") {
        cmdViewLibrary();
    } else if (cmd == "buy") {
        if (argc < 3) {
            std::cerr << Color::RED << "Usage: " << argv[0] << " buy <game_name>\n" << Color::RESET;
            return 1;
        }
        cmdBuy(argv[2]);
    } else if (cmd == "remove") {
        if (argc < 3) {
            std::cerr << Color::RED << "Usage: " << argv[0] << " remove <game_name>\n" << Color::RESET;
            return 1;
        }
        cmdRemove(argv[2]);
    } else if (cmd == "search") {
        if (argc < 3) {
            std::cerr << Color::RED << "Usage: " << argv[0] << " search <game_name>\n" << Color::RESET;
            return 1;
        }
        cmdSearch(argv[2]);
    } else if (cmd == "sort_by_size") {
        cmdSortBySize();
    } else if (cmd == "total_size") {
        cmdTotalSize();
    } else {
        std::cerr << Color::RED << "Unknown command: " << cmd << "\n" << Color::RESET;
        printUsage(argv[0]);
        return 1;
    }

    return 0;
}
