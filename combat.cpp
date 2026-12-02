#pragma once
#include "combat.h"
#include "player.h"
#include "Parameters.h"

combat::combat() {}; // default constructor 

//combat::combat(const combat& s) : // copy constuctor, creates new NPC using an existing NPC  FIX COPY CONSTRUCTOR LATER 
  //  enemyParty(s.enemyParty) {
//} // initalises the new NPC with the same sprite 

//combat::combat() {}

void combat::update(const float& dt) {
    int x = 1;
}
void combat::render(sf::RenderWindow& window) {
    window.clear();

    sf::Vector2f centre = window.getView().getCenter();
    sf::RectangleShape HealthBox;
    sf::RectangleShape ActBox;
    sf::RectangleShape EnemyBox;
    sf::RectangleShape CombatBox;

    sf::CircleShape pointer(5.f, 3);

    CombatBox.setSize({ 750.f, 120.f });
    HealthBox.setSize({ 250.f, 120.f });
    ActBox.setSize({ 250.f, 120.f });
    EnemyBox.setSize({ 250.f, 120.f });
    

    CombatBox.setPosition(
        centre.x-375.f,
        centre.y+90.f
    );
    HealthBox.setPosition(
        CombatBox.getPosition().x ,
        CombatBox.getPosition().y 
    );
    ActBox.setPosition(
        HealthBox.getPosition().x + 250.f,
        HealthBox.getPosition().y
    );
    EnemyBox.setPosition(
        ActBox.getPosition().x + 250.f,
        ActBox.getPosition().y
    );

    CombatBox.setFillColor(sf::Color(0, 0, 0, 220));
    HealthBox.setFillColor(sf::Color(0, 0, 0, 220));
    ActBox.setFillColor(sf::Color(0, 0, 0, 220));
    EnemyBox.setFillColor(sf::Color(0, 0, 0, 220));

    CombatBox.setOutlineColor(
        sf::Color::White
    );
    HealthBox.setOutlineColor(
        sf::Color::White
    );
    ActBox.setOutlineColor(
        sf::Color::White
    );
    EnemyBox.setOutlineColor(
        sf::Color::White
    );

    CombatBox.setOutlineThickness(2.f);
    HealthBox.setOutlineThickness(2.f);
    ActBox.setOutlineThickness(2.f);
    EnemyBox.setOutlineThickness(2.f);

    window.draw(CombatBox);
    window.draw(HealthBox);
    window.draw(ActBox);
    window.draw(EnemyBox);

    pointer.setFillColor(sf::Color::White);
    pointer.setOutlineThickness(3.f);
    pointer.setOutlineColor(sf::Color::White);
    pointer.setRotation(90.f);

    pointer.setPosition(
        ActBox.getPosition().x + 20,
        ActBox.getPosition().y + 10
    );

    window.draw(pointer);


}
combat::~combat() = default;