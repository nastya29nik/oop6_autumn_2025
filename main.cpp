#include <algorithm>
#include <fstream>
#include <iostream>
#include <memory>
#include <vector>
#include <limits>

#include "exception.h"
#include "factory.h"
#include "fight.h"
#include "npc.h"
#include "observer.h"

using namespace dungeon;

int main() {
    std::vector<std::shared_ptr<NPC>> npcs;

    auto textObs = std::make_shared<TextObserver>();
    auto fileObs = std::make_shared<FileObserver>();

    int choice;

    while (true) {
        std::cout << "\n1. Add NPC\n2. Save\n3. Load\n4. Print\n5. Battle\n0. Exit\n> ";
        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a number." << std::endl;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        try {
            switch (choice) {
                case 1: {
                    int type, x, y;
                    std::string name;
                    std::cout << "Type (1-Princess, 2-Dragon, 3-Knight): ";
                    std::cin >> type;
                    std::cout << "X Y Name: ";
                    std::cin >> x >> y >> name;
                    bool name_exists = std::any_of(npcs.begin(), npcs.end(),
                        [&name](const std::shared_ptr<NPC>& npc) {
                            return npc->GetName() == name;
                        });

                    if (name_exists) {
                        throw exept::DungeonExcept("NPC with name '" + name + "' already exists.");
                    }
                    auto npc = NPCFactory::CreateNPC(static_cast<NpcType>(type), x, y, name);
                    
                    npc->Attach(textObs);
                    npc->Attach(fileObs);
                    
                    npcs.push_back(npc);
                    break;
                }

                case 2: {
                    std::string filename;
                    std::cout << "Filename: ";
                    std::cin >> filename;

                    std::ofstream fs(filename);
                    if (!fs.is_open()) {
                        throw exept::DungeonExcept("Failed to open file for writing");
                    }

                    fs << npcs.size() << std::endl;
                    for (const auto& npc : npcs) {
                        npc->Save(fs);
                    }
                    std::cout << "Saved " << npcs.size() << " NPCs." << std::endl;
                    break;
                }

                case 3: {
                    std::string filename;
                    std::cout << "Filename: ";
                    std::cin >> filename;

                    std::ifstream fs(filename);
                    if (!fs.is_open()) {
                        throw exept::DungeonExcept("Failed to open file for reading");
                    }
                    
                    auto old_npcs = npcs;
                    npcs.clear();
                    
                    int count;
                    if (!(fs >> count)) {
                        npcs = old_npcs;
                        throw exept::DungeonExcept("Invalid file format: cannot read count");
                    }

                    try {
                        for(int i = 0; i < count; ++i) {
                            auto npc = NPCFactory::CreateFromStream(fs);
                            if (npc) {
                                npc->Attach(textObs);
                                npc->Attach(fileObs);
                                npcs.push_back(npc);
                            }
                        }
                        std::cout << "Loaded " << npcs.size() << " NPCs." << std::endl;
                    } catch (...) {
                        npcs = old_npcs;
                        throw;
                    }
                    break;
                }

                case 4: {
                    std::cout << "--- Dungeon Map ---" << std::endl;
                    if (npcs.empty()) {
                        std::cout << "Dungeon is empty." << std::endl;
                    } else {
                        for (const auto& npc : npcs) {
                            npc->Print();
                        }
                    }
                    break;
                }

                case 5: {
                    int range;
                    std::cout << "Range: ";
                    std::cin >> range;
                    
                    std::cout << "Battle Started" << std::endl;
                    
                    for (const auto& attacker : npcs) {
                        for (const auto& defender : npcs) {
                            if (attacker->IsAlive() && defender->IsAlive() && attacker != defender && attacker->Close(*defender, range)) {
                                FightVisitor visitor(*attacker);
                                defender->Accept(visitor);
                                if (visitor.Victory()) {
                                    attacker->Notify(*defender, true);
                                    defender->Die();
                                }
                            }
                        }
                    }

                    size_t initial_size = npcs.size();
                    npcs.erase(
                        std::remove_if(npcs.begin(), npcs.end(), [](const std::shared_ptr<NPC>& npc) {
                            return !npc->IsAlive();
                        }),
                        npcs.end()
                    );
                    
                    if (initial_size == npcs.size()) {
                        std::cout << "No one died." << std::endl;
                    }

                    std::cout << "Battle Ended" << std::endl;
                    break;
                }

                default:
                    std::cout << "Unknown command" << std::endl;
                    break;
            }
        } catch (const exept::DungeonExcept& e) {
            std::cerr << "Error: " << e.what() << std::endl;
        } catch (const std::exception& e) {
            std::cerr << "A standard error occurred: " << e.what() << std::endl;
        }
    }

    return 0;
}