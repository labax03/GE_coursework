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
    sf::RenderWindow& window;
    sf::View menuView;
    sf::View previousView;

    sf::RectangleShape createBox(float width, float height);
    sf::Text createText(const std::string& content,
        unsigned int size);
    sf::CircleShape createPointer();

    void beginMenuRender();
    void endMenuRender();

    int pointerPosition = 0;
    int optionCount = 0;

    void movePointerUp();
    void movePointerDown();

    void updatePointerPosition(sf::CircleShape& pointer,
        float startX,
        float startY,
        float spacing);
};


class TitleMenu : public Menu {
public:
    TitleMenu(sf::RenderWindow& window);

    void update(const float& dt) override;
    void render() override;
    void handleEvent(const sf::Event& event) override;

    bool shouldStartGame() const;
    void reset();

private:
    sf::Text titleText;
    sf::Text newGameText;
    sf::Text loadGameText;
    sf::Text quitGameText;

    sf::CircleShape pointer;

    bool startGame = false;
};


class PauseMenu : public Menu {
public:
    PauseMenu(sf::RenderWindow& window);

    void update(const float& dt) override;
    void render() override;
    void handleEvent(const sf::Event& event) override;

private:
    std::string buildPartyDisplay() const;
    std::string buildInventoryDisplay() const;

protected:
    sf::RectangleShape mainBox;
    sf::RectangleShape optionsBox;
    sf::RectangleShape contextBox;

    sf::Text title;
    sf::Text options;
    sf::Text context;

    sf::CircleShape pointer;
};

// CHARACTER SELECTION MENU

class CharacterMenu : public Menu
{
public:
    CharacterMenu(sf::RenderWindow& window);

    void update(const float& dt) override;
    void render() override;
    void handleEvent(const sf::Event& event) override;

    void reset();

private:
    sf::RectangleShape mainBox;
    sf::RectangleShape optionsBox;
    sf::RectangleShape contextBox;

    sf::Text title;
    sf::Text options;
    sf::Text characterName;
    sf::Text description;

    sf::Sprite characterSprite;
    float previewAnimationTimer = 0.f;
    int previewFrame = 0;
    sf::CircleShape pointer;
};

// SHOP MENU

class ShopMenu : public Menu
{
public:

    ShopMenu(sf::RenderWindow& window);

    void update(const float& dt) override;

    void render() override;

    void handleEvent(const sf::Event& event) override;

    void reset();

private:

    sf::RectangleShape mainBox;
    sf::RectangleShape optionsBox;
    sf::RectangleShape contextBox;

    sf::Text title;
    sf::Text options;
    sf::Text context;
    sf::Text goldText;
    sf::Text message;
    sf::Text controls;

    sf::CircleShape pointer;

    void purchaseItem();
};