#pragma once
#include "Menu.h"

class PauseMenu : public Menu {
public:
	PauseMenu(sf::RenderWindow& window);
	void update(const float& dt) override;
	void render() override;

protected:
	sf::RectangleShape mainBox;
	sf::RectangleShape optionsBox;
	sf::RectangleShape contextBox;

	sf::Text title;
	sf::Text options;
	sf::Text context;

	sf::CircleShape pointer;
};
