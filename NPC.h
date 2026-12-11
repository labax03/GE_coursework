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
		void recieveAttack(int damage);
		void levelUp();
	protected:
		sf::IntRect _sprite;
		sf::Texture spriteSheet;
		int currentFrame = 0;
		int row = 4;
		float animationTimer = 0.f;

		// stats only neccecary for players and enemies 
		int HP;
		int MP;
		int experience; // current experience 
		int next_level; // when experience > next_level:  stats will be updated
		int level;
		int attributes[6]; // 0: STR, 1: END, 2: DEX, 3: WIS, 4: INT, 5: CHR
		/*
		STR: affects damage dealt
		END: affects damage recieved 
		DEX: affects turn order, higher dex goes first
		WIS: affects MP gained on level up
		CHR: affects chance of status affect skills working (can be cut along with skills)
		*/

		//Item weapon; item is class to be integrated
		//Item armour
		//skill skillList[x] // may need to be stored in a variable sized array(vector), and class will need to be implemented 


};

