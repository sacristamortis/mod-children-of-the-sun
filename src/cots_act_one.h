// Children of the Sun, Act One: numbers and places. The places are the author's.
#pragma once
#include "Define.h"
class Creature;
class Player;
namespace Cots
{
enum Quests : uint32
{
    WrongAnswer = 121001, Rootbound = 121002, LeavingTheSanctum = 121003, NamesOfTheDead = 121004, OnMerit = 121005, SoilAndArrows = 121006,
    EdgeOfDeatholme = 121007, TraitorsTower = 121008, HighestEsteem = 121009, WhatDalaranOwesUs = 121010, ServiceRepaid = 121011,
    // Blizzard's
    ReportToHelios = 9146, HeroOfTheSindorei = 9328, FriendOfTheSindorei = 9811, EnvoyElf = 9621, EnvoyOthers = 9812, WarchiefElf = 9626, WarchiefOthers = 9813
};
enum People : uint32
{
    MirvedaRoad = 9700001, MirvedaCamp = 9700002, ValannaCamp = 9700003, MirvedaEscort = 9700004, ValannaBeside = 9700005, DawnsingerOutside = 9700006, MirvedaBeside = 9700007,
    TravelerFirst = 9700011, TravelerSecond = 9700012, TravelerThird = 9700013,
    FallenFirst = 9700021 /* to 9700025: Elithas, Morwenna, Jastor, Belorin, Sariel */,
    // credit only, never placed in the world
    CreditLaidToRest = 9700019, CreditFound = 9700020, CreditTravelers = 9700010,
    // Blizzard's
    MirvedaStock = 15402, ValannaStock = 16219, Lorthemar = 16802, Sylvanas = 10181, Thrall = 4949, DarKhan = 16329, Necromancer = 16317
};
enum Spawns : uint32 { MirvedaSpawn = 55358, ValannaSpawn = 81887 };
struct Place { uint32 map; float x, y, z, o; };
constexpr Place RoadCamp{ 530, 7878.526f, -6809.386f, 59.89f, 4.7124f };
constexpr Place CampValanna{ 530, 7422.468f, -6735.673f, 26.27f, 2.6927f };
constexpr Place CampMirveda{ 530, 7420.448f, -6731.634f, 26.21915f, 4.79378f };
constexpr Place Bridge{ 530, 8013.9014f, -6881.665f, 62.54193f, 6.091259f };
constexpr Place Graves{ 530, 8062.8f, -7583.3f, 148.9f, 0.0f };
constexpr Place Sentries{ 530, 6615.787f, -6438.5366f, 29.266716f, 2.7415378f };
constexpr Place Stairs{ 530, 6445.193f, -6389.255f, 55.17888f, 1.2523632f };
constexpr Place Tower{ 530, 6478.92f, -6373.74f, 27.2f, 2.85f };
bool Click(Player* p, Creature* c);
bool ClickTwo(Player* p, Creature* c);   // the same for the people of Act Two
bool SeenTwo(Player const* p, uint32 entry);      // one of our people has been spoken to; true: nothing else happens
}
