#include "Menu.h"
#include "Parameters.h"

// BASE MENU

Menu::Menu(sf::RenderWindow& window) : window(window) {
	menuView.setSize(1024.f, 576.f);
	menuView.setCenter(512.f, 288.f);
}

Menu::~Menu() = default;
sf::RectangleShape Menu::createBox(float width, float height) {
	sf::RectangleShape box;

	box.setSize({width, height});
	box.setFillColor(sf::Color(0, 0, 0, 220));
	box.setOutlineColor(sf::Color::White);
	box.setOutlineThickness(2.f);
	return box;
}

sf::Text Menu::createText(const std::string& content, unsigned int size) {
	sf::Text text;

	text.setFont(Parameters::font);
	text.setString(content);
	text.setCharacterSize(size);
	text.setFillColor(sf::Color::White);
	return text;
}

sf::CircleShape Menu::createPointer() {
	sf::CircleShape pointer(5.f, 3);

	pointer.setFillColor(sf::Color::White);
	pointer.setOutlineThickness(3.f);
	pointer.setOutlineColor(sf::Color::White);
	pointer.setRotation(90.f);
	return pointer;
}

void Menu::movePointerUp() {
	if (optionCount <= 0)
		return;

	pointerPosition--;

	if (pointerPosition <0) {
		pointerPosition = optionCount - 1;
	
	}
}

void Menu::movePointerDown() {
	if (optionCount <= 0)
		return;

	pointerPosition++;

	if (pointerPosition >= optionCount) {
		pointerPosition = 0;
	}
}

void Menu::handleEvent(const sf::Event& event) {
	if (event.type == sf::Event::KeyPressed) {

		if (event.key.code == sf::Keyboard::Up) {
			movePointerUp();
		}

		if (event.key.code == sf::Keyboard::Down) {
			movePointerDown();
		}
	}
}

void Menu::updatePointerPosition(sf::CircleShape& pointer, float startX, float startY, float spacing) {
	pointer.setPosition(
		startX,
		startY + (pointerPosition * spacing)
	);
}

void Menu::beginMenuRender() {
	previousView = window.getView();
	window.setView(menuView);
}

void Menu::endMenuRender() {
	window.setView(previousView);
}

// TITLE MENU

TitleMenu::TitleMenu(sf::RenderWindow& window) : Menu(window)
{
	// Initialise menu options
	optionCount = 3;
	pointerPosition = 0;

	// Create title text
	titleText = createText("SCORCHQUEST", 60);

	// Create menu options
	newGameText = createText("New Game", 30);
	loadGameText = createText("Load Game", 30);
	quitGameText = createText("Exit Game", 30);

	// Create pointer
	pointer = createPointer();

	// Centre title text
	sf::FloatRect titleBounds = titleText.getLocalBounds();

	titleText.setOrigin(
		titleBounds.left + titleBounds.width / 2.0f, 0.f);

	titleText.setPosition(menuView.getCenter().x, 80.f);

	// Position menu options
	newGameText.setPosition(380.f, 240.f);
	loadGameText.setPosition(380.f, 310.f);
	quitGameText.setPosition(380.f, 380.f);

	updatePointerPosition(pointer, 290.f, 254.f, 70.f);
}

void TitleMenu::render()
{
	beginMenuRender();

	window.draw(titleText);
	window.draw(newGameText);
	window.draw(loadGameText);
	window.draw(quitGameText);
	window.draw(pointer);

	endMenuRender();
}

void TitleMenu::update(const float& dt)
{
	updatePointerPosition(pointer, 290.f, 254.f, 70.f);
}

void TitleMenu::handleEvent(const sf::Event& event)
{
	Menu::handleEvent(event);

	if (event.type == sf::Event::KeyPressed &&
		event.key.code == sf::Keyboard::Enter)
	{
		switch (pointerPosition)
		{
		case 0:
			// Start a new game
			startGame = true;
			break;

		case 1:
			// Load game - to be implemented
			break;

		case 2:
			// Quit the game
			window.close();
			break;
		}
	}
}

bool TitleMenu::shouldStartGame() const
{
	return startGame;
}

void TitleMenu::reset()
{
	startGame = false;
	pointerPosition = 0;
}


// PAUSE MENU

PauseMenu::PauseMenu(sf::RenderWindow& window) : Menu(window) {
	mainBox = createBox(960.f, 520.f);
	optionsBox = createBox(280.f, 480.f);
	contextBox = createBox(620.f, 480.f);

	title = createText("Menu", 24);
	options = createText("Party\n\nItems\n\nSave Slots\n\nSettings\n\nQuit", 20);
	context = createText("Party Stats", 24);

	pointer = createPointer();
	optionCount = 5;
}

void PauseMenu::update(const float& dt)
{
	switch (pointerPosition)
	{
	case 0:
		context.setString("Party Stats");
		break;

	case 1:
		context.setString("Items");
		break;

	case 2:
		context.setString("Save Slots");
		break;

	case 3:
		context.setString("Settings");
		break;

	case 4:
		context.setString("Quit to Title Screen");
		break;
	}
}

void PauseMenu::handleEvent(const sf::Event& event)
{
    // Use base menu navigation
    Menu::handleEvent(event);

    // Handle selecting a menu option
    if (event.type == sf::Event::KeyPressed &&
        event.key.code == sf::Keyboard::Enter)
    {
        switch (pointerPosition)
        {
        case 0:
            // Party - implement later
            break;

        case 1:
            // Items - implement later
            break;

        case 2:
            // Save Slots - implement later
            break;

        case 3:
            // Settings - implement later
            break;

        case 4:
            // Return to title screen
            pointerPosition = 0;

            Parameters::gameState =
                Parameters::GameState::Title;

            break;
        }
    }
}
void PauseMenu::render() {
	beginMenuRender();

	//Position menu boxes
	mainBox.setPosition(32.f, 28.f);
	optionsBox.setPosition(52.f, 48.f);
	contextBox.setPosition(352.f, 48.f);

	//Position text
	title.setPosition(72.f, 68.f);
	options.setPosition(82.f, 128.f);
	context.setPosition(373.f, 68.f);

	//Draw menu boxes
	window.draw(mainBox);
	window.draw(optionsBox);
	window.draw(contextBox);

	//Draw text
	window.draw(title);
	window.draw(options);
	window.draw(context);

	//Update & draw pointer
	updatePointerPosition(
		pointer,
		67.f,
		133.f,
		Parameters::font.getLineSpacing(20) * 2.f
	);

	window.draw(pointer);

	endMenuRender();
}