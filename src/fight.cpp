#include "dragon.h"
#include "fight.h"
#include "knight.h"
#include "princess.h"

namespace dungeon {

FightVisitor::FightVisitor(const NPC& attacker) 
    : attacker(attacker), victory(false) {}

bool FightVisitor::Victory() const {
    return victory;
}

void FightVisitor::Visit(Princess& princess) {
    if (attacker.GetType() == NpcType::Dragon) {
        victory = true;
    }
}

void FightVisitor::Visit(Dragon& dragon) {
    if (attacker.GetType() == NpcType::Knight) {
        victory = true;
    }
}

void FightVisitor::Visit(Knight& knight) {
    victory = false;
}

} // namespace dungeon