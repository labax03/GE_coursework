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

    std::string readStats;
    std::ifstream EnemyFile("Debug/res/" + filepath + ".txt");

    for (int i = 0; getline(EnemyFile, readStats); i++) {
        std::cout << "HELLO ///" + readStats; 
        //HP = readStats;
        
        
    }
    EnemyFile.close();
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

void NPC::recieveAttack(int damage) { // function that uses entities stats to calculate damage recieved
    //damage calc fucntion, base damage recieved + END modifier + random varience 
    int damage = damage - (0.1 * attributes[1]) + rand() % 10; 
    HP - damage;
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