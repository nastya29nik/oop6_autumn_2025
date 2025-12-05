#include <iostream>

#include "princess.h"

namespace dungeon {

Princess::Princess(int x, int y, std::string name)
    : NPC(NpcType::Princess, x, y, std::move(name)) {}

void Princess::Accept(NPCVisitor& visitor) {
    visitor.Visit(*this);
}

void Princess::Print() const {
    std::cout << "Princess: " << name << " at (" << x << ", " << y << ")" << std::endl;
}

void Princess::Save(std::ostream& os) const {
    os << static_cast<int>(NpcType::Princess) << " " << x << " " << y << " " << name << std::endl;
}

} // namespace dungeon