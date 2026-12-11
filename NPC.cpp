#include "NPC.h"
#include <iostream>
#include <string>
#include <fstream>
#include "parameters.h"
#include <cmath> // for rounding floats to whole ints 

NPC::NPC() {}; // default constructor 

NPC::NPC(const NPC& s) : // copy constuctor, creates new NPC using an existing NPC
	_sprite(s._sprite) {} // initalises the new NPC with the same sprite 

NPC::NPC(std::string filepath) : Sprite() {
    if (!spriteSheet.loadFromFile(
        "Debug/res/" + filepath + ".png")) // THE PROJECT SHOULD NOT BE SUBMITTED IN DEBUG, ALL FILEPATHS MUST BE CHANGED BEFORE SUBMISSION 
    {
        std::cerr << "Failed to load " + filepath << std::endl;
    }
    setTexture(spriteSheet);
    setTextureRect(_sprite);
    if (filepath == "bat") { // must find a more permanent solution when dealing with differently formatted sprite sheets # TO CHANGE
        row = 0;
    }

    loadStats(filepath);
};

void NPC::update(const float& dt) {
    animationTimer += dt;
    if (animationTimer >= Parameters::animationSpeed) {
        animationTimer -= Parameters::animationSpeed;
        currentFrame++;
        if (currentFrame >= 8 || currentFrame >= 4 && row == 4) {
            currentFrame = 0;
        }
    }

    setTextureRect(
        sf::IntRect(
            currentFrame * Parameters::FRAME_WIDTH,
            row * Parameters::FRAME_HEIGHT,
            Parameters::FRAME_WIDTH,
            Parameters::FRAME_HEIGHT
        )
    );
}

int NPC::attack() { // function that uses entities stats to calculate damage
    int damage = 10 + attributes[0] + rand() % 10; //damage calc fucntion, base damage + STR modifier + random varience 
    
    return damage;
}

void NPC::recieveAttack(int damage)
{
    damage = static_cast<int>(
        damage - (0.1 * attributes[1]) + rand() % 10
        );

    if (damage < 0)
    {
        damage = 0;
    }

    HP -= damage;

    if (HP < 0)
    {
        HP = 0;
    }
}

void NPC::levelUp() { // function that updates player stats on level up, if experience is high enough
    if (experience >= next_level) {
        level++;
        experience = experience - next_level; // any experience points above the next level requirments will be carried over
        next_level = std::lround(next_level * 1.1); // increases level requirments by 10% and rounds to whole int

        HP += 5 + level;
        MP += level * (1 + (attributes[3]*0.1)); // 
    }

}

NPC::~NPC() = default;

bool NPC::loadStats(const std::string& filepath)
{
    std::ifstream statsFile(
        "Debug/res/" + filepath + ".txt"
    );

    if (!statsFile.is_open())
    {
        return false;
    }

    int values[8];

    for (int i = 0; i < 8; i++)
    {
        if (!(statsFile >> values[i]))
        {
            return false;
        }
    }

    if (values[0] <= 0 || values[1] < 0)
    {
        return false;
    }

    maxHP = values[0];
    maxMP = values[1];

    HP = maxHP;
    MP = maxMP;

    for (int i = 0; i < 6; i++)
    {
        attributes[i] = values[i + 2];
    }

    experience = 0;
    next_level = 100;
    level = 1;

    return true;
}

int NPC::getHP() const
{
    return HP;
}

int NPC::getMP() const
{
    return MP;
}

int NPC::getMaxHP() const
{
    return maxHP;
}

int NPC::getMaxMP() const
{
    return maxMP;
}

int NPC::getAttribute(int index) const
{
    if (index < 0 || index >= 6)
    {
        return 0;
    }

    return attributes[index];
}

bool NPC::isAlive() const
{
    return HP > 0;
}

void NPC::restoreStats()
{
    HP = maxHP;
    MP = maxMP;
}