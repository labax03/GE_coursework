#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "Player.h"
#include <iostream>
#include "NPC.h"

#include <vector>


class combat {
public:
	combat();
	//combat(const combat& s); // copy constructor //FIX COPY CONSTRUCTOR LATER
	combat(sf::RenderWindow& window); // constructor that takes a window
	virtual ~combat();
	virtual void update(const float& dt); // the & shows this is a reference so it doesnt make a copy
	virtual void render();
	void Attack();
	void Attack(int enemyPosition);
	void Skills();
	void Items();
	void Inspect();
	void Flee();
	void handleEvent(const sf::Event& event);

protected:
	int enemyPartySize = rand();
	//enemy enemyParty[enemyPartySize]
	NPC enemyParty[1] = {
		NPC("bat")
	};
	sf::CircleShape pointer{5.f, 3};
	sf::RectangleShape HealthBox;
	sf::RectangleShape ActBox;
	sf::RectangleShape EnemyBox;
	sf::RectangleShape CombatBox;


	int pointerPosition = 0;// used for all selection in menus
	int PointerRange = 4; // used to loop the pointer back to the start if outside of range// range starts at 5 as there are 5 combat options
	//string menu = "act";

	sf::Text text;
	sf::Text enemyText;

	//TEST
	sf::RenderWindow& window;
	sf::Vector2f centre;
	int pointerX; //
	int pointerY; // can probably be stored as a tuple 
	sf::RectangleShape* pointerBox = &ActBox; // thw box that the given pointer is bound to, references cant be changed so we must use a pointer  

	std::vector<NPC*> turnOrder;
	

};