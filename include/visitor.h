#pragma once

namespace dungeon {

class Dragon;
class Knight;
class Princess;

class NPCVisitor {
public:
    virtual ~NPCVisitor() = default;

    virtual void Visit(Dragon& dragon) = 0;

    virtual void Visit(Knight& knight) = 0;

    virtual void Visit(Princess& princess) = 0;
};

} // namespace dungeon