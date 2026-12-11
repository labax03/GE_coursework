#include "Player.h"
#include <iostream>
#include <string>
#include <SFML/Graphics.hpp>
#include "parameters.h"

Player::Player() : NPC() {}; // default constructor 

Player::Player(const Player& s) : NPC(s) {} // copy constuctor,

Player::Player(std::string filepath) : NPC(filepath) {}

sf::FloatRect Player::getPlayerFeetBounds() {
    sf::FloatRect spriteBounds = getGlobalBounds();

    return sf::FloatRect(
        spriteBounds.left + 16.f,      // move inward
        spriteBounds.top + 52.f,       // near bottom
        32.f,                          // width
        12.f                           // height
    );
}

void Player::update(const float& dt) {
    oldPos = getPosition();
    row = 4;
    if (sf::Keyboard::isKeyPressed(controls[0])) { // UP
        move(0.f, -3.f);
        row = 3;
    }
    if (sf::Keyboard::isKeyPressed(controls[1])) { // DOWN
        move(0.f, 3.f);
        row = 2;
    }

    if (sf::Keyboard::isKeyPressed(controls[2])) { // LEFT
        move(-3.f, 0.f);
        row = 0;
    }

    if (sf::Keyboard::isKeyPressed(controls[3])) { // RIGHT
        move(3.f, 0.f);
        row = 1;
    }


    for (const auto& rect : Parameters::collisionRects)
    {
        if (getPlayerFeetBounds().intersects(rect))
        {
            setPosition(oldPos);
            break;
        }
    }

    for (const auto& rect : Parameters::boundaryRects)
    {
        if (getPlayerFeetBounds().intersects(rect))
        {
            setPosition(oldPos);
            return;
        }
    }

    animationTimer += dt;

    if (animationTimer >= Parameters::animationSpeed) {
        animationTimer -= Parameters::animationSpeed;
        Parameters::currentFrame++;
        if (Parameters::currentFrame >= 8 || Parameters::currentFrame >= 4 && row == 4) {
            Parameters::currentFrame = 0;
        }
    }

    setTextureRect(
        sf::IntRect(
            Parameters::currentFrame * Parameters::FRAME_WIDTH,
            row * Parameters::FRAME_HEIGHT,
            Parameters::FRAME_WIDTH,
            Parameters::FRAME_HEIGHT
        )
    );
}

Player::~Player() = default;

void Player::selectCharacter(int character)
{
    switch (character)
    {
    case 0:
        // Skoch
        setTexture(Parameters::orcTexture);
        setScale(1.5f, 1.25f);
        loadStats("orc");
        break;

    case 1:
        // Davequavious
        setTexture(Parameters::davequaviousTexture);
        setScale(1.f, 1.f);
        loadStats("davequavious");
        break;

    case 2:
        // Fairy
        setTexture(Parameters::elfTexture);
        setScale(1.5f, 1.25f);
        loadStats("elf");
        break;

    case 3:
        // Dark Elf
        setTexture(Parameters::knightTexture);
        setScale(1.5f, 1.25f);
        loadStats("knight");
        break;

    default:
        return;
    }
    std::cout << "\nSelected hero stats:" << std::endl;
    std::cout << "HP: " << getHP() << std::endl;
    std::cout << "MP: " << getMP() << std::endl;
    std::cout << "STR: " << getAttribute(0) << std::endl;
    std::cout << "END: " << getAttribute(1) << std::endl;
    std::cout << "DEX: " << getAttribute(2) << std::endl;
}