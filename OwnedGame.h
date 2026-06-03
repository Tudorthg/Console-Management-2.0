#pragma once
#include "Game.h"
#include <ctime>

/**
 * @brief Derived class representing a game owned by the user.
 *        Inherits from Game and adds a purchase timestamp.
 *        Relationship: OwnedGame IS-A Game (inheritance).
 */
class OwnedGame : public Game {
private:
    std::time_t purchaseDate;

public:
    OwnedGame();
    OwnedGame(const std::string& name, int sizeGB);
    OwnedGame(const Game& base);
    ~OwnedGame() override = default;

    std::time_t getPurchaseDate() const;
    std::string getPurchaseDateStr() const;

    // Override operator<< behavior via serialize
    std::string serialize() const override;

    friend std::ostream& operator<<(std::ostream& os, const OwnedGame& og);
};
