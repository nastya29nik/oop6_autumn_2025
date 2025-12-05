#include <iostream>

#include "knight.h"

namespace dungeon {

Knight::Knight(int x, int y, std::string name)
    : NPC(NpcType::Knight, x, y, std::move(name)) {}

void Knight::Accept(NPCVisitor& visitor) {
    visitor.Visit(*this);
}

void Knight::Print() const {
    std::cout << "Knight: " << name << " at (" << x << ", " << y << ")" << std::endl;
}

void Knight::Save(std::ostream& os) const {
    os << static_cast<int>(NpcType::Knight) << " " << x << " " << y << " " << name << std::endl;
}

} // namespace dungeon