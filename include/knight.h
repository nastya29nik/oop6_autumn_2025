#pragma once

#include "npc.h"

namespace dungeon {

class Knight : public NPC {
public:
    Knight(int x, int y, std::string name);

    void Accept(NPCVisitor& visitor) override;

    void Print() const override;

    void Save(std::ostream& os) const override;
};

} // namespace dungeon