// Children of the Sun, Dire Maul: numbers and places. The places are the author's (GPS table, 26 December 2026).
#pragma once
#include "cots_act_one.h"
namespace Cots
{
enum QuestsDireMaul : uint32 { FallenGarden = 121093, TheWildshaper = 121094, KingAmongOgres = 121096, TheLorekeeper = 121102, DragonfireAndSteel = 121103, QuelSerrar = 121104, InBetterHands = 121152 };
enum PeopleDireMaul : uint32
{
    CaelynnHut = 9700201, CyssaHut = 9700202, NemethHut = 9700203, CyssaGate = 9700204, CyssaCourt = 9700205, KneelingOgre = 9700206, CyssaLair = 9700207, CyssaDawn = 9700208, CaelynnDawn = 9700209, NemethDawn = 9700210,
    CreditHeated = 9700240, CreditQuenched = 9700241, CreditDawn = 9700242,
    // Blizzard's; the second Onyxia is the one of level 63 from Individual Progression
    KingGordok = 11501, Lydros = 14368, Onyxia = 10184, OnyxiaOfOld = 301000
};
enum SpawnsDireMaul : uint32 { SpawnCaelynnHut = 9700018, SpawnCyssaHut = 9700019, SpawnNemethHut = 9700020 };
enum ObjectsDireMaul : uint32 { ColdSteel = 9700152, GlowingSteel = 9700153, SteelGlow = 9700154, WhiteLight = 9700155 };
enum ItemsDireMaul : uint32 { FororsCompendium = 2793, UnfiredSteel = 22933 };
bool SeenDireMaul(Player const* p, uint32 entry);
}
