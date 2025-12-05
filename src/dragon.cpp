#include <iostream>

#include "dragon.h"

namespace dungeon {

Dragon::Dragon(int x, int y, std::string name)
    : NPC(NpcType::Dragon, x, y, std::move(name)) {}

void Dragon::Accept(NPCVisitor& visitor) {
    visitor.Visit(*this);
}

void Dragon::Print() const {
    std::cout << "Dragon: " << name << " at (" << x << ", " << y << ")" << std::endl;
}

void Dragon::Save(std::ostream& os) const {
    os << static_cast<int>(NpcType::Dragon) << " " << x << " " << y << " " << name << std::endl;
}

} // namespace dungeon