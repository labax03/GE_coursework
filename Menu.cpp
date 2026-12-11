#include "Menu.h"
#include "Parameters.h"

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

		if (event.key.code == sf::Keyboard::W) {
			movePointerUp();
		}

		if (event.key.code == sf::Keyboard::S) {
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