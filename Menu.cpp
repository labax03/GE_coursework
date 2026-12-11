#include <iostream>
#include "Menu.h"
#include "Parameters.h"
#include "Party.h"
#include "Inventory.h"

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
	context = createText("Party Members", 18);

	pointer = createPointer();
	optionCount = 5;
}

std::string PauseMenu::buildPartyDisplay() const
{
	std::string display = "Party Members: ";

	display += std::to_string(
		Parameters::party.getMemberCount());

	display += "/4\n\n";
	display += "Gold: ";
	display += std::to_string(Parameters::gold);
	display += "\n\n";

	const auto& members =
		Parameters::party.getMembers();

	for (std::size_t i = 0; i < members.size(); i++)
	{
		display += Parameters::getHeroName(members[i]);

		if (i == 0)
		{
			display += " (Leader)";
		}

		display += "\nClass: ";
		display += Parameters::getHeroClass(members[i]);
		display += "\n\n";
	}

	for (int i = Parameters::party.getMemberCount();
		i < 4; i++)
	{
		display += "Empty Slot\n\n";
	}

	return display;
}

std::string PauseMenu::buildInventoryDisplay() const
{
	std::string display = "Inventory\n\n";

	display += "Gold: ";
	display += std::to_string(Parameters::gold);
	display += "\n\n";

	const auto& items =
		Parameters::inventory.getItems();

	if (items.empty())
	{
		display += "Your inventory is empty.";

		return display;
	}

	for (const auto& item : items)
	{
		display += Inventory::getItemName(item.type);

		display += " x";

		display += std::to_string(item.quantity);

		display += "\n\n";
	}

	return display;
}

void PauseMenu::update(const float& dt)
{
	switch (pointerPosition)
	{
	case 0:
		context.setString(buildPartyDisplay());
		break;

	case 1:
		context.setString(buildInventoryDisplay());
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

// CHARACTER SELECTION MENU

CharacterMenu::CharacterMenu(sf::RenderWindow& window)
	: Menu(window)
{
	mainBox = createBox(960.f, 520.f);
	optionsBox = createBox(360.f, 400.f);
	contextBox = createBox(520.f, 400.f);

	title = createText("Select Your Hero", 32);

	options = createText(
		"Skoch Onderox\n\n"
		"Davequavious Buckfast\n\n"
		"Eliza Twinkletoes\n\n"
		"Siri S. Biznus", 14
	);

	characterName = createText("Skoch Onderox", 20);
	description = createText("", 20);

	pointer = createPointer();

	optionCount = 4;
	pointerPosition = 0;

	characterSprite.setScale(3.f, 3.f);

	std::cout << "Orc texture: "
		<< Parameters::orcTexture.getSize().x << " x "
		<< Parameters::orcTexture.getSize().y << std::endl;

	std::cout << "Engineer texture: "
		<< Parameters::davequaviousTexture.getSize().x << " x "
		<< Parameters::davequaviousTexture.getSize().y << std::endl;

	std::cout << "Fairy texture: "
		<< Parameters::elfTexture.getSize().x << " x "
		<< Parameters::elfTexture.getSize().y << std::endl;

	std::cout << "Knight texture: "
		<< Parameters::knightTexture.getSize().x << " x "
		<< Parameters::knightTexture.getSize().y << std::endl;
}

void CharacterMenu::update(const float& dt)
{
	switch (pointerPosition)
	{
	case 0:
		characterName.setString("Skoch Onderox");
		description.setString(
			"Class: Tank\n\n"
			// stats
		);
		characterSprite.setTexture(Parameters::orcTexture);
		break;

	case 1:
		characterName.setString("Davequavious Buckfast");
		description.setString(
			"Class: Engineer\n\n"
			// stats
		);
		characterSprite.setTexture(Parameters::davequaviousTexture);
		break;

	case 2:
		characterName.setString("Eliza Twinkletoes");
		description.setString(
			"Class: Mage\n\n"
			// stats
		);
		characterSprite.setTexture(Parameters::elfTexture);
		break;

	case 3:
		characterName.setString("Siri S. Biznus");
		description.setString(
			"Class: Knight\n\n"
			//stats
		);
		characterSprite.setTexture(Parameters::knightTexture);
		break;
	}

	// Update character preview animation
	previewAnimationTimer += dt;

	while (previewAnimationTimer >= Parameters::animationSpeed)
	{
		previewAnimationTimer -= Parameters::animationSpeed;

		previewFrame++;

		if (previewFrame >= 4)
		{
			previewFrame = 0;
		}
	}

	// Display the current idle animation frame
	characterSprite.setTextureRect(
		sf::IntRect(
			previewFrame * Parameters::FRAME_WIDTH,
			4 * Parameters::FRAME_HEIGHT,
			Parameters::FRAME_WIDTH,
			Parameters::FRAME_HEIGHT
		)
	);
}
void CharacterMenu::render()
{
	beginMenuRender();

	// Position menu boxes
	mainBox.setPosition(32.f, 28.f);
	optionsBox.setPosition(52.f, 110.f);
	contextBox.setPosition(432.f, 110.f);

	// Position text
	title.setPosition(52.f, 48.f);
	options.setPosition(82.f, 140.f);
	characterName.setPosition(452.f, 130.f);
	description.setPosition(452.f, 390.f);

	// Position character sprite
	characterSprite.setPosition(590.f, 185.f);

	// Draw menu boxes
	window.draw(mainBox);
	window.draw(optionsBox);
	window.draw(contextBox);

	// Draw text
	window.draw(title);
	window.draw(options);
	window.draw(characterName);
	window.draw(description);

	// Draw character sprite
	window.draw(characterSprite);

	// Update and draw pointer
	updatePointerPosition(
		pointer,
		67.f,
		143.f,
		Parameters::font.getLineSpacing(14) * 2.f
	);

	window.draw(pointer);

	endMenuRender();
}

void CharacterMenu::handleEvent(const sf::Event& event)
{
	Menu::handleEvent(event);

	if (event.type == sf::Event::KeyPressed)
	{
		if (event.key.code == sf::Keyboard::Enter)
		{
			switch (pointerPosition)
			{
			case 0:
				Parameters::selectedHero = Parameters::Hero::Tank;
				break;

			case 1:
				Parameters::selectedHero = Parameters::Hero::Engineer;
				break;

			case 2:
				Parameters::selectedHero = Parameters::Hero::Mage;
				break;

			case 3:
				Parameters::selectedHero = Parameters::Hero::Knight;
				break;
			}

			Parameters::player.selectCharacter(pointerPosition);

			Parameters::orc.loadStats("orc");
			Parameters::davequavious.loadStats("davequavious");
			Parameters::elf.loadStats("elf");
			Parameters::knight.loadStats("knight");
			Parameters::wizard.loadStats("wizard");

			// Initialise the party with the selected hero
			Parameters::party.initialise(Parameters::selectedHero);
			Parameters::inventory.reset();

			Parameters::gold = 100;

			std::cout << "\n--- PARTY INITIALISED ---" << std::endl;

			std::cout << "Party leader: "
				<< Parameters::getSelectedHeroName()
				<< std::endl;

			std::cout << "Party members: "
				<< Parameters::party.getMemberCount()
				<< "/4" << std::endl;

			Parameters::gameState =
				Parameters::GameState::Exploration;
		}

		else if (event.key.code == sf::Keyboard::Escape)
		{
			Parameters::gameState =
				Parameters::GameState::Title;
		}
	}
}

void CharacterMenu::reset()
{
	pointerPosition = 0;
	previewAnimationTimer = 0.f;
	previewFrame = 0;
}

ShopMenu::ShopMenu(sf::RenderWindow& window)
	: Menu(window)
{
	mainBox = createBox(960.f, 520.f);
	optionsBox = createBox(360.f, 360.f);
	contextBox = createBox(520.f, 360.f);

	title = createText("Village Shop", 32);

	options = createText(
		"Bandage - 20 G\n\n"
		"Cog - 50 G\n\n"
		"Back",
		20
	);

	context = createText("", 20);
	goldText = createText("Gold: 100", 24);
	message = createText("", 18);

	controls = createText(
		"UP / DOWN - Navigate    ENTER - Buy    ESC - Back",
		16
	);

	goldText.setFillColor(sf::Color(255, 215, 0));

	pointer = createPointer();

	optionCount = 3;
	pointerPosition = 0;
}

void ShopMenu::purchaseItem()
{
	ItemType item;
	int price;

	switch (pointerPosition)
	{
	case 0:
		item = ItemType::Bandage;
		price = 20;
		break;

	case 1:
		item = ItemType::Cog;
		price = 50;
		break;

	default:
		return;
	}

	if (Parameters::gold < price)
	{
		message.setString("Not enough gold!");
		message.setFillColor(sf::Color::Red);

		return;
	}

	Parameters::inventory.addItem(item);

	Parameters::gold -= price;

	message.setString(
		"Purchased " + Inventory::getItemName(item) + "!"
	);

	message.setFillColor(sf::Color::Green);
}

void ShopMenu::update(const float& dt)
{
	goldText.setString(
		"Gold: " + std::to_string(Parameters::gold)
	);

	switch (pointerPosition)
	{
	case 0:

		context.setString(
			"Bandage\n\n"
			"Price: 20 Gold\n\n"
			"Owned: " +
			std::to_string(
				Parameters::inventory.getQuantity(
					ItemType::Bandage))
		);

		break;

	case 1:

		context.setString(
			"Cog\n\n"
			"Price: 50 Gold\n\n"
			"Owned: " +
			std::to_string(
				Parameters::inventory.getQuantity(
					ItemType::Cog))
		);

		break;

	case 2:
		context.setString("Return to the village.");
		break;
	}

	updatePointerPosition(
		pointer,
		67.f,
		143.f,
		Parameters::font.getLineSpacing(20) * 2.f
	);
}

void ShopMenu::render()
{
	beginMenuRender();

	mainBox.setPosition(32.f, 28.f);
	optionsBox.setPosition(52.f, 110.f);
	contextBox.setPosition(432.f, 110.f);

	title.setPosition(52.f, 48.f);
	goldText.setPosition(760.f, 55.f);

	options.setPosition(82.f, 140.f);
	context.setPosition(452.f, 140.f);

	message.setPosition(52.f, 480.f);
	controls.setPosition(52.f, 515.f);

	window.draw(mainBox);
	window.draw(optionsBox);
	window.draw(contextBox);

	window.draw(title);
	window.draw(goldText);
	window.draw(options);
	window.draw(context);
	window.draw(pointer);
	window.draw(message);
	window.draw(controls);

	endMenuRender();
}

void ShopMenu::handleEvent(const sf::Event& event)
{
	Menu::handleEvent(event);

	if (event.type != sf::Event::KeyPressed)
	{
		return;
	}

	if (event.key.code == sf::Keyboard::Enter)
	{
		if (pointerPosition == 2)
		{
			Parameters::gameState =
				Parameters::GameState::Exploration;
		}
		else
		{
			purchaseItem();
		}
	}
	else if (event.key.code == sf::Keyboard::Escape)
	{
		Parameters::gameState =
			Parameters::GameState::Exploration;
	}
	else if (event.key.code == sf::Keyboard::Up ||
		event.key.code == sf::Keyboard::Down)
	{
		message.setString("");
	}
}

void ShopMenu::reset()
{
	pointerPosition = 0;
	message.setString("");
}