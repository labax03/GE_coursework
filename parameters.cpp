#pragma once //insure that this header file is included only once and there will no multiple definition of the same thing
#include <SFML/Graphics.hpp>
#include <tmxlite/Map.hpp>
#include <tmxlite/ObjectGroup.hpp>
#include "parameters.h"

    Player Parameters::DaveParty("davequavious");
    Player Parameters::knightParty("knight");
    Player Parameters::orcParty("orc");
    Player Parameters::elfParty("elf");
    //sf::Sprite Parameters::player;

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

    // Foreground
    sf::Texture Parameters::foregroundTexture;
    sf::Sprite Parameters::foregroundSprite;

    tmx::Map Parameters::villageMap;
    std::vector<sf::FloatRect> Parameters::collisionRects;
    std::vector<sf::FloatRect> Parameters::boundaryRects;

    sf::FloatRect Parameters::toForestRect;
    sf::FloatRect Parameters::toVillageRect;
    sf::FloatRect Parameters::toHouseRect;

    Parameters::MapType Parameters::currentMap =
    Parameters::MapType::Village;

    //TEST PARAMETERS FOR FEATURE/COMBAT, CHECK FOR OBSOLETE VALUES BEFORE SUBMISSION vvv
    bool Parameters::STARTCOMBAT = false;
    std::vector<Player> Parameters::Party = {Parameters::DaveParty};
    

    //TEST PARAMETERS FOR FEATURE/COMBAT, CHECK FOR OBSOLETE VALUES BEFORE SUBMISSION ^^^
