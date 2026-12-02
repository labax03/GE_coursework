#pragma once
#include "combat.h"
#include "player.h"

combat::combat() {
    enemyParty[1] = Player("bat.png");
}; // default constructor 

//combat::combat(const combat& s) : // copy constuctor, creates new NPC using an existing NPC  FIX COPY CONSTRUCTOR LATER 
  //  enemyParty(s.enemyParty) {
//} // initalises the new NPC with the same sprite 

//combat::combat() {}
void combat::render(sf::RenderWindow& window) {
    window.clear();

}
combat::~combat() = default;