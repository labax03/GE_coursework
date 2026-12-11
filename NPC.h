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

		bool loadStats(const std::string& filepath);

		int getHP() const;
		int getMP() const;
		int getMaxHP() const;
		int getMaxMP() const;
		int getAttribute(int index) const;

		bool isAlive() const;
		void restoreStats();

	protected:
		sf::IntRect _sprite;
		sf::Texture spriteSheet;
		int currentFrame = 0;
		int row = 4;
		float animationTimer = 0.f;

		// Character and enemy stats
		int HP = 100;
		int MP = 50;

		int maxHP = 100;
		int maxMP = 50;

		int experience = 0;
		int next_level = 100;
		int level = 1;

		int attributes[6] = { 1, 1, 1, 1, 1, 1 };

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

