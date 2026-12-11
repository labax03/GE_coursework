#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "Player.h"
#include <iostream>
#include "Menu.h"


class combat : public Menu {
public:
	//combat(const combat& s); // copy constructor //FIX COPY CONSTRUCTOR LATER
	combat(sf::RenderWindow& window); // constructor that takes a window
	virtual ~combat();
	virtual void update(const float& dt) override; // the & shows this is a reference so it doesnt make a copy
	virtual void render() override;
	void Attack();
	void Skills();
	void Items();
	void Inspect();
	void Flee();
	void handleEvent(const sf::Event& event) override;

protected:
	int enemyPartySize = rand();
	//enemy enemyParty[enemyPartySize]
	NPC enemyParty[1] = {
		NPC("bat")
	};
	sf::CircleShape pointer;
	sf::RectangleShape HealthBox;
	sf::RectangleShape ActBox;
	sf::RectangleShape EnemyBox;
	sf::RectangleShape CombatBox;


	sf::Text text;

	//TEST
	sf::Vector2f centre;
	

	

};