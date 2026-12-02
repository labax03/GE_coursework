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
	sf::FloatRect getPlayerFeetBounds();
protected:
	sf::Vector2f oldPos = getPosition();
	int HP;
	int MP;
	int experience;
	int next_level;
	int level;
	int attributes[6]; // 0: STR, 1: END, 2: DEX, 3: WIS, 4: INT, 5: CHR

	//Item weapon; item is class to be integrated
	//Item armour
	//skill skillList[x] // may need to be stored in a variable sized array(vector), and class will need to be implemented 
	
};