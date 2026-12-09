#pragma once
#include "Menu.h"

//Inherits from Menu class and implements the title menu functionality
class TitleMenu : public Menu {
public:
	TitleMenu(sf::RenderWindow& window);

	//Override base menu functions to implement title menu functionality
	void update(const float& dt) override;
	void render() override;
	void handleEvent(const sf::Event& event) override;

private:
	//Game title and menu options
	sf::Text titleText;

	sf::Text newGameText;
	sf::Text loadGameText;
	sf::Text quitGameText;

	// Pointer to indicate the currently selected menu option
	sf::CircleShape pointer;
};
