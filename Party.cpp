#include "Party.h"

Party::Party() = default;

void Party::initialise(Parameters::Hero selectedHero)
{
    reset();

    members.push_back(selectedHero);
}

bool Party::addMember(Parameters::Hero hero)
{
    if (isFull() || hasMember(hero))
    {
        return false;
    }

    members.push_back(hero);

    return true;
}

bool Party::hasMember(Parameters::Hero hero) const
{
    for (const auto& member : members)
    {
        if (member == hero)
        {
            return true;
        }
    }

    return false;
}

int Party::getMemberCount() const
{
    return static_cast<int>(members.size());
}

bool Party::isFull() const
{
    return getMemberCount() >= MAX_MEMBERS;
}

Parameters::Hero Party::getLeader() const
{
    if (members.empty())
    {
        return Parameters::selectedHero;
    }

    return members.front();
}

const std::vector<Parameters::Hero>& Party::getMembers() const
{
    return members;
}

void Party::reset()
{
    members.clear();
}