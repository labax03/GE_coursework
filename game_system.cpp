#include <SFML/Graphics.hpp>
#include <iostream>
#include <tmxlite/Map.hpp>
#include <tmxlite/ObjectGroup.hpp>
#include <vector>
#include <sstream>
#include <algorithm>
#include <cmath>
#include "Parameters.h"
#include "game_system.h"
#include "NPC.h"
#include "combat.h"
#include "Menu.h"
#include "Dialogue.h"
#include "Party.h"
#include "Inventory.h"

void GameSystems::init() {

    // Background
    Parameters::backgroundTexture.loadFromFile("Debug/res/Village_map/village_background.png");
    Parameters::foregroundTexture.loadFromFile("Debug/res/Village_map/village_foreground.png");

    if (!Parameters::font.loadFromFile(
        "Debug/res/font.ttf"))
    {
        std::cout << "Font failed to load\n";
    }

    Parameters::interactText.setFont(
        Parameters::font);

    Parameters::interactText.setString("E");

    Parameters::interactText.setCharacterSize(20);

    Parameters::interactText.setFillColor(
        sf::Color::White);

    Parameters::interactText.setOutlineThickness(2.f);

    Parameters::interactText.setOutlineColor(
        sf::Color::Black);

    // Background sprites
    Parameters::backgroundSprite.setTexture(Parameters::backgroundTexture);
    Parameters::foregroundSprite.setTexture(Parameters::foregroundTexture);

    // Positions
    Parameters::backgroundSprite.setPosition(0.f, 0.f);
    Parameters::foregroundSprite.setPosition(0.f, 0.f);

    // Copy the existing character textures
    if (Parameters::player.getTexture())
    {
        Parameters::davequaviousTexture =
            *Parameters::player.getTexture();
    }

    if (Parameters::orc.getTexture())
    {
        Parameters::orcTexture =
            *Parameters::orc.getTexture();
    }

    if (Parameters::elf.getTexture())
    {
        Parameters::elfTexture =
            *Parameters::elf.getTexture();
    }

    if (Parameters::knight.getTexture())
    {
        Parameters::knightTexture =
            *Parameters::knight.getTexture();
    }

    // Keep pixel art sharp
    Parameters::davequaviousTexture.setSmooth(false);
    Parameters::orcTexture.setSmooth(false);
    Parameters::elfTexture.setSmooth(false);
    Parameters::knightTexture.setSmooth(false);

    // scale up every charcter apart from davequavious and shlur
    Parameters::elf.setScale(1.25f, 1.25f);
    Parameters::orc.setScale(1.25f, 1.25f);
    Parameters::knight.setScale(1.25f, 1.25f);
    Parameters::wizard.setScale(1.25f, 1.25f);
    Parameters::brandy.setScale(1.25f, 1.25f);
    Parameters::davequavious.setScale(1.f, 1.f);
    Parameters::shlur.setScale(1.f, 1.f);

    // Centre origin so scaling looks better
    Parameters::player.setOrigin(
        Parameters::FRAME_WIDTH / 2.0f,
        Parameters::FRAME_HEIGHT / 2.0f
    );
}

static void updateWizardPosition()
{
    if (Parameters::currentMap !=
        Parameters::MapType::Village)
    {
        return;
    }

    if (Parameters::wizardRelocated)
    {
        return;
    }

    if (Parameters::party.isFull())
    {
        Parameters::wizard.setPosition(
            Parameters::wizardBossPosition
        );

        Parameters::wizardRelocated = true;

        std::cout
            << "The Wizard has moved to the edge of town."
            << std::endl;
    }
}

void GameSystems::update(float dt) {

    updateWizardPosition();

    Parameters::davequavious.update(dt);
    Parameters::player.update(dt);
    Parameters::elf.update(dt);
    Parameters::orc.update(dt);
    Parameters::knight.update(dt);
    Parameters::wizard.update(dt);
    Parameters::brandy.update(dt);
    Parameters::shlur.update(dt);
}

static std::string wrapDialogueText(
    const std::string& text,
    const sf::Font& font,
    unsigned int characterSize,
    float maxWidth)
{
    std::istringstream words(text);

    std::string word;
    std::string currentLine;
    std::string wrappedText;

    sf::Text measuringText;
    measuringText.setFont(font);
    measuringText.setCharacterSize(characterSize);

    while (words >> word)
    {
        std::string testLine = currentLine.empty()
            ? word
            : currentLine + " " + word;

        measuringText.setString(testLine);

        if (!currentLine.empty() &&
            measuringText.getLocalBounds().width > maxWidth)
        {
            wrappedText += currentLine + "\n";
            currentLine = word;
        }
        else
        {
            currentLine = testLine;
        }
    }
    wrappedText += currentLine;
    return wrappedText;
}

void GameSystems::render(sf::RenderWindow& window)
{
    // Background
    window.draw(Parameters::backgroundSprite);

    // Display heroes who have not joined the party
    if (Parameters::currentMap ==
        Parameters::MapType::Village)
    {
        if (!Parameters::party.hasMember(
            Parameters::Hero::Tank))
        {
            window.draw(Parameters::orc);
        }

        if (!Parameters::party.hasMember(
            Parameters::Hero::Engineer))
        {
            window.draw(Parameters::davequavious);
        }

        if (!Parameters::party.hasMember(
            Parameters::Hero::Mage) &&
            !Parameters::fairyAway)
        {
            window.draw(Parameters::elf);
        }

        if (!Parameters::party.hasMember(
            Parameters::Hero::Knight))
        {
            window.draw(Parameters::knight);
        }

        if (!Parameters::wizardDefeated)
        {
            window.draw(Parameters::wizard);
        }
    }

    if (Parameters::currentMap ==
        Parameters::MapType::House)
    {
        window.draw(Parameters::brandy);
        window.draw(Parameters::shlur);
    }

    // Player
    window.draw(Parameters::player);

    if (Parameters::showInteract &&
        Parameters::gameState == Parameters::GameState::Exploration)
    {
        Parameters::interactText.setPosition(
            Parameters::player.getPosition().x - 10.f,
            Parameters::player.getPosition().y - 70.f);

        window.draw(
            Parameters::interactText);
    }

    // Foreground
    if (Parameters::currentMap !=
        Parameters::MapType::House)
    {
        window.draw(Parameters::foregroundSprite);
    }
    // Dialogue box
    if (Parameters::dialogueOpen)
    {
        // Save the current game camera
        sf::View previousView = window.getView();

        // Create a fixed screen view for dialogue
        sf::View dialogueView(
            sf::FloatRect(0.f, 0.f, 1024.f, 576.f)
        );

        window.setView(dialogueView);

        // Create dialogue box
        sf::RectangleShape dialogueBox(
            sf::Vector2f(960.f, 180.f)
        );

        dialogueBox.setPosition(32.f, 368.f);
        dialogueBox.setFillColor(sf::Color(0, 0, 0, 220));
        dialogueBox.setOutlineColor(sf::Color::White);
        dialogueBox.setOutlineThickness(2.f);

        // Create dialogue text
        sf::Text dialogueText;

        dialogueText.setFont(Parameters::font);
        dialogueText.setCharacterSize(20);
        dialogueText.setFillColor(sf::Color::White);

        dialogueText.setString(
            wrapDialogueText(
                Parameters::dialogueText,
                Parameters::font,
                20,
                920.f
            )
        );

        if (Parameters::dialogueSpeaker.empty())
        {
            dialogueText.setStyle(sf::Text::Italic);
            dialogueText.setPosition(52.f, 395.f);
        }
        else
        {
            dialogueText.setStyle(sf::Text::Regular);
            dialogueText.setPosition(52.f, 430.f);
        }

        sf::Text speakerText;

        speakerText.setFont(Parameters::font);
        speakerText.setCharacterSize(22);
        speakerText.setFillColor(sf::Color(255, 215, 120));
        speakerText.setStyle(sf::Text::Bold);

        speakerText.setString(Parameters::dialogueSpeaker);
        speakerText.setPosition(52.f, 383.f);

        // Draw dialogue
        window.draw(dialogueBox);
        window.draw(speakerText);
        window.draw(dialogueText);

        // Dialogue controls
        sf::Text dialogueControls;

        dialogueControls.setFont(Parameters::font);
        dialogueControls.setCharacterSize(14);
        dialogueControls.setFillColor(sf::Color(180, 180, 180));

        dialogueControls.setString("E - Continue    ESC - Close");

        sf::FloatRect controlsBounds =
            dialogueControls.getLocalBounds();

        dialogueControls.setPosition(
            972.f - controlsBounds.width - controlsBounds.left,
            520.f
        );

        window.draw(dialogueControls);

        // Restore the game camera
        window.setView(previousView);
    }
}

void updateMapBoundaries()
{
    Parameters::boundaryRects.clear();

    float mapWidth = Parameters::villageMap.getTileCount().x *
        Parameters::villageMap.getTileSize().x;

    float mapHeight = Parameters::villageMap.getTileCount().y *
        Parameters::villageMap.getTileSize().y;

    float thickness = 100.f; // thickness of the collision boundaries

    // Left boundary
    Parameters::boundaryRects.emplace_back(-thickness, 0.f, thickness, mapHeight);
    // Right boundary
    Parameters::boundaryRects.emplace_back(mapWidth, 0.f, thickness, mapHeight);
    // Top boundary
    Parameters::boundaryRects.emplace_back(0.f, -thickness, mapWidth, thickness);
    // Bottom boundary
    Parameters::boundaryRects.emplace_back(0.f, mapHeight, mapWidth, thickness);
}

void loadHouseMap()
{
    Parameters::collisionRects.clear();

    Parameters::villageMap.load(
        "Debug/res/Village_map/brandy_house/brandy_house.tmx");
    updateMapBoundaries();

    Parameters::backgroundTexture.loadFromFile(
        "Debug/res/Village_map/brandy_house/brandy_house.png");

    //Reset background sprite to match house dimensions
    Parameters::backgroundSprite.setTexture(
        Parameters::backgroundTexture, true);

    Parameters::currentMap =
        Parameters::MapType::House;

    for (const auto& layer : Parameters::villageMap.getLayers())
    {
        if (layer->getName() == "spawns")
        {
            auto* objectLayer =
                dynamic_cast<tmx::ObjectGroup*>(layer.get());

            if (!objectLayer)
                continue;

            for (const auto& object : objectLayer->getObjects())
            {
                if (object.getName() == "HouseSpawn")
                {
                    Parameters::player.setPosition(
                        object.getPosition().x,
                        object.getPosition().y
                    );
                }

                if (object.getName() == "toVillage")
                {
                    Parameters::toVillageRect =
                    {
                        object.getPosition().x,
                        object.getPosition().y,
                        object.getAABB().width,
                        object.getAABB().height
                    };
                }
                if (object.getName() == "BrandySpawn")
                {
                    Parameters::brandy.setPosition(
                        object.getPosition().x,
                        object.getPosition().y
                    );
                }

                if (object.getName() == "ShlurSpawn")
                {
                    Parameters::shlur.setPosition(
                        object.getPosition().x,
                        object.getPosition().y
                    );
                }
            }
        }
    }
    for (const auto& layer : Parameters::villageMap.getLayers())
    {
        if (layer->getName() == "collisions")
        {
            auto* objectLayer =
                dynamic_cast<tmx::ObjectGroup*>(layer.get());

            if (!objectLayer)
                continue;

            for (const auto& object : objectLayer->getObjects())
            {
                Parameters::collisionRects.emplace_back(
                    object.getPosition().x,
                    object.getPosition().y,
                    object.getAABB().width,
                    object.getAABB().height
                );
            }
        }
    }
}

void loadVillageMap()
{
    Parameters::collisionRects.clear();

    Parameters::villageMap.load(
        "Debug/res/village_map/village_map.tmx");
    updateMapBoundaries();

    Parameters::backgroundTexture.loadFromFile(
        "Debug/res/village_map/village_background.png");

    Parameters::foregroundTexture.loadFromFile(
        "Debug/res/village_map/village_foreground.png");

    Parameters::backgroundSprite.setTexture(
        Parameters::backgroundTexture, true);

    Parameters::foregroundSprite.setTexture(
        Parameters::foregroundTexture, true);

    Parameters::currentMap =
        Parameters::MapType::Village;

    for (const auto& layer : Parameters::villageMap.getLayers())
    {
        if (layer->getName() == "spawns")
        {
            auto* objectLayer =
                dynamic_cast<tmx::ObjectGroup*>(layer.get());

            if (!objectLayer)
                continue;

            for (const auto& object : objectLayer->getObjects())
            {
                if (object.getName() == "PlayerSpawn")
                {
                    Parameters::player.setPosition(
                        object.getPosition().x,
                        object.getPosition().y
                    );
                }

                if (object.getName() == "toHouse")
                {
                    Parameters::toHouseRect =
                    {
                        object.getPosition().x,
                        object.getPosition().y,
                        object.getAABB().width,
                        object.getAABB().height
                    };
                }
                if (object.getName() == "shop")
                {
                    Parameters::shopRect =
                    {
                        object.getPosition().x,
                        object.getPosition().y,
                        object.getAABB().width,
                        object.getAABB().height
                    };
                }
            }
        }
    }
    for (const auto& layer : Parameters::villageMap.getLayers())
    {
        if (layer->getName() == "collisions")
        {
            auto* objectLayer =
                dynamic_cast<tmx::ObjectGroup*>(layer.get());

            if (!objectLayer)
                continue;

            for (const auto& object : objectLayer->getObjects())
            {
                Parameters::collisionRects.emplace_back(
                    object.getPosition().x,
                    object.getPosition().y,
                    object.getAABB().width,
                    object.getAABB().height
                );
            }
        }
    }
}
// Retained for compatibility with game_system.h.
void GameSystems::COMBAT() {
}
static bool isNearShop()
{
    return Parameters::currentMap ==
        Parameters::MapType::Village &&
        Parameters::player.getGlobalBounds()
        .intersects(Parameters::shopRect);
}

static NPC* findNearbyNPC()
{
    // These NPCs currently only exist in the village
    if (Parameters::currentMap != Parameters::MapType::Village)
    {
        return nullptr;
    }

    NPC* nearestNPC = nullptr;
    float nearestDistance = 80.f;

    auto checkNPC = [&](NPC& npc)
        {
            float dx = Parameters::player.getPosition().x
                - npc.getPosition().x;

            float dy = Parameters::player.getPosition().y
                - npc.getPosition().y;

            float distance = std::sqrt(dx * dx + dy * dy);

            if (distance < nearestDistance)
            {
                nearestDistance = distance;
                nearestNPC = &npc;
            }
        };

    // Wizard is available until defeated
    if (!Parameters::wizardDefeated)
    {
        checkNPC(Parameters::wizard);
    }

    // Only check heroes who have not joined the party
    if (!Parameters::party.hasMember(
        Parameters::Hero::Tank))
    {
        checkNPC(Parameters::orc);
    }

    if (!Parameters::party.hasMember(
        Parameters::Hero::Engineer))
    {
        checkNPC(Parameters::davequavious);
    }

    if (!Parameters::party.hasMember(
        Parameters::Hero::Mage))
    {
        checkNPC(Parameters::elf);
    }

    if (!Parameters::party.hasMember(
        Parameters::Hero::Knight))
    {
        checkNPC(Parameters::knight);
    }

    return nearestNPC;
}

static void checkQuestItems(NPC* npc)
{
    if (npc == &Parameters::orc)
    {
        if (Parameters::skochQuest ==
            Parameters::QuestStage::InProgress)
        {
            if (Parameters::inventory.removeItem(
                ItemType::Bandage))
            {
                Parameters::skochQuest =
                    Parameters::QuestStage::Completed;
            }
        }
    }
    else if (npc == &Parameters::davequavious)
    {
        if (Parameters::davequaviousQuest ==
            Parameters::QuestStage::InProgress)
        {
            if (Parameters::inventory.removeItem(
                ItemType::Cog))
            {
                Parameters::davequaviousQuest =
                    Parameters::QuestStage::Completed;
            }
        }
    }
}

static bool startNPCDialogue(Dialogue& dialogue, NPC* npc)
{
    std::string heroName =
        Parameters::getSelectedHeroName();

    // WIZARD
    if (npc == &Parameters::wizard)
    {
        if (Parameters::party.isFull() &&
            Parameters::wizardRelocated)
        {
            // Final boss dialogue
            if (!dialogue.loadFromFile(
                "Debug/res/dialogue/wizard_betrayal.txt",
                "Wizard"))
            {
                return false;
            }

            dialogue.insertLine(
                1,
                heroName,
                "We're all here. What happens now?"
            );

            dialogue.insertLine(
                4,
                heroName,
                "What are you talking about?"
            );

            dialogue.insertLine(
                6,
                heroName,
                "We won't let you get away with this!"
            );
        }
        else
        {
            // Original introduction dialogue
            if (!dialogue.loadFromFile(
                "Debug/res/dialogue/wizard_dialogue.txt",
                "Wizard"))
            {
                return false;
            }

            dialogue.insertLine(4, heroName, "Huh?");
            dialogue.insertLine(10, heroName, "Sure!");
            dialogue.insertLine(13, heroName, heroName);

            if (Parameters::wizardIntroductionComplete)
            {
                dialogue.limitLines(1);

                dialogue.replaceLine(
                    0,
                    "Wizard",
                    "Meet me at the edge of town when "
                    "you've gathered everyone!"
                );
            }
            else if (Parameters::selectedHero ==
                Parameters::Hero::Engineer)
            {
                dialogue.replaceLine(
                    14, "Wizard", "Bruh. Whatever..."
                );
            }
            else
            {
                dialogue.replaceLine(
                    14,
                    "Wizard",
                    heroName + "! What a marvellous name!"
                );
            }
        }
    }

    // SKOCH
    else if (npc == &Parameters::orc)
    {
        if (!dialogue.loadFromFile(
            "Debug/res/dialogue/skoch_dialogue.txt",
            "Skoch Onderox"))
        {
            return false;
        }

        checkQuestItems(npc);

        if (Parameters::skochQuest ==
            Parameters::QuestStage::Completed)
        {
            dialogue.skipLines(7);

            dialogue.insertLine(
                0,
                heroName,
                "Here's a bandage for that toe!"
            );
        }
        else if (Parameters::skochQuest ==
            Parameters::QuestStage::InProgress)
        {
            dialogue.limitLines(1);

            dialogue.replaceLine(
                0,
                "Skoch Onderox",
                "Any luck finding a bandage for my toe?"
            );
        }
        else
        {
            dialogue.limitLines(7);

            dialogue.insertLine(
                1,
                "",
                "You take a closer look at the house. "
                "You can tell it once resembled a house. "
                "Since he told you that was the case."
            );

            dialogue.insertLine(
                2,
                heroName,
                "Not particularly?"
            );

            dialogue.insertLine(
                8,
                heroName,
                "Well I can't help much with the other things but I can maybe find you a bandage for that toe."
            );
        }
    }

    // DAVEQUAVIOUS
    else if (npc == &Parameters::davequavious)
    {
        if (!dialogue.loadFromFile(
            "Debug/res/dialogue/davequavious_dialogue.txt",
            "Davequavious Buckfast"))
        {
            return false;
        }

        checkQuestItems(npc);

        if (Parameters::davequaviousQuest ==
            Parameters::QuestStage::Completed)
        {
            dialogue.skipLines(4);

            dialogue.insertLine(
                2,
                "",
                "Davequavious smoulders at you."
            );

            dialogue.insertLine(
                3,
                "",
                "I guess that's what he meant by *handsomely*"
            );
        }
        else if (Parameters::davequaviousQuest ==
            Parameters::QuestStage::InProgress)
        {
            dialogue.limitLines(1);

            dialogue.replaceLine(
                0,
                "Davequavious Buckfast",
                "Have you managed to get that cog yet?"
            );
        }
        else
        {
            dialogue.limitLines(4);

            dialogue.insertLine(
                3, heroName, "What happened?");

            dialogue.insertLine(
                5, heroName, "Sure thing!");
        }
    }

    // FAIRY
    else if (npc == &Parameters::elf)
    {
        if (!dialogue.loadFromFile(
            "Debug/res/dialogue/fairy_dialogue.txt",
            "Eliza Tinkletoes"))
        {
            return false;
        }

        dialogue.insertLine(
            2,
            heroName,
            "Of course, what do you need?"
        );

        dialogue.insertLine(
            4,
            heroName,
            "...oh!"
        );

        dialogue.insertLine(6, "", "...");
        dialogue.insertLine(7, "", "...");
        dialogue.insertLine(8, "", "...");

        dialogue.insertLine(
            9,
            "",
            "You give the antidote to the sick citizen."
        );

        dialogue.insertLine(
            11,
            "Sick Citizen",
            "Thank you ma'am I really did not have the money to pay those medical bills."
        );

        dialogue.insertLine(
            13,
            heroName,
            "Wow it worked! What did you put in this? It could help me on my journey."
        );
    }

    // DARK ELF
    else if (npc == &Parameters::knight)
    {
        if (!dialogue.loadFromFile(
            "Debug/res/dialogue/knight_dialogue.txt",
            "Sir S. Biznus"))
        {
            return false;
        }

        if (Parameters::knightQuest ==
            Parameters::QuestStage::Completed)
        {
            if (Parameters::knightChallengeWon)
            {
                // Winning dialogue
                dialogue.skipLines(4);
                dialogue.limitLines(2);
            }
            else
            {
                // Losing dialogue
                dialogue.skipLines(6);
                dialogue.limitLines(2);
            }
        }
        else if (Parameters::knightQuest ==
            Parameters::QuestStage::InProgress)
        {
            dialogue.limitLines(1);

            dialogue.replaceLine(
                0,
                "Siri S. Biznus",
                "Are you ready to prove yourself?"
            );
        }
        else
        {
            dialogue.limitLines(4);

            dialogue.insertLine(
                1, heroName, "What happened?");

            dialogue.insertLine(
                4,
                heroName,
                "That's what I'm doing! Why don't you join me? "
                "We have a better chance if we work together."
            );
        }
    }
    else
    {
        return false;
    }

    // Start the conversation
    dialogue.start();

    Parameters::dialogueOpen = dialogue.isActive();
    Parameters::dialogueText = dialogue.getVisibleLine();
    Parameters::dialogueSpeaker = dialogue.getCurrentSpeaker();

    if (!dialogue.isActive())
    {
        return false;
    }

    Parameters::gameState = Parameters::GameState::Dialogue;

    return true;
}

static void updateFairySequence(
    Dialogue& dialogue,
    NPC* npc)
{
    if (npc != &Parameters::elf ||
        !dialogue.isActive())
    {
        return;
    }

    bool waiting =
        dialogue.getCurrentSpeaker().empty() &&
        dialogue.getCurrentLine() == "...";

    if (waiting)
    {
        Parameters::fairyAway = true;

        if (Parameters::fairyQuest ==
            Parameters::QuestStage::NotStarted)
        {
            Parameters::inventory.addItem(
                ItemType::Antidote
            );

            Parameters::fairyQuest =
                Parameters::QuestStage::InProgress;
        }
    }
    else if (Parameters::fairyAway)
    {
        Parameters::fairyAway = false;

        if (Parameters::inventory.removeItem(
            ItemType::Antidote))
        {
            Parameters::fairyQuest =
                Parameters::QuestStage::Completed;
        }
    }
}

static void completeNPCConversation(NPC* npc)
{
    if (npc == nullptr)
    {
        return;
    }

    if (npc == &Parameters::wizard)
    {
        Parameters::wizardIntroductionComplete = true;
        return;
    }

    Parameters::QuestStage* quest = nullptr;
    Parameters::Hero hero = Parameters::selectedHero;

    if (npc == &Parameters::orc)
    {
        quest = &Parameters::skochQuest;
        hero = Parameters::Hero::Tank;
    }
    else if (npc == &Parameters::davequavious)
    {
        quest = &Parameters::davequaviousQuest;
        hero = Parameters::Hero::Engineer;
    }
    else if (npc == &Parameters::elf)
    {
        quest = &Parameters::fairyQuest;
        hero = Parameters::Hero::Mage;
    }
    else if (npc == &Parameters::knight)
    {
        quest = &Parameters::knightQuest;
        hero = Parameters::Hero::Knight;
    }

    if (quest == nullptr)
    {
        return;
    }

    if (*quest == Parameters::QuestStage::NotStarted)
    {
        *quest = Parameters::QuestStage::InProgress;
    }
    else if (*quest == Parameters::QuestStage::Completed)
    {
        Parameters::recruitHero(hero);
    }
}

int main()
{

    sf::RenderWindow window(
        sf::VideoMode::getDesktopMode(),
        "ScorchQuest",
        sf::Style::Fullscreen
    );

    window.setKeyRepeatEnabled(false);

    std::cout << "Maximum texture size: "
        << sf::Texture::getMaximumSize()
        << std::endl;

    if (!Parameters::villageMap.load(
        "Debug/res/village_map/village_map.tmx"))
    {
        std::cout << "Map failed to load" << std::endl;
        return -1;
    }

    GameSystems::init();

    sf::View camera;
    camera.setSize(1024.f, 576.f);
    camera.setCenter(Parameters::player.getPosition());

    window.setView(camera);
    combat battle(window);

    TitleMenu titleMenu(window);
    PauseMenu pauseMenu(window);
    CharacterMenu characterMenu(window);
    ShopMenu shopMenu(window);

    Dialogue dialogue;

    NPC* activeDialogueNPC = nullptr;

    // move player to PlayerSpawn object
    for (const auto& layer : Parameters::villageMap.getLayers())
    {
        if (layer->getName() == "spawns")
        {
            auto* objectLayer =
                dynamic_cast<tmx::ObjectGroup*>(layer.get());

            if (!objectLayer)
                continue;

            for (const auto& object : objectLayer->getObjects())
            {
                if (object.getName() == "PlayerSpawn")
                {
                    Parameters::player.setPosition(
                        object.getPosition().x,
                        object.getPosition().y
                    );
                }
                if (object.getName() == "toVillage")
                {
                    Parameters::toVillageRect =
                    {
                        object.getPosition().x,
                        object.getPosition().y,
                        object.getAABB().width,
                        object.getAABB().height
                    };
                }
                if (object.getName() == "toHouse")
                {
                    Parameters::toHouseRect =
                    {
                        object.getPosition().x,
                        object.getPosition().y,
                        object.getAABB().width,
                        object.getAABB().height
                    };
                }

                if (object.getName() == "shop")
                {
                    Parameters::shopRect =
                    {
                        object.getPosition().x,
                        object.getPosition().y,
                        object.getAABB().width,
                        object.getAABB().height
                    };
                }

                if (object.getName() == "DavequaviousSpawn")
                {
                    Parameters::davequavious.setPosition(
                        object.getPosition().x,
                        object.getPosition().y
                    );
                }
                if (object.getName() == "KnightSpawn")
                {
                    Parameters::knight.setPosition(
                        object.getPosition().x,
                        object.getPosition().y
                    );
                }
                if (object.getName() == "FairySpawn")
                {
                    Parameters::elf.setPosition(
                        object.getPosition().x,
                        object.getPosition().y
                    );
                }
                if (object.getName() == "OrcSpawn")
                {
                    Parameters::orc.setPosition(
                        object.getPosition().x,
                        object.getPosition().y
                    );
                }
                if (object.getName() == "WizardSpawn")
                {
                    Parameters::wizardOriginalPosition =
                        sf::Vector2f(
                            object.getPosition().x,
                            object.getPosition().y
                        );

                    Parameters::wizard.setPosition(
                        Parameters::wizardOriginalPosition
                    );
                }

                if (object.getName() == "WizardBossSpawn")
                {
                    Parameters::wizardBossPosition =
                        sf::Vector2f(
                            object.getPosition().x,
                            object.getPosition().y
                        );
                }
                if (object.getName() == "BrandySpawn")
                {
                    Parameters::brandy.setPosition(
                        object.getPosition().x,
                        object.getPosition().y
                    );
                }
                if (object.getName() == "ShlurSpawn")
                {
                    Parameters::shlur.setPosition(
                        object.getPosition().x,
                        object.getPosition().y
                    );
                }
            }
        }
    }

    // load collision rectangles
    for (const auto& layer : Parameters::villageMap.getLayers())
    {
        if (layer->getName() == "collisions")
        {
            auto* objectLayer =
                dynamic_cast<tmx::ObjectGroup*>(layer.get());

            if (!objectLayer)
                continue;

            for (const auto& object : objectLayer->getObjects())
            {
                Parameters::collisionRects.emplace_back(
                    object.getPosition().x,
                    object.getPosition().y,
                    object.getAABB().width,
                    object.getAABB().height

                );
            }
        }
    }

    //Initalise map collision boundaries
    updateMapBoundaries();

    while (window.isOpen())
    {
        bool interactPressed = false;

        sf::Event event;

        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }

            if (Parameters::gameState ==
                Parameters::GameState::Title)
            {
                titleMenu.handleEvent(event);

                //Enter gameplay if player has selected new game or load game
                if (titleMenu.shouldStartGame())
                {
                    titleMenu.reset();
                    characterMenu.reset();

                    Parameters::skochQuest =
                        Parameters::QuestStage::NotStarted;

                    Parameters::davequaviousQuest =
                        Parameters::QuestStage::NotStarted;

                    Parameters::fairyQuest =
                        Parameters::QuestStage::NotStarted;

                    Parameters::fairyAway = false;

                    Parameters::knightQuest =
                        Parameters::QuestStage::NotStarted;

                    Parameters::knightChallengeWon = false;
                    Parameters::knightResultPending = false;
                    Parameters::STARTCOMBAT = false;

                    Parameters::wizardIntroductionComplete = false;

                    Parameters::wizardRelocated = false;

                    Parameters::wizardDefeated = false;
                    Parameters::wizardResultPending = false;

                    Parameters::wizard.restoreStats();

                    loadVillageMap();

                    Parameters::wizard.setPosition(
                        Parameters::wizardOriginalPosition
                    );

                    activeDialogueNPC = nullptr;

                    Parameters::gameState =
                        Parameters::GameState::CharacterSelection;
                }
                continue; // Skip the rest of the loop if title screen is active
            }

            if (Parameters::gameState ==
                Parameters::GameState::CharacterSelection)
            {
                characterMenu.handleEvent(event);
                continue;
            }

            if (Parameters::gameState ==
                Parameters::GameState::Shop)
            {
                shopMenu.handleEvent(event);

                continue;
            }

            // Handle dialogue input
            if (Parameters::gameState ==
                Parameters::GameState::Dialogue)
            {
                if (event.type == sf::Event::KeyPressed)
                {
                    if (event.key.code == sf::Keyboard::E)
                    {
                        dialogue.advance();

                        updateFairySequence(
                            dialogue,
                            activeDialogueNPC
                        );

                        Parameters::dialogueOpen = dialogue.isActive();
                        Parameters::dialogueText = dialogue.getVisibleLine();
                        Parameters::dialogueSpeaker = dialogue.getCurrentSpeaker();

                        // Return to exploration when dialogue finishes
                        if (!dialogue.isActive())
                        {
                            if (Parameters::wizardDefeated)
                            {
                                activeDialogueNPC = nullptr;

                                Parameters::dialogueOpen = false;
                                Parameters::dialogueText.clear();
                                Parameters::dialogueSpeaker.clear();

                                titleMenu.reset();

                                Parameters::gameState =
                                    Parameters::GameState::Title;

                                continue;
                            }

                            bool startKnightBattle =
                                activeDialogueNPC == &Parameters::knight &&
                                Parameters::selectedHero != Parameters::Hero::Knight &&
                                (
                                    Parameters::knightQuest ==
                                    Parameters::QuestStage::NotStarted ||
                                    Parameters::knightQuest ==
                                    Parameters::QuestStage::InProgress
                                    );

                            bool startWizardBattle =
                                activeDialogueNPC == &Parameters::wizard &&
                                Parameters::party.isFull() &&
                                Parameters::wizardRelocated;

                            completeNPCConversation(activeDialogueNPC);

                            activeDialogueNPC = nullptr;

                            Parameters::gameState =
                                Parameters::GameState::Exploration;

                            // Knight practice battle
                            if (startKnightBattle)
                            {
                                battle.startBattle(
                                    combat::BattleType::KnightPractice
                                );
                            }

                            // Wizard final boss battle
                            else if (startWizardBattle)
                            {
                                battle.startBattle(
                                    combat::BattleType::WizardBoss
                                );
                            }
                        }
                    }
                    else if (event.key.code == sf::Keyboard::Escape)
                    {
                        if (Parameters::wizardDefeated)
                        {
                            continue;
                        }
                        if (activeDialogueNPC == &Parameters::elf)
                        {
                            Parameters::fairyAway = false;

                            if (Parameters::fairyQuest !=
                                Parameters::QuestStage::Recruited)
                            {
                                Parameters::inventory.removeItem(
                                    ItemType::Antidote
                                );

                                Parameters::fairyQuest =
                                    Parameters::QuestStage::NotStarted;
                            }
                        }

                        dialogue.close();

                        Parameters::dialogueOpen = false;
                        Parameters::dialogueText.clear();
                        Parameters::dialogueSpeaker.clear();

                        activeDialogueNPC = nullptr;

                        Parameters::gameState =
                            Parameters::GameState::Exploration;
                    }
                }

                continue;
            }

            if (event.type == sf::Event::KeyPressed &&
                event.key.code == sf::Keyboard::E &&
                Parameters::gameState == Parameters::GameState::Exploration)
            {
                interactPressed = true;
            }

            if (event.type == sf::Event::KeyPressed &&
                event.key.code == sf::Keyboard::Escape &&
                !Parameters::STARTCOMBAT)

            {
                if (Parameters::gameState ==
                    Parameters::GameState::Pause)
                {
                    Parameters::gameState =
                        Parameters::GameState::Exploration;
                }
                else if (Parameters::gameState ==
                    Parameters::GameState::Exploration)
                {
                    Parameters::gameState =
                        Parameters::GameState::Pause;
                }
            }

            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::I &&
                    !Parameters::STARTCOMBAT)
                {
                    if (Parameters::gameState ==
                        Parameters::GameState::Exploration)
                    {
                        Parameters::gameState =
                            Parameters::GameState::Pause;
                    }
                    else if (Parameters::gameState ==
                        Parameters::GameState::Pause)
                    {
                        Parameters::gameState =
                            Parameters::GameState::Exploration;
                    }
                }
                else if (Parameters::gameState ==
                    Parameters::GameState::Pause)
                {
                    pauseMenu.handleEvent(event);
                }

                else if (Parameters::STARTCOMBAT) {
                    battle.handleEvent(event);

                }
            }
        }

        static sf::Clock clock;
        const float dt = clock.restart().asSeconds();

        if (Parameters::knightResultPending &&
            !Parameters::STARTCOMBAT)
        {
            Parameters::knightResultPending = false;

            if (startNPCDialogue(
                dialogue,
                &Parameters::knight))
            {
                activeDialogueNPC = &Parameters::knight;
            }
        }

        if (Parameters::wizardResultPending &&
            !Parameters::STARTCOMBAT)
        {
            Parameters::wizardResultPending = false;

            if (Parameters::wizardDefeated)
            {
                if (dialogue.loadFromFile(
                    "Debug/res/dialogue/ending_dialogue.txt",
                    ""))
                {
                    dialogue.start();

                    activeDialogueNPC = nullptr;

                    Parameters::dialogueOpen = dialogue.isActive();

                    Parameters::dialogueText =
                        dialogue.getVisibleLine();

                    Parameters::dialogueSpeaker =
                        dialogue.getCurrentSpeaker();

                    Parameters::gameState =
                        Parameters::GameState::Dialogue;
                }
                else
                {
                    std::cout << "Failed to load ending dialogue."
                        << std::endl;

                    Parameters::gameState =
                        Parameters::GameState::Title;
                }
            }
            else
            {
                Parameters::gameState =
                    Parameters::GameState::Exploration;
            }
        }

        if (Parameters::gameState ==
            Parameters::GameState::Title)
        {
            titleMenu.update(dt);

            window.clear();
            titleMenu.render();
            window.display();

            continue; // Skip the rest of the loop if title screen is active
        }

        if (Parameters::gameState ==
            Parameters::GameState::CharacterSelection)
        {
            characterMenu.update(dt);

            window.clear();
            characterMenu.render();
            window.display();

            continue;
        }

        if (Parameters::gameState ==
            Parameters::GameState::Shop)
        {
            shopMenu.update(dt);

            window.clear();

            shopMenu.render();

            window.display();

            continue;
        }

        //Update game systems based on pause state
        if (Parameters::STARTCOMBAT)
        {
            battle.update(dt);
        }
        else
        {
            switch (Parameters::gameState)
            {
            case Parameters::GameState::Exploration:
                GameSystems::update(dt);
                break;

            case Parameters::GameState::Pause:
                pauseMenu.update(dt);
                break;

            case Parameters::GameState::Dialogue:
                dialogue.update(dt);

                Parameters::dialogueText =
                    dialogue.getVisibleLine();

                break;

            default:
                break;
            }
        }

        Parameters::showInteract = false;

        NPC* nearbyNPC = findNearbyNPC();

        if (nearbyNPC != nullptr || isNearShop())
        {
            Parameters::showInteract = true;
        }

        switch (Parameters::currentMap)
        {
        case Parameters::MapType::Village:

            if (Parameters::player.getGlobalBounds()
                .intersects(Parameters::toHouseRect))
            {
                Parameters::showInteract = true;
            }

            break;

        case Parameters::MapType::House:

            if (Parameters::player.getGlobalBounds()
                .intersects(Parameters::toVillageRect))
            {
                Parameters::showInteract = true;
            }

            break;

        default:
            break;
        }

        if (Parameters::gameState == Parameters::GameState::Exploration &&
            !Parameters::STARTCOMBAT &&
            interactPressed)
        {
            if (isNearShop())
            {
                shopMenu.reset();

                Parameters::gameState =
                    Parameters::GameState::Shop;

                interactPressed = false;

                continue;
            }

            // NPC interaction
            if (nearbyNPC != nullptr)
            {
                if (startNPCDialogue(dialogue, nearbyNPC))
                {
                    activeDialogueNPC = nearbyNPC;
                    interactPressed = false;
                }
            }

            if (Parameters::gameState ==
                Parameters::GameState::Exploration)
            {

                // Village -> House
                if (Parameters::currentMap ==
                    Parameters::MapType::Village)
                {
                    if (Parameters::player.getGlobalBounds()
                        .intersects(Parameters::toHouseRect))
                    {
                        loadHouseMap();
                    }
                }
                // House -> Village
                if (Parameters::currentMap ==
                    Parameters::MapType::House)
                {
                    if (Parameters::player.getGlobalBounds()
                        .intersects(Parameters::toVillageRect))
                    {
                        loadVillageMap();
                    }
                }

            }
        }
        //Get current map dimensions
        float mapWidth = Parameters::villageMap.getTileCount().x *
            Parameters::villageMap.getTileSize().x;

        float mapHeight = Parameters::villageMap.getTileCount().y *
            Parameters::villageMap.getTileSize().y;

        //Adjust camera zoom based on map size
        if (Parameters::currentMap == Parameters::MapType::House)
        {
            camera.setSize(1024.f, 576.f);
            camera.zoom(0.5f);
        }
        else
        {
            camera.setSize(1024.f, 576.f);
            camera.zoom(0.75f);
        }

        //Camera boundaries
        float halfViewWidth = camera.getSize().x / 2.f;
        float halfViewHeight = camera.getSize().y / 2.f;

        float minX = halfViewWidth;
        float maxX = mapWidth - halfViewWidth;

        float minY = halfViewHeight;
        float maxY = mapHeight - halfViewHeight;

        sf::Vector2f cameraPosition =
            Parameters::player.getPosition();

        // Clamp camera position to map boundaries
        if (mapWidth < camera.getSize().x)
        {
            cameraPosition.x = mapWidth / 2.f;
        }

        else

        {
            cameraPosition.x = std::max(minX,
                std::min(cameraPosition.x, maxX));
        }

        //Deal with maps smaller than the camera height
        if (mapHeight < camera.getSize().y)
        {
            cameraPosition.y = mapHeight / 2.f;
        }

        else

        {
            cameraPosition.y = std::max(minY,
                std::min(cameraPosition.y, maxY));
        }
        camera.setCenter(cameraPosition);

        window.setView(camera);

        window.clear();

        if (Parameters::STARTCOMBAT == false) {
            GameSystems::render(window);
        }
        else {
            battle.render();
        }

        if (Parameters::gameState ==
            Parameters::GameState::Pause) {
            pauseMenu.render();
        }

        window.display();

        sf::sleep(sf::seconds(Parameters::time_step));
    }

    return 0;
}
