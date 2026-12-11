#pragma once

#include <string>
#include <vector>

struct DialogueLine
{
    std::string speaker;
    std::string text;
};

class Dialogue
{
public:
    Dialogue();

    bool loadFromFile(
        const std::string& filepath,
        const std::string& speaker
    );

    void start();
    void advance();
    void close();

    bool isActive() const;

    std::string getCurrentLine() const;

    std::string getCurrentSpeaker() const;

    void insertLine(
        int index,
        const std::string& speaker,
        const std::string& text
    );

    void replaceLine(
        int index,
        const std::string& speaker,
        const std::string& text
    );

private:
    std::vector<DialogueLine> dialogueLines;

    int currentLine = 0;
    bool active = false;
};