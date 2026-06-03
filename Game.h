#pragma once
#include <string>
#include <iostream>

/**
 * @brief Base class representing a game with a name and size.
 */
class Game {
protected:
    std::string name;
    int sizeGB;

public:
    Game();
    Game(const std::string& name, int sizeGB);
    virtual ~Game() = default;

    // Getters
    std::string getName() const;
    int getSize() const;

    // Setters
    void setName(const std::string& name);
    void setSize(int sizeGB);

    // Operator overloading
    bool operator==(const Game& other) const;
    friend std::ostream& operator<<(std::ostream& os, const Game& g);

    virtual std::string serialize() const;
};
