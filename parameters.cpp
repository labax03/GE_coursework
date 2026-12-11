#pragma once //insure that this header file is included only once and there will no multiple definition of the same thing
#include <SFML/Graphics.hpp>
#include <tmxlite/Map.hpp>
#include <tmxlite/ObjectGroup.hpp>
#include "parameters.h"
#include "Party.h"
#include "Inventory.h"

    Player Parameters::player("davequavious");
    //sf::Sprite Parameters::player;

    NPC Parameters::davequavious("davequavious");
    NPC Parameters::elf("elf"); 
    NPC Parameters::knight("knight");
    NPC Parameters::orc("orc");
    NPC Parameters::wizard("wizard");
    NPC Parameters::brandy("brandy");
    NPC Parameters::shlur("shlur");
    int Parameters::currentFrame = 0;

    sf::Texture Parameters::davequaviousTexture;
    sf::Texture Parameters::orcTexture;
    sf::Texture Parameters::elfTexture;
    sf::Texture Parameters::knightTexture;
    sf::Texture Parameters::wizardTexture;
    sf::Texture Parameters::brandyTexture;
    sf::Texture Parameters::shlurTexture;

    // Background
    sf::Texture Parameters::backgroundTexture;
    sf::Sprite Parameters::backgroundSprite;

    sf::Font Parameters::font;
    sf::Text Parameters::interactText;
    bool Parameters::showInteract = false;

    bool Parameters::dialogueOpen = false;
    std::string Parameters::dialogueText = "";
    std::string Parameters::dialogueSpeaker = "";

    // Foreground
    sf::Texture Parameters::foregroundTexture;
    sf::Sprite Parameters::foregroundSprite;

    tmx::Map Parameters::villageMap;
    std::vector<sf::FloatRect> Parameters::collisionRects;
    std::vector<sf::FloatRect> Parameters::boundaryRects;

    sf::FloatRect Parameters::toForestRect;
    sf::FloatRect Parameters::toVillageRect;
    sf::FloatRect Parameters::toHouseRect;
    sf::FloatRect Parameters::shopRect;

    Parameters::MapType Parameters::currentMap =
    Parameters::MapType::Village;

    Parameters::GameState Parameters::gameState =
    Parameters::GameState::Title;

    Parameters::Hero Parameters::selectedHero =
    Parameters::Hero::Engineer;

    Party Parameters::party;
    Inventory Parameters::inventory;

    int Parameters::gold = 100;

    Parameters::QuestStage Parameters::skochQuest =
        Parameters::QuestStage::NotStarted;

    Parameters::QuestStage Parameters::davequaviousQuest =
        Parameters::QuestStage::NotStarted;

    Parameters::QuestStage Parameters::fairyQuest =
        Parameters::QuestStage::NotStarted;

    bool Parameters::fairyAway = false;

    Parameters::QuestStage Parameters::knightQuest =
        Parameters::QuestStage::NotStarted;

    bool Parameters::knightChallengeWon = false;
    bool Parameters::knightResultPending = false;

    bool Parameters::wizardIntroductionComplete = false;

    bool Parameters::wizardRelocated = false;
    bool Parameters::wizardDefeated = false;
    bool Parameters::wizardResultPending = false;

    sf::Vector2f Parameters::wizardOriginalPosition;
    sf::Vector2f Parameters::wizardBossPosition;

    //TEST PARAMETERS FOR FEATURE/COMBAT, CHECK FOR OBSOLETE VALUES BEFORE SUBMISSION vvv
    bool Parameters::STARTCOMBAT = false;
    //TEST PARAMETERS FOR FEATURE/COMBAT, CHECK FOR OBSOLETE VALUES BEFORE SUBMISSION ^^^

    std::string Parameters::getSelectedHeroName()
    {
        return getHeroName(selectedHero);
    }
    std::string Parameters::getHeroName(Hero hero)
    {
        switch (hero)
        {
        case Hero::Tank:
            return "Skoch Onderox";

        case Hero::Engineer:
            return "Davequavious Buckfast";

        case Hero::Mage:
            return "Eliza Twinkletoes";

        case Hero::Knight:
            return "Siri S. Biznus";

        default:
            return "Unknown";
        }
    }

    std::string Parameters::getHeroClass(Hero hero)
    {
        switch (hero)
        {
        case Hero::Tank:
            return "Tank";

        case Hero::Engineer:
            return "Engineer";

        case Hero::Mage:
            return "Mage";

        case Hero::Knight:
            return "Knight";

        default:
            return "Unknown";
        }
    }

    bool Parameters::recruitHero(Hero hero)
    {
        QuestStage* quest = nullptr;

        switch (hero)
        {
        case Hero::Tank:
            quest = &skochQuest;
            break;

        case Hero::Engineer:
            quest = &davequaviousQuest;
            break;

        case Hero::Mage:
            quest = &fairyQuest;
            break;

        case Hero::Knight:
            quest = &knightQuest;
            break;

        default:
            return false;
        }

        // Only recruit heroes with completed quests
        if (*quest != QuestStage::Completed)
        {
            return false;
        }

        // Add the hero to the party
        if (!party.addMember(hero))
        {
            return false;
        }

        // Update the quest stage
        *quest = QuestStage::Recruited;

        // Add the recruited hero's gold to the party
        gold += 100;

        return true;
    }

    NPC& Parameters::getHeroNPC(Hero hero)
    {
        if (hero == selectedHero)
        {
            return player;
        }

        switch (hero)
        {
        case Hero::Tank:
            return orc;

        case Hero::Engineer:
            return davequavious;

        case Hero::Mage:
            return elf;

        case Hero::Knight:
            return knight;

        default:
            return player;
        }
    }