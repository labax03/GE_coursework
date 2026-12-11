#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "Player.h"
#include <iostream>
#include "Menu.h"
#include <vector>


class combat : public Menu {
public:
	//combat(const combat& s); // copy constructor //FIX COPY CONSTRUCTOR LATER
	combat(sf::RenderWindow& window); // constructor that takes a window
	virtual ~combat();
	virtual void update(const float& dt) override; // the & shows this is a reference so it doesnt make a copy
	virtual void render() override;
	void Attack();
	void Skills();
	void Items();
	void Inspect();
	void Flee();
	void handleEvent(const sf::Event& event) override;

	enum class BattleType
	{
		KnightPractice,
		WizardBoss
	};

	void startBattle(BattleType type);

protected:
	NPC* currentEnemy = nullptr;
	std::string enemyName;
	BattleType currentBattle = BattleType::KnightPractice;

	struct CombatTurn
	{
		NPC* character;
		std::string name;
		bool isEnemy;
	};

	std::vector<CombatTurn> turnOrder;

	int currentTurn = 0;

	bool battleFinished = false;
	bool playerWon = false;

	void buildTurnOrder();
	void advanceTurn();
	void enemyAttack();
	void checkBattleResult();
	void updateTurnMessage();
	void finishBattle();

	sf::CircleShape pointer;
	sf::RectangleShape HealthBox;
	sf::RectangleShape ActBox;
	sf::RectangleShape EnemyBox;
	sf::RectangleShape CombatBox;


	sf::Text text;
	sf::Text partyText;
	sf::Text enemyText;
	sf::Text battleMessage;

	//TEST
	sf::Vector2f centre;
	

	

};