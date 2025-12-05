#include <iostream>

#include "npc.h"
#include "observer.h"

namespace dungeon {

void TextObserver::Kill(const NPC& attacker, const NPC& defender) {
    std::cout << "Event: " << attacker.GetName() << " killed " << defender.GetName() << std::endl;
}

FileObserver::FileObserver() {
    file.open("log.txt");
}

FileObserver::~FileObserver() {
    if (file.is_open()) {
        file.close();
    }
}

void FileObserver::Kill(const NPC& attacker, const NPC& defender) {
    if (file.is_open()) {
        file << "Event: " << attacker.GetName() << " killed " << defender.GetName() << std::endl;
    }
}

} // namespace dungeon