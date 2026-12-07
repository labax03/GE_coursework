#pragma once
#include <SFML/Graphics.hpp>
#include <string>

class Menu {
public:
	Menu(sf::RenderWindow& window);
	virtual ~Menu();

	virtual void update(const float& dt) = 0;
	virtual void render() = 0;
	virtual void handleEvent(const sf::Event& event);


protected:
	sf::RectangleShape createBox(float width, float height);
	sf::RenderWindow& window;
	sf::View menuView;
	sf::View previousView;

	void beginMenuRender();
	void endMenuRender();

	sf::Text createText(const std::string& content, unsigned int size);
	sf::CircleShape createPointer();

	int pointerPosition = 0;
	int optionCount = 0;

	void movePointerUp();
	void movePointerDown();

	void updatePointerPosition(sf::CircleShape& pointer, float startX, float startY, float spacing);
};
