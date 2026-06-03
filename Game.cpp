#include "Game.h"

Game::Game() : name(""), sizeGB(0) {}

Game::Game(const std::string& name, int sizeGB)
    : name(name), sizeGB(sizeGB) {}

std::string Game::getName() const { return name; }
int Game::getSize() const { return sizeGB; }

void Game::setName(const std::string& n) { name = n; }
void Game::setSize(int s) { sizeGB = s; }

bool Game::operator==(const Game& other) const {
    return name == other.name;
}

std::ostream& operator<<(std::ostream& os, const Game& g) {
    os << g.name << " (" << g.sizeGB << " GB)";
    return os;
}

std::string Game::serialize() const {
    return std::to_string(sizeGB) + "," + name;
}
