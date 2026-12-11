#pragma once
#include "combat.h"
#include "player.h"
#include "Parameters.h"
#include "Party.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
// selection could be implmented with hitboxes instead of pointer, may be better if a function call array is not implemneted 

combat::combat(sf::RenderWindow& window) : Menu(window){ // : window(window) initalises the reference 

    CombatBox = createBox(960.f, 200.f);
    HealthBox = createBox(340.f, 200.f);
    ActBox = createBox(240.f, 200.f);
    EnemyBox = createBox(380.f, 200.f);



	pointer = createPointer();
    optionCount = 5; // number of combat options, used to loop the pointer back to the start if outside of range


    text = createText(
        "Fight\n\nSkills\n\nItems\n\nInspect\n\nFlee", 16
    );

    partyText = createText("", 14);
    enemyText = createText("", 18);
    battleMessage = createText("", 18);

}
//combat::combat(const combat& s) : // copy constuctor, creates new NPC using an existing NPC  FIX COPY CONSTRUCTOR LATER 
  //  enemyParty(s.enemyParty) {
//} // initalises the new NPC with the same sprite 

//combat::combat() {}

void combat::buildTurnOrder()
{
    turnOrder.clear();

    for (const auto& hero : Parameters::party.getMembers())
    {
        turnOrder.push_back({
            &Parameters::getHeroNPC(hero),
            Parameters::getHeroName(hero),
            false
            });
    }

    if (currentEnemy != nullptr)
    {
        turnOrder.push_back({
            currentEnemy,
            enemyName,
            true
            });
    }

    std::stable_sort(
        turnOrder.begin(),
        turnOrder.end(),
        [](const CombatTurn& a, const CombatTurn& b)
        {
            return a.character->getAttribute(2) >
                b.character->getAttribute(2);
        }
    );

    currentTurn = 0;
}

void combat::startBattle(BattleType type)
{
    currentBattle = type;
    pointerPosition = 0;

    if (type == BattleType::KnightPractice)
    {
        currentEnemy = &Parameters::knight;
        enemyName = Parameters::getHeroName(
            Parameters::Hero::Knight
        );

        battleMessage.setString(
            "The Knight challenges your party!"
        );
    }
    else
    {
        currentEnemy = &Parameters::wizard;
        enemyName = "Wizard";

        battleMessage.setString(
            "The Wizard reveals his true intentions!"
        );
    }

    currentEnemy->restoreStats();

    for (const auto& hero : Parameters::party.getMembers())
    {
        Parameters::getHeroNPC(hero).restoreStats();
    }

    battleFinished = false;
    playerWon = false;

    buildTurnOrder();

    Parameters::STARTCOMBAT = true;

    updateTurnMessage();
}

void combat::updateTurnMessage()
{
    if (battleFinished || turnOrder.empty())
    {
        return;
    }

    battleMessage.setString(
        turnOrder[currentTurn].name + "'s turn."
    );
}

void combat::checkBattleResult()
{
    if (currentEnemy == nullptr)
    {
        return;
    }

    if (!currentEnemy->isAlive())
    {
        battleFinished = true;
        playerWon = true;

        battleMessage.setString(
            "Victory! Press ENTER to continue."
        );

        return;
    }

    bool partyAlive = false;

    for (const auto& hero : Parameters::party.getMembers())
    {
        if (Parameters::getHeroNPC(hero).isAlive())
        {
            partyAlive = true;
            break;
        }
    }

    if (!partyAlive)
    {
        battleFinished = true;
        playerWon = false;

        battleMessage.setString(
            "Defeat! Press ENTER to continue."
        );
    }
}

void combat::advanceTurn()
{
    checkBattleResult();

    if (battleFinished || turnOrder.empty())
    {
        return;
    }

    do
    {
        currentTurn++;

        if (currentTurn >= static_cast<int>(turnOrder.size()))
        {
            currentTurn = 0;
        }

    } while (!turnOrder[currentTurn].character->isAlive());

    pointerPosition = 0;

    updateTurnMessage();
}

void combat::enemyAttack()
{
    std::vector<CombatTurn> livingHeroes;

    for (const auto& turn : turnOrder)
    {
        if (!turn.isEnemy && turn.character->isAlive())
        {
            livingHeroes.push_back(turn);
        }
    }

    if (livingHeroes.empty())
    {
        checkBattleResult();
        return;
    }

    int targetIndex = rand() % livingHeroes.size();

    CombatTurn& target = livingHeroes[targetIndex];

    int oldHP = target.character->getHP();

    int damage = currentEnemy->attack();

    target.character->recieveAttack(damage);

    int actualDamage =
        oldHP - target.character->getHP();

    std::string message =
        enemyName + " attacks " +
        target.name + " for " +
        std::to_string(actualDamage) + " damage!";

    advanceTurn();

    if (!battleFinished)
    {
        battleMessage.setString(
            message + "\n" +
            turnOrder[currentTurn].name + "'s turn."
        );
    }
}

void combat::update(const float& dt)
{
    centre = menuView.getCenter();

    if (currentEnemy == nullptr)
    {
        return;
    }

    currentEnemy->update(dt);

    std::string partyDisplay = "Party\n\n";

    for (const auto& hero : Parameters::party.getMembers())
    {
        NPC& member = Parameters::getHeroNPC(hero);

        partyDisplay += Parameters::getHeroName(hero);
        partyDisplay += "\nHP: ";
        partyDisplay += std::to_string(member.getHP());
        partyDisplay += "/";
        partyDisplay += std::to_string(member.getMaxHP());

        partyDisplay += "   MP: ";
        partyDisplay += std::to_string(member.getMP());
        partyDisplay += "/";
        partyDisplay += std::to_string(member.getMaxMP());

        partyDisplay += "\n\n";
    }

    partyText.setString(partyDisplay);

    std::string enemyDisplay = enemyName;

    enemyDisplay += "\n\nHP: ";
    enemyDisplay += std::to_string(currentEnemy->getHP());
    enemyDisplay += "/";
    enemyDisplay += std::to_string(currentEnemy->getMaxHP());

    enemyDisplay += "\nMP: ";
    enemyDisplay += std::to_string(currentEnemy->getMP());
    enemyDisplay += "/";
    enemyDisplay += std::to_string(currentEnemy->getMaxMP());

    enemyText.setString(enemyDisplay);
}

void combat::render()
{
    beginMenuRender();

    CombatBox.setPosition(32.f, 360.f);
    HealthBox.setPosition(32.f, 360.f);
    ActBox.setPosition(372.f, 360.f);
    EnemyBox.setPosition(612.f, 360.f);

    window.draw(CombatBox);
    window.draw(HealthBox);
    window.draw(ActBox);
    window.draw(EnemyBox);

    partyText.setPosition(47.f, 370.f);
    text.setPosition(402.f, 370.f);
    enemyText.setPosition(627.f, 370.f);
    battleMessage.setPosition(32.f, 295.f);

    window.draw(partyText);
    window.draw(text);
    window.draw(enemyText);
    window.draw(battleMessage);

    updatePointerPosition(
        pointer,
        387.f,
        379.f,
        Parameters::font.getLineSpacing(16) * 2.f
    );

    window.draw(pointer);

    if (currentEnemy != nullptr)
    {
        sf::Sprite enemySprite =
            static_cast<const sf::Sprite&>(*currentEnemy);

        enemySprite.setScale(-3.f, 3.f);
        enemySprite.setPosition(800.f, 80.f);

        window.draw(enemySprite);
    }

    endMenuRender();
}

void combat::Attack()
{
    if (battleFinished ||
        turnOrder.empty() ||
        currentEnemy == nullptr)
    {
        return;
    }

    CombatTurn& attacker = turnOrder[currentTurn];

    if (attacker.isEnemy)
    {
        return;
    }

    int oldHP = currentEnemy->getHP();

    int damage = attacker.character->attack();

    currentEnemy->recieveAttack(damage);

    int actualDamage =
        oldHP - currentEnemy->getHP();

    std::string message =
        attacker.name + " attacks " +
        enemyName + " for " +
        std::to_string(actualDamage) + " damage!";

    advanceTurn();

    if (!battleFinished)
    {
        battleMessage.setString(
            message + "\n" +
            turnOrder[currentTurn].name + "'s turn."
        );
    }
}

void combat::Skills()
{
    battleMessage.setString(
        "Skills are not available yet."
    );
}

void combat::Items()
{
    battleMessage.setString(
        "No combat items available."
    );
}

void combat::Inspect()
{
    if (currentEnemy == nullptr)
    {
        return;
    }

    battleMessage.setString(
        enemyName +
        "\nSTR: " +
        std::to_string(currentEnemy->getAttribute(0)) +
        "   END: " +
        std::to_string(currentEnemy->getAttribute(1)) +
        "   DEX: " +
        std::to_string(currentEnemy->getAttribute(2))
    );
}

void combat::Flee()
{
    battleMessage.setString(
        "You cannot flee from this battle!"
    );
}

void combat::finishBattle()
{
    if (currentBattle == BattleType::KnightPractice)
    {
        Parameters::knightChallengeWon = playerWon;

        Parameters::knightQuest =
            Parameters::QuestStage::Completed;

        Parameters::knightResultPending = true;

        // Restore the party after the practice battle
        for (const auto& hero :
            Parameters::party.getMembers())
        {
            Parameters::getHeroNPC(hero).restoreStats();
        }

        Parameters::knight.restoreStats();
    }
    else if (currentBattle == BattleType::WizardBoss)
    {
        Parameters::wizardDefeated = playerWon;

        Parameters::wizardResultPending = true;

        // Restore the party
        for (const auto& hero :
            Parameters::party.getMembers())
        {
            Parameters::getHeroNPC(hero).restoreStats();
        }

        // Restore the Wizard if the player loses
        if (!playerWon)
        {
            Parameters::wizard.restoreStats();
        }
    }

    Parameters::STARTCOMBAT = false;
}

void combat::handleEvent(const sf::Event& event)
{
    if (event.type != sf::Event::KeyPressed)
    {
        return;
    }

    if (battleFinished)
    {
        if (event.key.code == sf::Keyboard::Enter)
        {
            finishBattle();
        }

        return;
    }

    if (turnOrder.empty())
    {
        return;
    }

    // Enemy turn
    if (turnOrder[currentTurn].isEnemy)
    {
        if (event.key.code == sf::Keyboard::Enter)
        {
            enemyAttack();
        }

        return;
    }

    Menu::handleEvent(event);

    if (event.key.code == sf::Keyboard::Enter)
    {
        switch (pointerPosition)
        {
        case 0:
            Attack();
            break;

        case 1:
            Skills();
            break;

        case 2:
            Items();
            break;

        case 3:
            Inspect();
            break;

        case 4:
            Flee();
            break;
        }
    }
}

combat::~combat() = default;