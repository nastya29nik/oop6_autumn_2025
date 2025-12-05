#pragma once

#include "npc.h"
#include "visitor.h"

namespace dungeon {

class Dragon;
class Knight;
class Princess;

class FightVisitor : public NPCVisitor {
public:
    FightVisitor(const NPC& attacker);

    bool Victory() const;

    void Visit(Dragon& dragon) override;

    void Visit(Knight& knight) override;
    
    void Visit(Princess& princess) override;

private:
    const NPC& attacker;
    bool victory;
};

} // namespace dungeon