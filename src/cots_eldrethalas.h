// Children of the Sun, three scenes of Dire Maul: the garden gate (94), Kalendris and Caelynn (157), the last evening of Eldre'Thalas (181).
#pragma once
#include "cots_act_one.h"
namespace Cots
{
enum QuestsEvening : uint32 { ScholarAtTheStairs = 121157, EnoughForEveryone = 121181 };
enum PeopleEvening : uint32
{
    // the feast
    PrinceThen = 9700310, KalendrisThen = 9700311, IllyannaThen = 9700312, FerraThen = 9700313, AzjtordinThen = 9700314, TheArcanist = 9700315, HerHusband = 9700316, HerSon = 9700317,
    LordMerithal = 9700318, LadyMerithal = 9700319, MagisterSorendil = 9700320, ElderDaughter = 9700321, YoungerDaughter = 9700322, HighborneGuest = 9700323, CourtMusician = 9700324, OtherGuest = 9700325,
    // the stairs and the gate
    CaelynnStairs = 9700330, GateSatyr = 9700332, GateFelsworn = 9700333, Warleader = 9700334, FreedProtector = 9700335,
    CreditGate = 9700340, CreditCaelynn = 9700341, CreditEvening = 9700342,
    // Blizzard's
    TheAncient = 14358, Kalendris = 11487, Alzzin = 11492
};
enum ObjectsEvening : uint32 { FeastLight = 9700204 };
constexpr Place Courtyard{ 429, 7.6f, 397.0f, 25.14f, 6.05f };      // before the Ancient
bool ClickEvening(Player* p, Creature* c);
bool SelectEvening(Player* p, Creature* c, uint32 action);
}
