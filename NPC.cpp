#include "NPC.h"
#include <iostream>
#include <string>
#include <fstream>
#include "parameters.h"


NPC::NPC() {}; // default constructor 

NPC::NPC(const NPC& s) : // copy constuctor, creates new NPC using an existing NPC, used when adding party members to the party vector 
    sf::Sprite(s),
    spriteSheet(s.spriteSheet),
    _sprite(s._sprite),
    name(s.name),
    HP(s.HP),
    MP(s.MP),
    experience(s.experience),
    next_level(s.next_level),
    level(s.level),
    currentFrame(s.currentFrame),
    row(s.row),
    animationTimer(s.animationTimer),
    hasHealth(s.hasHealth)
{
    for (int i = 0; i < 6; i++) {
        attributes[i] = s.attributes[i];
    }
    setTexture(spriteSheet);
} // initalises the new NPC with the same sprite 

NPC::NPC(std::string filepath) : Sprite() {
    name = filepath; // temporary, change names and check if should be protected ## TO REVIEW 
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

    std::string readStats;
    std::ifstream EnemyFile("Debug/res/" + filepath + ".txt");

    for (int i = 0; getline(EnemyFile, readStats); i++) {
        std::cout << "HELLO ///" + readStats; 
        if (i == 0) { // needs a better implementation that doesnt 
            HP = std::stoi(readStats);
            hasHealth = true;
        }
        else if (i == 1) { // needs a better implementation that doesnt 
            MP = std::stoi(readStats);
        }
        else if (i == 2) { // needs a better implementation that doesnt 
            attributes[0] = std::stoi(readStats);
        }
        else if (i == 3) { // needs a better implementation that doesnt 
            attributes[1] = std::stoi(readStats);
        }
        else if (i == 4) { // needs a better implementation that doesnt 
            attributes[2] = std::stoi(readStats);
        }
        else if (i == 5) { // needs a better implementation that doesnt 
            attributes[3] = std::stoi(readStats);
        }
        else if (i == 6) { // needs a better implementation that doesnt 
            attributes[4] = std::stoi(readStats);
        }
        else if (i == 7) { // needs a better implementation that doesnt 
            attributes[5] = std::stoi(readStats);
        }
        
        
    }
    EnemyFile.close();
};

void NPC::update(const float& dt) {
    if (HP <= 0 && hasHealth) { // null is for NPCs who have no assigned health, row 2 is the bats dying animation, should be changed to work for all enemy sprite sheets ## TO CHANGE
        row = 2;
    }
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
    // needs expanding but works for now ## TO CHANGE 
    return damage;
} 

NPC::~NPC() = default;