#pragma once
#include "combat.h"
#include "player.h"
#include "Parameters.h"
#include <iostream>
// selection could be implmented with hitboxes instead of pointer, may be better if a function call array is not implemneted 

combat::combat(sf::RenderWindow& window) : Menu(window){ // : window(window) initalises the reference 

    CombatBox = createBox(750.f, 120.f);
    HealthBox = createBox(250.f, 120.f);
    ActBox = createBox(250.f, 120.f);
    EnemyBox = createBox(250.f, 120.f);



	pointer = createPointer();
    optionCount = 5; // number of combat options, used to loop the pointer back to the start if outside of range


	text = createText("Fight\n\nSkills\n\nItems\n\nInspect\n\nFlee", 12);

}
//combat::combat(const combat& s) : // copy constuctor, creates new NPC using an existing NPC  FIX COPY CONSTRUCTOR LATER 
  //  enemyParty(s.enemyParty) {
//} // initalises the new NPC with the same sprite 

//combat::combat() {}

void combat::update(const float& dt) {
    centre = menuView.getCenter(); // must be in update otherwise camera center not updated, within render the value is updated every frame 

    for (int i = 0; i < sizeof(enemyParty) / sizeof(enemyParty[0]); i++) { // size of return size in bytes, import a function that can give you length ### TO CHANGE
        enemyParty[i].setScale({ -2.f,2.f });  // a negative scale flips the orientation of the sprite
        enemyParty[i].setPosition(
            centre.x + 200,   // channge position so its relative to the other boxes 
            centre.y - 100);
        enemyParty[i].update(dt);
    }

}
void combat::render() {
    beginMenuRender();

    CombatBox.setPosition(  // position set in render to update camera center attribute, otherwise is remains at the wrong position when combat atytribute initiated
        centre.x - 375.f,
        centre.y + 90.f);
    HealthBox.setPosition(
        CombatBox.getPosition().x,
        CombatBox.getPosition().y);
    ActBox.setPosition(
        HealthBox.getPosition().x + 275.f,
        HealthBox.getPosition().y);
    EnemyBox.setPosition(
        CombatBox.getPosition().x + 275.f,
        CombatBox.getPosition().y);

    window.draw(CombatBox);
    window.draw(HealthBox);
    window.draw(ActBox);
    window.draw(EnemyBox);

    text.setPosition(
        ActBox.getPosition().x + 15.f,
        ActBox.getPosition().y + 5.f
    );


    window.draw(text);

    updatePointerPosition(
        pointer,
		ActBox.getPosition().x + 10.f,
		ActBox.getPosition().y + 8.f,
        Parameters::font.getLineSpacing(12) * 2.f
    );

    window.draw(pointer);

    for (int i = 0; i < sizeof(enemyParty) / sizeof(enemyParty[0]); i++) { // size of return size in bytes, import a function that can give you length ### TO CHANGE
        window.draw(enemyParty[i]);
    }

    endMenuRender();
}

void Attack() {

}
void Skills() {

}
void Items() {

}
void Inspect() {

}
void Flee() {

}
void combat::handleEvent(const sf::Event& event) {
    Menu::handleEvent(event);

    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Enter) {
            // case 0:
                //Attack();
			switch (pointerPosition) { // switch takes pointer position and calls the function associated
            }
        }
    }

    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::BackSpace) {
            }
        }
    }

combat::~combat() = default;