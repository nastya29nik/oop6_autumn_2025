#include <cmath>
#include <iostream>

#include "npc.h"

namespace dungeon {

NPC::NPC(NpcType t, int _x, int _y, std::string _name)
    : name(std::move(_name)), type(t), x(_x), y(_y), alive(true) {}

void NPC::Attach(std::shared_ptr<FightObserver> observer) {
    observers.push_back(observer);
}

void NPC::Notify(const NPC& defender, bool win) {
    if (win) {
        for (auto& observer : observers) {
            observer->Kill(*this, defender);
        }
    }
}

bool NPC::Close(const NPC& other, size_t distance) const {
    return std::pow(x - other.x, 2) + std::pow(y - other.y, 2) <= std::pow(distance, 2);
}

void NPC::Save(std::ostream& os) const {
    os << static_cast<int>(type) << " " << x << " " << y << " " << name << std::endl;
}

std::string NPC::GetName() const { return name; }

NpcType NPC::GetType() const { return type; }

int NPC::GetX() const { return x; }

int NPC::GetY() const { return y; }

bool NPC::IsAlive() const {
    return alive;
}

void NPC::Die() {
    alive = false;
}

} // namespace dungeon