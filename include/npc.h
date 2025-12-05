#pragma once

#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "observer.h"
#include "visitor.h"

namespace dungeon {

enum class NpcType {
    Unknown = 0,
    Princess = 1,
    Dragon = 2,
    Knight = 3
};

class NPC {
public:
    NPC(NpcType t, int x, int y, std::string name);

    virtual ~NPC() = default;

    virtual void Accept(NPCVisitor& visitor) = 0;

    virtual void Print() const = 0;

    virtual void Save(std::ostream& os) const;

    void Attach(std::shared_ptr<FightObserver> observer);

    void Notify(const NPC& defender, bool win);

    bool Close(const NPC& other, size_t distance) const;

    std::string GetName() const;

    NpcType GetType() const;

    int GetX() const;

    int GetY() const;

    bool IsAlive() const;

    void Die();

protected:
    std::string name;
    std::vector<std::shared_ptr<FightObserver>> observers;
    NpcType type;
    int x;
    int y;
    bool alive;
};

} // namespace dungeon