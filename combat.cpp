#pragma once
#include "combat.h"
#include "player.h"
#include "Parameters.h"
#include <iostream>

// selection could be implmented with hitboxes instead of pointer, may be better if a function call array is not implemneted 

combat::combat(sf::RenderWindow& window) : window(window){ // : window(window) initalises the reference 

    CombatBox.setSize({ 750.f, 120.f });
    CombatBox.setFillColor(sf::Color(0, 0, 0, 220));
    CombatBox.setOutlineColor(sf::Color::White);
    CombatBox.setOutlineThickness(2.f);

    HealthBox.setSize({ 250.f, 120.f });
    HealthBox.setFillColor(sf::Color(0, 0, 0, 220));
    HealthBox.setOutlineColor(sf::Color::White);
    HealthBox.setOutlineThickness(2.f);

    ActBox.setSize({ 250.f, 120.f });
    ActBox.setFillColor(sf::Color(0, 0, 0, 220));
    ActBox.setOutlineColor(sf::Color::White);
    ActBox.setOutlineThickness(2.f);

    EnemyBox.setSize({ 250.f, 120.f });
    EnemyBox.setFillColor(sf::Color(0, 0, 0, 220));
    EnemyBox.setOutlineColor(sf::Color::White);
    EnemyBox.setOutlineThickness(2.f);


    pointer.setFillColor(sf::Color::White); // pointer shouldnt be in render as it is moved by the playwe, if in render it will be redrawn in its original position every frame 
    pointer.setOutlineThickness(3.f);
    pointer.setOutlineColor(sf::Color::White);
    pointer.setRotation(90.f);


    pointerX = centre.x;
    pointerY = centre.y;

    for (int i = 0; i < Parameters::Party.size(); i++) {
        turnOrder.push_back(&Parameters::Party[i]);
    }
    for (int i = 0; i < sizeof(enemyParty) / sizeof(enemyParty[0]); i++) {
        turnOrder.push_back(&enemyParty[i]);
    }

    for (int i = 0; i < turnOrder.size(); i++) {
        std::cout << turnOrder[i]->name + " " + std::to_string(turnOrder[i]->attributes[2]);
    }

    bool sorted = true;
    int sortPointer = 0;
    while (sorted == false) {
        sorted = true;
        if (turnOrder[sortPointer] < turnOrder[sortPointer + 1]) {
            std::swap(turnOrder[sortPointer], turnOrder[sortPointer + 1]);
            sorted = false;
        }
        sortPointer++;
        if (sortPointer == turnOrder.size()-1) {
            sortPointer = 0;
        }
    }
    //turnOrder.push_back(&enemyParty[0]);
    //turnOrder.push_back(&Parameters::DaveParty);

}
//combat::combat(const combat& s) : // copy constuctor, creates new NPC using an existing NPC  FIX COPY CONSTRUCTOR LATER 
  //  enemyParty(s.enemyParty) {
//} // initalises the new NPC with the same sprite 

//combat::combat() {}

void combat::update(const float& dt) {
    centre = window.getView().getCenter(); // must be in update otherwise camera center not updated, within render the value is updated every frame 

    for (int i = 0; i < Parameters::Party.size(); i++) {
        Parameters::Party[i].setPosition(
            centre.x - 200 + (i * 35),   // channge position so its relative to the other boxes 
            centre.y - 100);
        Parameters::Party[i].update(dt);
    }
    for (int i = 0; i < sizeof(enemyParty) / sizeof(enemyParty[0]); i++) { // size of return size in bytes, import a function that can give you length ### TO CHANGE
        enemyParty[i].setScale({ -2.f,2.f });  // a negative scale flips the orientation of the sprite
        enemyParty[i].setPosition(
            centre.x + 200,   // channge position so its relative to the other boxes 
            centre.y - 100);
        enemyParty[i].update(dt);

    }



}
void combat::render() {
    window.clear();

    CombatBox.setPosition(  // position set in render to update camera center attribute, otherwise is remains at the wrong position when combat atytribute initiated
        centre.x - 375.f,
        centre.y + 90.f);
    HealthBox.setPosition(
        CombatBox.getPosition().x,
        CombatBox.getPosition().y);
    ActBox.setPosition(
        HealthBox.getPosition().x + 250.f,
        HealthBox.getPosition().y);
    EnemyBox.setPosition(
        ActBox.getPosition().x + 250.f,
        ActBox.getPosition().y);

    window.draw(CombatBox);
    window.draw(HealthBox);
    window.draw(ActBox);
    window.draw(EnemyBox);
    
    text.setFont(Parameters::font);
    text.setCharacterSize(12);
    text.setFillColor(sf::Color::White);

    text.setPosition(
        ActBox.getPosition().x + 15.f,
        ActBox.getPosition().y + 5.f
    );

    text.setString("Fight\n\nSkills\n\nItems\n\nInspect\n\nFlee");

    window.draw(text);

    pointer.setPosition(
        pointerBox->getPosition().x + pointerX,   // channge position so its in line # TO CHANGE
        pointerBox->getPosition().y + pointerY
    );

    window.draw(pointer);

    for (int i = 0; i < sizeof(enemyParty) / sizeof(enemyParty[0]); i++) { // size of return size in bytes, import a function that can give you length ### TO CHANGE
        window.draw(enemyParty[i]);
    }
    for (int i = 0; i < Parameters::Party.size(); i++) { // size of return size in bytes, import a function that can give you length ### TO CHANGE
        window.draw(Parameters::Party[i]);
    }

    enemyText.setFont(Parameters::font);
    enemyText.setCharacterSize(12);
    enemyText.setFillColor(sf::Color::White);

    enemyText.setPosition(
        EnemyBox.getPosition().x + 15.f,
        EnemyBox.getPosition().y + 5.f
    );

    enemyText.setString(enemyParty[0].name + "\n" + std::to_string(enemyParty[0].HP));

    window.draw(enemyText);
}

void combat::Attack() {
    pointerBox = &EnemyBox;
    pointerY = 15;
    pointerX = 5;
    PointerRange = 3;
}
void combat::Attack(int enemyPosition) {
    int damage = Parameters::DaveParty.attack();
    enemyParty[enemyPosition].HP -= damage;
}
void combat::Skills() {

}
void combat::Items() {

}
void combat::Inspect() {

}
void combat::Flee() {

}
void combat::handleEvent(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::W) {
            pointerPosition--;
            pointerY -= 24;
            if (pointerPosition < 0) {
                pointerPosition = PointerRange;

                pointerX = pointerX;
                pointerY = pointerY + (24 * (PointerRange+1));
                /*
                pointer.setPosition(
                    pointer.getPosition().x,
                    pointer.getPosition().y + 24 * 5
                    //275.f,   // channge position so its relative to the other boxes 
                    //575.f + 100.f // find a more reliable possition setting rather than eyeballing values ###TO CHANGE
                );*/
            }
        }
    }
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::S) {
            pointerY += 24;
            pointerPosition++;
            if (pointerPosition > PointerRange) {
                pointerPosition = 0;
                pointerX = pointerX;
                pointerY = pointerY - (24 * (PointerRange+1));
                /*
                pointer.setPosition(
                    pointer.getPosition().x,
                    pointer.getPosition().y - 24 * 5
                    //275.f,   // channge position so its relative to the other boxes 
                    //575.f
                );*/
            }
        }
    }
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Enter) {
            if (PointerRange == 4) {
                switch (pointerPosition) { // switch takes pointer position and calls the function associated
                case 0:
                    Attack();
                case 1:
                    Skills();
                case 2:
                    Items();
                case 3:
                    Inspect();
                case 4:
                    Flee();
                }
            }
            else {
                Attack(pointerPosition);
                
            }
        }
    }
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::BackSpace) {
        }
    }
}

combat::~combat() = default;