#include "TitleMenu.h"

TitleMenu::TitleMenu(sf::RenderWindow& window) : Menu(window)
{
	// Intialise menu options
	optionCount = 3;
	pointerPosition = 0;

	// Create title text
	titleText = createText("SCORCHQUEST", 60);

	// Create menu options
	newGameText = createText("New Game", 30);
	loadGameText = createText("Load Game", 30);
	quitGameText = createText("Exit Game", 30);

	//Create pointer
	pointer = createPointer();

	//Centre text origin for better positioning
	sf::FloatRect titleBounds = titleText.getLocalBounds();

	titleText.setOrigin(
		titleBounds.left + titleBounds.width / 2.0f, 0.f);

	titleText.setPosition(menuView.getCenter().x, 80.f);

	//Position menu options and pointer
	newGameText.setPosition(380.f, 240.f);
	loadGameText.setPosition(380.f, 310.f);
	quitGameText.setPosition(380.f, 380.f);

	updatePointerPosition(pointer, 290.f, 254.f, 70.f);
}

void TitleMenu::render()
{
	beginMenuRender();

	// Draw title and menu options
	window.draw(titleText);
	window.draw(newGameText);
	window.draw(loadGameText);
	window.draw(quitGameText);
	// Draw pointer
	window.draw(pointer);

	endMenuRender();
}

void TitleMenu::update(const float& dt)
{
	//Update pointer position based on current selection
	updatePointerPosition(pointer, 290.f, 254.f, 70.f);
}

void TitleMenu::handleEvent(const sf::Event& event)
{
	//Handle input events for menu navigation using base Menu class
	Menu::handleEvent(event);

	//Handle selection of menu options
	if (event.type == sf::Event::KeyPressed &&
		event.key.code == sf::Keyboard::Enter)
	{
		switch (pointerPosition)
		{
		case 0:
			//Request to start a new game
			startGame = true; //temp variable until save system is implemented
			break;

		case 1:
			//Load a saved game
			//to be implemented
			break;

		case 2:
			//Quit the game
			window.close();
			break;
		}
	}
}

//return whether the player has selected to start a new game
bool TitleMenu::shouldStartGame() const // temp function until saves are implemented
{
	return startGame;
}