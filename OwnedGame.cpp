#include "OwnedGame.h"
#include <sstream>
#include <iomanip>

OwnedGame::OwnedGame() : Game(), purchaseDate(std::time(nullptr)) {}

OwnedGame::OwnedGame(const std::string& name, int sizeGB)
    : Game(name, sizeGB), purchaseDate(std::time(nullptr)) {}

OwnedGame::OwnedGame(const Game& base)
    : Game(base), purchaseDate(std::time(nullptr)) {}

std::time_t OwnedGame::getPurchaseDate() const { return purchaseDate; }

std::string OwnedGame::getPurchaseDateStr() const {
    std::tm* tm_info = std::localtime(&purchaseDate);
    std::ostringstream oss;
    oss << std::put_time(tm_info, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

std::string OwnedGame::serialize() const {
    return std::to_string(sizeGB) + "," + name;
}

std::ostream& operator<<(std::ostream& os, const OwnedGame& og) {
    os << og.name << " (" << og.sizeGB << " GB) [Owned since: "
       << og.getPurchaseDateStr() << "]";
    return os;
}
