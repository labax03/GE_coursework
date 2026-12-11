#include "Dialogue.h"
#include <fstream>
#include <iostream>

Dialogue::Dialogue() = default;

bool Dialogue::loadFromFile(
    const std::string& filepath,
    const std::string& speaker)
{
    dialogueLines.clear();
    currentLine = 0;
    active = false;

    std::ifstream file(filepath);

    if (!file.is_open())
    {
        std::cout << "Failed to load dialogue: "
            << filepath << std::endl;

        return false;
    }

    std::string line;

    while (std::getline(file, line))
    {
        if (!line.empty())
        {
            dialogueLines.push_back({ speaker, line });
        }
    }

    return !dialogueLines.empty();
}

void Dialogue::start()
{
    currentLine = 0;
    active = !dialogueLines.empty();

    resetTypewriter();
}

void Dialogue::advance()
{
    if (!active)
    {
        return;
    }

    // Reveal the full line before advancing
    if (!isLineComplete())
    {
        revealFullLine();
        return;
    }

    currentLine++;

    if (currentLine >= static_cast<int>(dialogueLines.size()))
    {
        close();
    }
    else
    {
        resetTypewriter();
    }
}

void Dialogue::close()
{
    active = false;
    currentLine = 0;

    resetTypewriter();
}

bool Dialogue::isActive() const
{
    return active;
}

std::string Dialogue::getCurrentLine() const
{
    if (!active ||
        currentLine >= static_cast<int>(dialogueLines.size()))
    {
        return "";
    }

    return dialogueLines[currentLine].text;
}

std::string Dialogue::getCurrentSpeaker() const
{
    if (!active ||
        currentLine >= static_cast<int>(dialogueLines.size()))
    {
        return "";
    }

    return dialogueLines[currentLine].speaker;
}

void Dialogue::insertLine(
    int index,
    const std::string& speaker,
    const std::string& text)
{
    if (index < 0 ||
        index > static_cast<int>(dialogueLines.size()))
    {
        return;
    }

    dialogueLines.insert(
        dialogueLines.begin() + index,
        { speaker, text }
    );
}
void Dialogue::replaceLine(
    int index,
    const std::string& speaker,
    const std::string& text)
{
    if (index < 0 ||
        index >= static_cast<int>(dialogueLines.size()))
    {
        return;
    }

    dialogueLines[index].speaker = speaker;
    dialogueLines[index].text = text;
}

void Dialogue::limitLines(int count)
{
    if (count >= 0 &&
        count < static_cast<int>(dialogueLines.size()))
    {
        dialogueLines.resize(count);
    }
}

void Dialogue::update(float dt)
{
    if (!active || isLineComplete())
    {
        return;
    }

    typewriterTimer += dt;

    while (typewriterTimer >= typewriterSpeed &&
        !isLineComplete())
    {
        typewriterTimer -= typewriterSpeed;
        visibleCharacters++;
    }
}

void Dialogue::resetTypewriter()
{
    typewriterTimer = 0.f;
    visibleCharacters = 0;
}

void Dialogue::revealFullLine()
{
    visibleCharacters = getCurrentLine().size();
}

bool Dialogue::isLineComplete() const
{
    return visibleCharacters >= getCurrentLine().size();
}

std::string Dialogue::getVisibleLine() const
{
    return getCurrentLine().substr(0, visibleCharacters);
}

void Dialogue::skipLines(int count)
{
    if (count <= 0)
    {
        return;
    }

    if (count >= static_cast<int>(dialogueLines.size()))
    {
        dialogueLines.clear();
    }
    else
    {
        dialogueLines.erase(
            dialogueLines.begin(),
            dialogueLines.begin() + count
        );
    }

    currentLine = 0;
    resetTypewriter();
}