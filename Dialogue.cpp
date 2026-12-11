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
}

void Dialogue::advance()
{
    if (!active)
    {
        return;
    }

    currentLine++;

    if (currentLine >= static_cast<int>(dialogueLines.size()))
    {
        close();
    }
}

void Dialogue::close()
{
    active = false;
    currentLine = 0;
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