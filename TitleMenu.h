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

	//Check whether the player has selected a menu option
	bool shouldStartGame() const; // temp function until saves are implemented


private:
	//Game title and menu options
	sf::Text titleText;

	sf::Text newGameText;
	sf::Text loadGameText;
	sf::Text quitGameText;

	// Pointer to indicate the currently selected menu option
	sf::CircleShape pointer;

	//Track whether player as selected load save option
	bool startGame = false; // temp variable until saves are implemented
};
