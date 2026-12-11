#pragma once //insure that this header file is included only once and there will no multiple definition of the same thing
#include <SFML/Graphics.hpp>
#include <tmxlite/Map.hpp>
#include <tmxlite/ObjectGroup.hpp>
#include "NPC.h"
#include "player.h"

class Party;
class Inventory;

struct Parameters {

    enum class MapType
    {
        Village,
        Forest,
        House
    };

    enum class GameState
    {
        Title,
        CharacterSelection,
        Exploration,
        Pause,
        Dialogue,
        SaveSelection,
        Shop,
        Settings
    };

    enum class Hero
    {
        Tank,
        Engineer,
        Mage,
        Knight
    };

    static Hero selectedHero;
    static std::string getSelectedHeroName();
    static std::string getHeroName(Hero hero);
    static std::string getHeroClass(Hero hero);
    static Party party;
    static Inventory inventory;
    static int gold;

    static bool recruitHero(Hero hero);

    static NPC& getHeroNPC(Hero hero);

    enum class QuestStage
    {
        NotStarted,
        InProgress,
        Completed,
        Recruited
    };

    static QuestStage skochQuest;
    static QuestStage davequaviousQuest;
    static QuestStage fairyQuest;
    static bool fairyAway;
    static QuestStage knightQuest;
    static bool knightChallengeWon;
    static bool knightResultPending;

    static bool wizardIntroductionComplete;

    static bool wizardRelocated;
    static bool wizardDefeated;
    static bool wizardResultPending;

    static sf::Vector2f wizardOriginalPosition;
    static sf::Vector2f wizardBossPosition;

    static GameState gameState;

    static MapType currentMap;

	static constexpr int FRAME_WIDTH = 64;
    static constexpr int FRAME_HEIGHT = 64;

    static Player player;

    static NPC davequavious;
    static NPC elf; // sprites will be held a class variable when we switch to object oriented 
    static NPC orc; // 
    static NPC knight; // 
    static NPC wizard;
    static NPC brandy;
    static NPC shlur;

    static constexpr float time_step = 0.017f; //60 fps
    static constexpr float animationSpeed = 0.12f;
    static int currentFrame;

    static sf::Texture davequaviousTexture;
    static sf::Texture orcTexture;
    static sf::Texture elfTexture;
    static sf::Texture knightTexture;
    static sf::Texture wizardTexture;
    static sf::Texture brandyTexture;
    static sf::Texture shlurTexture;

    // Background
    static sf::Texture backgroundTexture;
    static sf::Sprite backgroundSprite;

    // Foreground
    static sf::Texture foregroundTexture;
    static sf::Sprite foregroundSprite; 

    static tmx::Map villageMap;
    static std::vector<sf::FloatRect> collisionRects;
    static std::vector<sf::FloatRect> boundaryRects;

    static sf::FloatRect toForestRect;
    static sf::FloatRect toVillageRect;
    static sf::FloatRect toHouseRect;
    static sf::FloatRect shopRect;

    static sf::Font font;
    static sf::Text interactText;
    static bool showInteract;

    static bool dialogueOpen;
    static std::string dialogueText;
    static std::string dialogueSpeaker;


    //TEST PARAMETERS FOR FEATURE/COMBAT, CHECK FOR OBSOLETE VALUES BEFORE SUBMISSION vvv

    static bool STARTCOMBAT;

    //TEST PARAMETERS FOR FEATURE/COMBAT, CHECK FOR OBSOLETE VALUES BEFORE SUBMISSION ^^^
};