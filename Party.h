#pragma once

#include <vector>
#include "Parameters.h"

class Party
{
public:

    Party();

    void initialise(Parameters::Hero selectedHero);

    bool addMember(Parameters::Hero hero);

    bool hasMember(Parameters::Hero hero) const;

    int getMemberCount() const;

    bool isFull() const;

    Parameters::Hero getLeader() const;

    const std::vector<Parameters::Hero>& getMembers() const;

    void reset();

private:

    std::vector<Parameters::Hero> members;

    static constexpr int MAX_MEMBERS = 4;
};