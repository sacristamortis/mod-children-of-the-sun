// Children of the Sun, Azshara: numbers and places. The places are the author's.
#pragma once
#include "cots_act_one.h"
namespace Cots
{
enum QuestsAzshara : uint32 { HighGround = 121050, FallOfEldarath = 121069, TheCouncil = 121074, SecondCouncil = 121171, OneBladeOfGrass = 121172 };
enum PeopleAzshara : uint32
{
    ValannaValormok = 9700211, MirvedaValormok = 9700212, NemethValormok = 9700213, ValannaRidge = 9700214, MirvedaRidge = 9700215, MirvedaRuins = 9700216, ValannaRuins = 9700217, NemethRuins = 9700218,
    BraelynJaedenar = 9700219, CouncilDawnsinger = 9700220, CouncilPyreanor, CouncilMirveda, CouncilValanna, CouncilNemeth, CouncilSarophas, CouncilCaelynn, CouncilBalandar, CouncilCyssa, CouncilBraelyn, CouncilVaelorin, CouncilVoice,
    ElosaiWretched = 9700233,
    Ilyssa = 9700234, Veredra, EldarathMessenger, MarkrisApprentice, QueensRider = 9700280,
    // the memory
    Ysendra = 9700250, Saelhai, Bethamara, Jinyael, Markri, EldarathSoldier, EldarathArcher, CitizenMale, CitizenFemale,
    DreamFelguard = 9700260, DreamInfernal, DreamDoomguard, DreamReaver, DreamHerald, Stranger, VoiceBethamara, VoiceJinyael, VoiceMarkri, VoiceSaelhai,
    CreditFour = 9700270, CreditStreets, CreditSaved, CreditMessage, CreditRidge, CreditCouncil,
    DrownedSoldier = 9700276, DrownedCitizen, DrownedCaptain, PillarMark,
    CreditSecond = 9700281, MirvedaScar, ValannaScar,
    // Blizzard's
    DawnsingerStock = 17098
};
enum SpawnsAzshara : uint32 { SpawnValannaValormok = 9700021, SpawnMirvedaValormok, SpawnNemethValormok, SpawnBraelynJaedenar, SpawnElosaiWretched };
enum ObjectsAzshara : uint32 { TheDome = 9700156, FallenRocks, SnowPortal, TabletBethamara, TabletJinyael, TabletMarkri, TabletSaelhai, RuneGround, RuneAbove, BladeOfGrass };
enum TextsAzshara : uint32 { TextCouncilReady = 9700002, TextWordsReady = 9700003 };
constexpr uint32 DreamPhase = 32;        // on Kalimdor nobody else uses it. The memory and the council play in it alone
constexpr Place TheRuins{ 1, 3545.4539f, -5177.4175f, 81.0276f, 4.7316346f };
bool SeenAzshara(Player const* p, uint32 entry);
bool ClickAzshara(Player* p, Creature* c);
// the memory (cots_memory.cpp)
bool Dreaming(Player* p);                // he is in it: nothing else of ours happens in Azshara meanwhile
void HideThree(Player* p);               // those who wait in the ruins are not part of it
bool DreamBegins(Player* p);             // the words are spoken
bool ClickDream(Player* p, Creature* c);
void AfterTheDream(Player* p);           // what the three say when he is back (cots_azshara.cpp)
void Black(Player* p, bool on);          // the screen turns black, and clears again
}
