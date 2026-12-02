#include "map.h"
#include <iostream>

map::map() {}; // default constructor 

map::map(const map& s) : // copy constuctor, creates new NPC using an existing NPC
    backgroundTexture(s.backgroundTexture) {}
//foregroundTexture(s.foregroundTexture) {} // initalises the new NPC with the same sprite 

map::map(std::string backgroundfilepath, std::string foregroundfilepath) {
    if (!backgroundTexture.loadFromFile(
        "Debug/res/" + backgroundfilepath)) // THE PROJECT SHOULD NOT BE SUBMITTED IN DEBUG, ALL FILEPATHS MUST BE CHANGED BEFORE SUBMISSION 
    {
        std::cerr << "Failed to load " + backgroundfilepath << std::endl;
    }
    if (!backgroundTexture.loadFromFile(
        "Debug/res/" + foregroundfilepath)) // THE PROJECT SHOULD NOT BE SUBMITTED IN DEBUG, ALL FILEPATHS MUST BE CHANGED BEFORE SUBMISSION 
    {
        std::cerr << "Failed to load " + foregroundfilepath << std::endl;
    }
    setTexture(spriteSheet);
    setTextureRect(_sprite);
};