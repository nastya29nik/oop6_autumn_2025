#include "dragon.h"
#include "exception.h"
#include "factory.h"
#include "knight.h"
#include "princess.h"

namespace dungeon {

std::shared_ptr<NPC> NPCFactory::CreateNPC(NpcType type, int x, int y, const std::string& name) {
    if (x < 0 || x > 500 || y < 0 || y > 500) {
        throw exept::DungeonExcept("Coordinates must be between 0 and 500");
    }

    switch (type) {
        case NpcType::Princess: return std::make_shared<Princess>(x, y, name);
        case NpcType::Dragon:   return std::make_shared<Dragon>(x, y, name);
        case NpcType::Knight:   return std::make_shared<Knight>(x, y, name);
        default:
            throw exept::DungeonExcept("Unknown NPC type");
    }
}

std::shared_ptr<NPC> NPCFactory::CreateFromStream(std::istream& is) {
    int type_int;
    int x, y;
    std::string name;

    if (is >> type_int >> x >> y >> name) {
        return CreateNPC(static_cast<NpcType>(type_int), x, y, name);
    }
    return nullptr;
}

} // namespace dungeon