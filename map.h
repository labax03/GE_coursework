#pragma once
#include <SFML/Graphics.hpp>
#include <string>

class map {
public:
	map();
	map(const map &s); // copy constructor 
	map(std::string backgroundfilepath, std::string foregroundfilepath); // constructor that takes a sprite
	virtual ~map();
	virtual void update(const float& dt);
protected:
	sf::Texture backgroundTexture;
	sf::Texture foregroundTexture;
	sf::Sprite backgroundSprite;
	sf::Texture foregroundSprite;
};