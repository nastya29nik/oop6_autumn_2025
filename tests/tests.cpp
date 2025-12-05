#include <gtest/gtest.h>
#include <sstream>

#include "dragon.h"
#include "exception.h"
#include "factory.h"
#include "fight.h"
#include "knight.h"
#include "npc.h"
#include "princess.h"

using namespace dungeon;

TEST(FactoryTest, CreateValidNPC) {
    auto p = NPCFactory::CreateNPC(NpcType::Princess, 100, 100, "Peach");
    ASSERT_NE(p, nullptr);
    EXPECT_EQ(p->GetType(), NpcType::Princess);
    EXPECT_EQ(p->GetX(), 100);
}

TEST(FactoryTest, InvalidCoordinates) {
    EXPECT_THROW(NPCFactory::CreateNPC(NpcType::Dragon, -1, 0, "Bad"), exept::DungeonExcept);
    EXPECT_THROW(NPCFactory::CreateNPC(NpcType::Dragon, 0, 501, "Bad"), exept::DungeonExcept);
}

TEST(GameLogic, DragonKillsPrincess) {
    Dragon d(0, 0, "Drogon");
    Princess p(0, 0, "Fiona");
    
    FightVisitor v(d);
    p.Accept(v);
    
    EXPECT_TRUE(v.Victory());
}

TEST(GameLogic, KnightKillsDragon) {
    Knight k(0, 0, "Arthur");
    Dragon d(0, 0, "Smaug");
    
    FightVisitor v(k);
    d.Accept(v);
    
    EXPECT_TRUE(v.Victory());
}

TEST(GameLogic, PrincessKillsNobody) {
    Princess p(0, 0, "Zelda");
    Knight k(0, 0, "Link");
    
    FightVisitor v(p);
    k.Accept(v);
    
    EXPECT_FALSE(v.Victory());
}

TEST(GameLogic, DistanceCheck) {
    Knight k(0, 0, "K1");
    Dragon d_close(10, 0, "D1");
    Dragon d_far(100, 0, "D2");

    EXPECT_TRUE(k.Close(d_close, 15));
    EXPECT_FALSE(k.Close(d_far, 15));
    
    EXPECT_TRUE(k.Close(d_far, 100));
    EXPECT_FALSE(k.Close(d_far, 99));
}

TEST(GameLogic, KnightVsPrincess) {
    Knight k(0, 0, "Lancelot");
    Princess p(0, 0, "Guinevere");

    FightVisitor v(k); 
    p.Accept(v); 
    
    EXPECT_FALSE(v.Victory());
}

TEST(ObserverTest, FileCreation) {
    std::remove("log.txt");

    auto fileObs = std::make_shared<FileObserver>();
    Dragon d(0, 0, "Killer");
    Princess p(0, 0, "Victim");

    fileObs->Kill(d, p);
    fileObs.reset(); 

    std::ifstream f("log.txt");
    EXPECT_TRUE(f.is_open());
    
    std::string line;
    std::getline(f, line);
    EXPECT_TRUE(line.find("Killer") != std::string::npos);
    EXPECT_TRUE(line.find("Victim") != std::string::npos);
    f.close();
}

TEST(FactoryTest, StreamCreation) {
    std::stringstream ss;
    ss << "3 50 60 Galahad";
    auto npc = NPCFactory::CreateFromStream(ss);
    
    ASSERT_NE(npc, nullptr);
    EXPECT_EQ(npc->GetType(), NpcType::Knight);
    EXPECT_EQ(npc->GetX(), 50);
    EXPECT_EQ(npc->GetY(), 60);
    EXPECT_EQ(npc->GetName(), "Galahad");
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}