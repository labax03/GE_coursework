#pragma once
#include <SFML/Graphics.hpp>
#include <string>

class NPC : public sf::Sprite {
	public:
		NPC(); 
		NPC(const NPC &s); // copy constructor 
		NPC(std::string filepath); // constructor that takes a sprite
		virtual ~NPC();
		virtual void update(const float& dt);
		int attack();

		// stats only neccecary for players and enemies 
		std::string name;
		int HP;
		int MP;
		int experience;
		int next_level;
		int level;
		int attributes[6]; // 0: STR, 1: END, 2: DEX, 3: WIS, 4: INT, 5: CHR

		//Item weapon; item is class to be integrated
		//Item armour
		//skill skillList[x] // may need to be stored in a variable sized array(vector), and class will need to be implemented 
	protected:
		sf::IntRect _sprite;
		sf::Texture spriteSheet;
		int currentFrame = 0;
		int row = 4;
		float animationTimer = 0.f;
		bool hasHealth = false;

		


};

