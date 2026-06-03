#pragma once
#include "Game.h"
#include "OwnedGame.h"
#include "GameCollection.h"
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

/**
 * @brief Utility class for file I/O operations.
 *        Association relationship with GameCollection<T>.
 */
class FileManager {
public:
    /**
     * @brief Load games from a CSV file (size,name per line).
     * @return true on success, false on file error.
     */
    static bool loadGames(const std::string& filepath, GameCollection<Game>& col) {
        std::ifstream file(filepath);
        if (!file.is_open()) return false;
        col.clear();
        std::string line;
        while (std::getline(file, line)) {
            if (line.empty()) continue;
            std::istringstream ss(line);
            std::string token;
            if (!std::getline(ss, token, ',')) continue;
            int size = std::stoi(token);
            std::string name;
            if (!std::getline(ss, name)) continue;
            col.add(Game(name, size));
        }
        return true;
    }

    /**
     * @brief Load owned games from a CSV file.
     */
    static bool loadOwnedGames(const std::string& filepath, GameCollection<OwnedGame>& col) {
        std::ifstream file(filepath);
        if (!file.is_open()) return false;
        col.clear();
        std::string line;
        while (std::getline(file, line)) {
            if (line.empty()) continue;
            std::istringstream ss(line);
            std::string token;
            if (!std::getline(ss, token, ',')) continue;
            int size = std::stoi(token);
            std::string name;
            if (!std::getline(ss, name)) continue;
            col.add(OwnedGame(name, size));
        }
        return true;
    }

    /**
     * @brief Save a GameCollection to a CSV file.
     */
    template <typename T>
    static bool saveCollection(const std::string& filepath, const GameCollection<T>& col) {
        std::ofstream file(filepath);
        if (!file.is_open()) {
            std::cerr << "Error: cannot open '" << filepath << "' for writing.\n";
            return false;
        }
        for (const auto& item : col)
            file << item.serialize() << "\n";
        return true;
    }
};
