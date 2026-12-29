// Children of the Sun, the Scythe of Elune: numbers, and what the people's own script asks.
#pragma once
#include "cots_act_one.h"
namespace Cots
{
enum QuestsScythe : uint32 { HowlingVale = 121173, BarrensPort = 121174, PassageToBootyBay = 121175, RidersInBlack = 121176, YorgenFarm = 121177, ManInTheBarn = 121178, RolandsDoom = 121179, GatesOfKarazhan = 121180 };
enum PeopleScythe : uint32
{
    OrindalStonard = 9700290, OrindalHaunt = 9700291, OrindalBeside = 9700292, DarkRider = 9700293, RiderSeen = 9700294, RiderSnared = 9700295, FarmersWife = 9700296, FarmersSon = 9700297, FarmersDaughter = 9700298,
    JittersOurs = 9700299, TheLord = 9700300, VelindeOurs = 9700307,
    CreditTracks = 9700301, CreditFarm = 9700302, CreditCaught = 9700303, CreditQuestioned = 9700304, CreditMound = 9700305, CreditAmbush = 9700306
};
enum ObjectsScythe : uint32 { RidersTracks = 9700196, FalseTree = 9700197, FalseBush = 9700198, ScytheInTheRubble = 9700199, RingOfRunes = 9700200, WoundInTheAir = 9700201, DirtMound = 9700202 };
enum SpawnsScythe : uint32 { SpawnOrindalStonard = 9700032, SpawnOrindalHaunt = 9700033 };
bool SeenScythe(Player const* p, uint32 entry);
bool ClickScythe(Player* p, Creature* c);
bool SelectScythe(Player* p, Creature* c, uint32 action);
}
