#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "Player.h"

class combat {
public:
	combat();
	//combat(const combat& s); // copy constructor //FIX COPY CONSTRUCTOR LATER
	//combat(std::string filepath); // constructor that takes a sprite
	virtual ~combat();
	virtual void update(const float& dt);
	virtual void render(sf::RenderWindow& window);
protected:
	int enemyPartySize = rand();
	//enemy enemyParty[enemyPartySize]
	Player enemyParty[1] = {
		Player("bat.png")
	};
	static constexpr sf::Keyboard::Key controls[4] = {
	sf::Keyboard::W,   // Player UP
	sf::Keyboard::S,   // Player Down
	sf::Keyboard::Enter,
	sf::Keyboard::BackSpace;
	};


};