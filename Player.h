#pragma once
#include <string>
#include <SFML/Graphics.hpp>
#include "NPC.h"

class Player : public NPC {
public:
    Player();
    Player(const Player& s); // copy constructor
    Player(std::string filepath); // constructor that takes a sprite
    virtual ~Player();
    virtual void update(const float& dt);

    void selectCharacter(int character); // NEW LINE

    sf::FloatRect getPlayerFeetBounds();

protected:
    static constexpr sf::Keyboard::Key controls[9] = {
        sf::Keyboard::W, // Player UP
        sf::Keyboard::S, // Player Down
        sf::Keyboard::A, // Player Left
        sf::Keyboard::D, // Player Right
        sf::Keyboard::Num1,
        sf::Keyboard::Num2,
        sf::Keyboard::Num3,
        sf::Keyboard::Num4,
        sf::Keyboard::T // DEBUG COMMAND MUST BE DELETED BEFORE SUBMISSION
    };

    sf::Vector2f oldPos = getPosition();
};