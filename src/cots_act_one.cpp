// Children of the Sun, Act One: who stands where and when, who walks along, and what is said on the way.
// The ways of working (people for one player only, permanent people taken from his sight, objects in a phase) come from
// The Ashes of Lordaeron; nothing here touches its rows, its people or its phase bits.
#include "cots_act_one.h"
#include "cots_act_two.h"
#include "cots_common.h"
#include "DBCStores.h"
#include "DatabaseEnv.h"
#include "Map.h"
#include "GossipDef.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "TemporarySummon.h"
#include "World.h"
#include "cots_act_one_data.h"
#include "GameTime.h"
#include <array>
#include <atomic>
#include <cstdlib>
#include <string>

namespace
{
constexpr uint32 All = 31, Tick = 500;
constexpr float SeeFar = 120.0f, SeeHigh = 45.0f, AwayFrom = 35.0f;

struct State;
// One of our people, for this player alone.
struct Actor { uint32 entry; Place at; uint32 stand; bool (*wanted)(Player*, State&); uint32 beat; };
struct Friend { ObjectGuid guid; bool hold = false; uint32 settling = 0; bool leaving = false; };

struct State : DataMap::Base
{
    uint32 timer = 0, now = 0;
    bool fresh = true;                              // first look after login or a teleport
    std::vector<ObjectGuid> actors;
    std::vector<uint32> beats;
    std::array<Friend, 2> friends;                  // 0 Mirveda, 1 Valanna
    uint32 bits = 0;                                // phase bits this file has given him
    std::set<ObjectGuid> hidden;
    std::array<bool, 12> done{}, took{};            // quests handed in and quests in the log, by number: seen on the last look
    // the scene that is running
    Line const* scene = nullptr; std::size_t lines = 0, next = 0; uint32 wait = 0;
    bool road = false, bridge = false, sentries = false, necromancer = false, stairs = false, body = false, settled = false, after = false;
    uint32 unpacking = 0, bridgeHold = 0, satchel = 0, bury = 0, throneWait = 0;
    ObjectGuid corpse;
    // overheard
    int32 talk = -1; std::size_t talkNext = 0; uint32 talkWait = 0, quiet = 6000, stay = 0; int32 stayFor = -1;
    std::vector<uint32> heard; std::array<uint32, 2> saluted{};
};
State& Of(Player* p) { return *p->CustomData.GetDefault<State>("children_act_one"); }

uint32 Kept_(Player* p, State&, uint32 i) { return Remembered(p, i); }
void Keep_(Player* p, State&, uint32 i, uint32 v) { Remember(p, i, v); }
bool InElvenLands(Player* p) { return p->GetMapId() == 530 && (p->GetZoneId() == 3430 || p->GetZoneId() == 3433); }

// ---- who is wanted
bool CampStands(Player* p) { return Done(p, NamesOfTheDead) && Done(p, ReportToHelios) && !Done(p, TraitorsTower); }
bool BothWalk(Player* p, State& s)      // Valanna and Mirveda are with the player
{
    if (s.after) return true;
    return CampStands(p) && (Taken(p, TraitorsTower) || (Taken(p, EdgeOfDeatholme) && !s.settled));
}
bool OnTheRoad_(Player* p, State&) { return Ready(p, LeavingTheSanctum) || (Done(p, LeavingTheSanctum) && !Done(p, OnMerit)); }
bool MirvedaCamps(Player* p, State& s) { return CampStands(p) && Done(p, LeavingTheSanctum) && Done(p, OnMerit) && !BothWalk(p, s); }
bool ValannaCamps(Player* p, State& s) { return CampStands(p) && !BothWalk(p, s); }
template <uint32 N> bool Lies(Player* p, State& s) { return Open(p, NamesOfTheDead) && !(Kept_(p, s, KeptFound) & (1u << N)); }
template <uint32 N> bool Drinks(Player* p, State& s) { return Open(p, HighestEsteem) && !(Kept_(p, s, KeptTravelers) & (1u << N)); }
template <uint32 N> bool Waits(Player* p, State& s) { return Taken(p, HighestEsteem) && (Kept_(p, s, KeptTravelers) & (1u << N)); }
bool AmbassadorOutside(Player* p, State&) { return Taken(p, HighestEsteem); }
struct Throne { uint32 elf, others, host; Line const* lines; std::size_t count; Place middle; };
constexpr Throne Thrones[] = {
    { HeroOfTheSindorei, FriendOfTheSindorei, Lorthemar, BeforeLorthemar, std::size(BeforeLorthemar), { 530, 9990.5f, -7052.52f, 45.45f, 0.0f } },
    { EnvoyElf, EnvoyOthers, Sylvanas, BeforeSylvanas, std::size(BeforeSylvanas), { 0, 1290.41f, 316.25f, -57.24f, 0.0f } },
    { WarchiefElf, WarchiefOthers, Thrall, BeforeThrall, std::size(BeforeThrall), { 1, 1919.9f, -4123.8f, 44.37f, 0.0f } } };
template <uint32 N> bool Stands(Player* p, State& s)
{
    return Done(p, TraitorsTower) && !(Kept_(p, s, KeptScenes) & (1u << N)) && (Begun(p, Thrones[N].elf) || Begun(p, Thrones[N].others));
}

constexpr uint32 Sits = UNIT_STAND_STATE_SIT, Fell = UNIT_STAND_STATE_DEAD;
enum Slots : uint32 { SlotRoad, SlotMirveda, SlotValanna, SlotFallen, SlotDrag = SlotFallen + 5, SlotOutside = SlotDrag + 3, SlotDawnsinger = SlotOutside + 3, SlotThrone };
// Three in front of the ambassador, a step and a half apart, facing her.
Actor const Actors[] = {
    { MirvedaRoad, RoadCamp, Sits, OnTheRoad_, 0 },
    { MirvedaCamp, CampMirveda, Sits, MirvedaCamps, 0 },
    { ValannaCamp, CampValanna, 0, ValannaCamps, 0 },
    { FallenFirst, { 530, 7931.392f, -7730.9688f, 147.83936f, 5.828935f }, Fell, Lies<0>, 0 },
    { FallenFirst + 1, { 530, 7986.0576f, -7703.8193f, 144.62244f, 0.68457484f }, Fell, Lies<1>, 0 },
    { FallenFirst + 2, { 530, 8022.014f, -7733.8677f, 152.08487f, 4.5801573f }, Fell, Lies<2>, 0 },
    { FallenFirst + 3, { 530, 8015.4443f, -7790.92f, 167.32172f, 1.4896097f }, Fell, Lies<3>, 0 },
    { FallenFirst + 4, { 530, 7961.188f, -7811.942f, 169.32077f, 2.8876183f }, Fell, Lies<4>, 0 },
    { TravelerFirst, { 1, 1778.2202f, -4481.625f, 45.647415f, 2.6438713f }, 0, Drinks<0>, EMOTE_ONESHOT_TALK },
    { TravelerSecond, { 1, 1929.7278f, -4512.0703f, 29.286678f, 4.8076477f }, 0, Drinks<1>, EMOTE_ONESHOT_TALK },
    { TravelerThird, { 1, 1908.1578f, -4454.8096f, 53.4216f, 1.9920189f }, 0, Drinks<2>, EMOTE_ONESHOT_EAT },
    { TravelerFirst, { 1, 1993.45f, -4251.79f, 31.67f, 0.693f }, 0, Waits<0>, 0 },
    { TravelerSecond, { 1, 1992.50f, -4250.64f, 31.67f, 0.693f }, 0, Waits<1>, 0 },
    { TravelerThird, { 1, 1991.55f, -4249.49f, 31.67f, 0.693f }, 0, Waits<2>, 0 },
    { DawnsingerOutside, { 1, 1995.1893f, -4248.405f, 31.670027f, 3.8346572f }, 0, AmbassadorOutside, 0 },
    { ValannaBeside, { 530, 9982.952f, -7057.4634f, 45.36327f, 0.6869376f }, 0, Stands<0>, 0 },
    { MirvedaBeside, { 530, 9986.478f, -7060.6445f, 45.36327f, 1.1503227f }, 0, Stands<0>, 0 },
    { ValannaBeside, { 0, 1294.7659f, 321.37378f, -57.90192f, 4.0286474f }, 0, Stands<1>, 0 },
    { MirvedaBeside, { 0, 1296.05f, 319.75f, -57.89f, 3.6555839f }, 0, Stands<1>, 0 },      // half a step away from Ambassador Sunsorrow
    { ValannaBeside, { 1, 1918.1622f, -4129.6636f, 43.16888f, 1.3126587f }, 0, Stands<2>, 0 },
    { MirvedaBeside, { 1, 1922.755f, -4129.856f, 43.173496f, 1.8545836f }, 0, Stands<2>, 0 } };
constexpr std::size_t Crowd = std::size(Actors);

// ---- lines
Creature* Speaker(Player* p, State& s, Who who)
{
    if (who == Lor) return p->FindNearestCreature(Lorthemar, 60.0f, true);
    if (who == Syl) return p->FindNearestCreature(Sylvanas, 60.0f, true);
    if (who == Thr) return p->FindNearestCreature(Thrall, 60.0f, true);
    if (Creature* c = Find(p, s.friends[who == Mir ? 0 : 1].guid)) return c;
    for (std::size_t i = 0; i < Crowd; ++i)
    {
        uint32 const e = Actors[i].entry;
        if (who == Mir ? e == MirvedaRoad || e == MirvedaCamp || e == MirvedaBeside : e == ValannaCamp || e == ValannaBeside)
            if (Creature* c = Find(p, s.actors[i])) return c;
    }
    return nullptr;
}
void Utter(Creature* c, uint32 emote, bool action, std::string const& text)
{
    if (action) c->TextEmote(text); else c->Say(text, LANG_UNIVERSAL);
    emote = Gesture(emote, action, text);
    if (emote && c->getStandState() == UNIT_STAND_STATE_STAND) c->HandleEmoteCommand(emote);
}
template <std::size_t N> bool Begin(State& s, Line const (&l)[N]) { if (s.scene) return false; s.scene = l; s.lines = N; s.next = 0; s.wait = l[0].wait; return true; }
void RunScene(Player* p, State& s)
{
    if (!s.scene) return;
    if (s.wait > Tick) { s.wait -= Tick; return; }
    Line const& l = s.scene[s.next];
    if (Creature* c = Speaker(p, s, l.who); c && p->GetDistance(c) < 60.0f)
    {
        if (!l.action)      // the two of them face each other; whoever has nobody to talk to speaks to the player
        {
            int const k = Partner(s.scene, s.lines, s.next, [](Line const& x) { return uint32(x.who); });
            Creature* he = k >= 0 ? Speaker(p, s, s.scene[k].who) : nullptr;
            TurnTo(c, he ? static_cast<WorldObject*>(he) : p); if (he) TurnTo(he, c);
        }
        Utter(c, l.emote, l.action, l.text);
    }
    if (++s.next >= s.lines) { s.scene = nullptr; return; }
    s.wait = s.scene[s.next].wait;
}

// ---- those who stand and wait
void UpdateActors(Player* p, State& s)
{
    if (s.actors.size() != Crowd) { s.actors.resize(Crowd); s.beats.resize(Crowd); }
    for (std::size_t i = 0; i < Crowd; ++i)
    {
        Actor const& a = Actors[i];
        Creature* have = Find(p, s.actors[i]);
        if (!have) s.actors[i].Clear();
        bool const near = Near(p, a.at, SeeFar, SeeHigh);
        bool const want = near && a.wanted(p, s);
        if (want && have)
        {
            if (a.beat && !have->isMoving() && ++s.beats[i] >= 14 + i % 5) { s.beats[i] = 0; have->HandleEmoteCommand(a.beat); }
            continue;
        }
        if (!want)
        {
            if (!have || Cots::Route::Busy(have)) continue;                   // he is on his way out
            float const far = p->GetDistance2d(have);
            bool const stays = near && (i == SlotDawnsinger || i >= SlotThrone || (i == SlotRoad && far < AwayFrom));      // not before the player's eyes
            if (stays && far < AwayFrom + 10.0f) continue;
            Remove(p, s.actors[i]);
            continue;
        }
        // Whoever walked with the player goes to his place himself.
        Friend* f = i == SlotRoad || i == SlotMirveda ? &s.friends[0] : i == SlotValanna ? &s.friends[1] : nullptr;
        bool walked = false;
        if (f)
            if (Creature* c = Find(p, f->guid))
            {
                float const far = c->GetDistance2d(a.at.x, a.at.y);
                if (far > 1.0f && far < 60.0f && f->settling < 30)
                {
                    if (!f->settling) Walk(c, a.at.x, a.at.y, Floor(p, a.at.x, a.at.y, a.at.z), a.at.o);
                    ++f->settling;
                    continue;
                }
                Remove(p, f->guid); *f = Friend(); walked = true;
            }
        bool const comes = i == SlotMirveda && !s.fresh && !s.settled && Near(p, a.at, 60.0f, 30.0f);      // up the road, with her satchel
        Place const& from = comes ? RoadIntoCamp : a.at;
        Creature* c = Call(p, a.entry, from.x, from.y, from.z, from.o);
        if (!c) continue;
        s.actors[i] = c->GetGUID(); s.beats[i] = 0;
        bool const unpacks = i == SlotRoad && f && walked;
        if (i >= SlotThrone) c->RemoveNpcFlag(UNIT_NPC_FLAG_QUESTGIVER);
        if (comes) Cots::Route::Go(c, ToTheCamp, false, [](Creature* m) { m->SetStandState(UNIT_STAND_STATE_SIT); });
        else if (unpacks)
        {
            s.unpacking = 4000;
            c->m_Events.AddEventAtOffset([c] { c->HandleEmoteCommand(EMOTE_ONESHOT_SPELL_CAST); }, 700ms);
            c->m_Events.AddEventAtOffset([c] { c->SetStandState(UNIT_STAND_STATE_SIT); }, 5s);
        }
        else if (a.stand) c->SetStandState(a.stand);
        if (i == SlotRoad || i == SlotMirveda) c->SetSheath(SHEATH_STATE_UNARMED);
        if (a.stand == Fell) c->SetSheath(SHEATH_STATE_RANGED);
    }
}

// ---- Blizzard's two, who are no longer there for a player whom the story has taken further
void UpdateHides(Player* p, State& s)
{
    std::set<ObjectGuid> seen;
    auto hide = [&](uint32 spawn, bool gone, bool away)
    {
        Creature* c = p->GetMapId() == 530 ? Spawned(p, spawn) : nullptr;
        if (!c || !p->HaveAtClient(c)) return;
        ObjectGuid const g = c->GetGUID();
        if (gone && away && !s.fresh && !s.hidden.count(g) && p->GetDistance2d(c) < AwayFrom) return;
        if (gone) { seen.insert(g); s.hidden.insert(g); c->DestroyForPlayer(p); }
        else if (s.hidden.erase(g)) { p->GetObjectVisibilityContainer().UnlinkWorldObjectVisibility(c); p->UpdateVisibilityOf(c); }
    };
    hide(MirvedaSpawn, Begun(p, LeavingTheSanctum) || Taken(p, 121172) || (Done(p, 121172) && p->FindNearestCreature(9700282, 90.0f, true)), false);      // at the very end she kneels beside the Scar
    hide(ValannaSpawn, Done(p, NamesOfTheDead) && Done(p, ReportToHelios), true);
    for (auto i = s.hidden.begin(); i != s.hidden.end();) if (!seen.count(*i)) i = s.hidden.erase(i); else ++i;
}

// ---- objects of the camps and the graves
// Bits 2 to 6. No spawn of these two zones lies in them alone, and The Ashes of Lordaeron never touches them. Each group belongs
// to its own part of the map, out of sight of the others.
uint32 Bits(Player* p, State& s)
{
    if (p->GetMapId() != 530) return 0;
    float const x = p->GetPositionX(), y = p->GetPositionY();
    auto in = [x, y](float x1, float x2, float y1, float y2) { return x > x1 && x < x2 && y > y1 && y < y2; };
    if (in(8450.0f, 8950.0f, -7400.0f, -6950.0f)) return Begun(p, LeavingTheSanctum) ? 0 : 4;                     // her workplace
    if (in(7750.0f, 8350.0f, -7950.0f, -7350.0f)) return Begun(p, NamesOfTheDead) ? Kept_(p, s, KeptBuried) << 2 : 0;                            // five crosses
    if (in(7100.0f, 8150.0f, -7100.0f, -6450.0f))
    {
        uint32 b = 0;
        // not while she is still on her way to the place, and not before she has cast her spell
        if (OnTheRoad_(p, s) && (Done(p, LeavingTheSanctum) || (s.friends[0].guid.IsEmpty() && s.unpacking <= 2000))) b |= 4;                                                                             // Mirveda's fire by the road
        if (CampStands(p)) { b |= 8; if (Done(p, OnMerit) && Done(p, LeavingTheSanctum)) b |= 16; }               // Valanna's camp, Mirveda's things
        if (Done(p, EdgeOfDeatholme)) b |= 32;                                                                    // a pumpkin
        return b;
    }
    return 0;
}
void UpdatePhase(Player* p, State& s)
{
    if (p->IsGameMaster()) { s.bits = 0; return; }      // sees every phase; the core sets that itself
    uint32 const want = Bits(p, s), have = p->GetPhaseMask(), next = (have & ~s.bits) | want;
    if (next != have) p->SetPhaseMask(next, true);
    s.bits = want & ~(have & ~s.bits);
}

// ---- those who walk along
void Follow(Player* p, Creature* c, uint32 side)
{
    if (c->GetMotionMaster()->GetCurrentMovementGeneratorType() != FOLLOW_MOTION_TYPE)
        c->GetMotionMaster()->MoveFollow(p, 2.5f, float(M_PI) * (side ? 0.72f : 1.28f));
}
// They wear Silvermoon's colours. Two creatures may only fight each other if at least one of them counts the other among his
// enemies; should Silvermoon's not be enough against the dead (21) and Dar'Khan (16), they wear those of the Undercity's guards.
void Colours(Creature* c)
{
    static bool const enough = []
    {
        FactionTemplateEntry const* own = sFactionTemplateStore.LookupEntry(1604);
        for (uint32 f : { 21u, 16u }) { FactionTemplateEntry const* foe = sFactionTemplateStore.LookupEntry(f); if (!own || !foe || !(own->IsHostileTo(*foe) || foe->IsHostileTo(*own))) return false; }
        return true;
    }();
    if (!enough) c->SetFaction(71);
}
bool Escorted(Player* p) { return Open(p, LeavingTheSanctum); }
void UpdateFriends(Player* p, State& s)
{
    bool const possible = p->IsAlive() && InElvenLands(p) && !p->IsInFlight() && !p->IsFlying();
    if (s.after && !Near(p, Tower, 260.0f, 150.0f)) for (Friend& f : s.friends) f.leaving = true;
    for (uint32 side = 0; side < 2; ++side)
    {
        Friend& f = s.friends[side];
        Creature* c = Find(p, f.guid);
        if (!c) { f.guid.Clear(); f.hold = false; f.settling = 0; }
        bool const want = possible && !f.leaving && ((side == 0 && Escorted(p)) || BothWalk(p, s));
        if (f.leaving)
        {
            if (c && c->IsAlive() && p->GetDistance2d(c) < AwayFrom && p->IsInMap(c)) { if (!f.hold) { f.hold = true; c->GetMotionMaster()->Clear(); c->GetMotionMaster()->MoveIdle(); } continue; }
            Remove(p, f.guid); f = Friend(); f.leaving = s.after;
            if (s.friends[0].guid.IsEmpty() && s.friends[1].guid.IsEmpty()) { s.after = false; s.friends[0] = s.friends[1] = Friend(); }
            continue;
        }
        if (!want)
        {
            if (!c) continue;
            // his place is waiting for him: UpdateActors sends him there
            bool const home = side ? ValannaCamps(p, s) && Near(p, CampValanna, SeeFar, SeeHigh) : (OnTheRoad_(p, s) && Near(p, RoadCamp, SeeFar, SeeHigh)) || (MirvedaCamps(p, s) && Near(p, CampMirveda, SeeFar, SeeHigh));
            if (home && possible) continue;
            Remove(p, f.guid); f = Friend();
            continue;
        }
        if (!c)
        {
            // He starts from where he was standing, or he catches up from behind.
            Creature* was = nullptr;
            if (side == 0 && Escorted(p)) was = Spawned(p, MirvedaSpawn);
            else if (s.actors.size() == Crowd) was = Find(p, s.actors[side ? SlotValanna : SlotMirveda]);
            float x, y, z, o = p->GetOrientation();
            if (was && was->IsAlive() && p->IsInMap(was) && p->GetDistance(was) < 50.0f) { was->GetPosition(x, y, z, o); }
            else p->GetClosePoint(x, y, z, p->GetObjectSize(), 4.0f, float(M_PI) * (side ? 0.8f : 1.2f));
            c = Call(p, side ? ValannaBeside : Escorted(p) ? MirvedaEscort : MirvedaBeside, x, y, z, o);
            if (!c) continue;
            f = Friend(); f.guid = c->GetGUID();
            if (side && !Ready(p, TraitorsTower)) c->RemoveNpcFlag(UNIT_NPC_FLAG_QUESTGIVER);      // she takes a quest in only beside the body
            if (c->GetEntry() == MirvedaEscort) c->SetReactState(REACT_PASSIVE);
            else { c->SetImmuneToNPC(false); Colours(c); }
        }
        f.settling = 0;
        if (side == 1 && Ready(p, TraitorsTower) && !c->HasNpcFlag(UNIT_NPC_FLAG_QUESTGIVER)) { c->SetNpcFlag(UNIT_NPC_FLAG_QUESTGIVER); p->PlayerTalkClass->SendQuestGiverStatus(uint8(p->GetQuestDialogStatus(c)), c->GetGUID()); }
        if (f.hold && p->GetDistance(c) > 45.0f) f.hold = false;
        if (c->GetVictim() && p->GetDistance(c) < 50.0f) continue;
        if (p->GetDistance(c) > 50.0f)
        {
            c->CombatStop(true); c->GetThreatMgr().ClearAllThreat(); c->SetStandState(UNIT_STAND_STATE_STAND);
            float x, y, z; p->GetClosePoint(x, y, z, p->GetObjectSize(), 4.0f, float(M_PI) * (side ? 0.8f : 1.2f));
            c->NearTeleportTo(x, y, z, p->GetOrientation()); c->GetMotionMaster()->Clear(); f.hold = false;
        }
        if (f.hold) continue;
        if (c->getStandState() != UNIT_STAND_STATE_STAND) c->SetStandState(UNIT_STAND_STATE_STAND);
        Follow(p, c, side);
    }
}
void Hold(Creature* c, Friend& f, float x, float y, float z, float o) { f.hold = true; Walk(c, x, y, z, o); }

// ---- the road, quest by quest
void UpdateEscort(Player* p, State& s)
{
    Creature* m = Find(p, s.friends[0].guid);
    if (!Escorted(p) || !m) { if (!Escorted(p)) s.road = s.bridge = false; return; }
    s.satchel = s.satchel > Tick ? s.satchel - Tick : 0;
    if (p->IsInCombat() && !s.satchel && !p->getAttackers().empty() && p->GetDistance(m) < 25.0f && Begin(s, InAFight)) s.satchel = 90000;
    // west of the Dead Scar, on the way to the river
    if (!s.road && m->GetPositionY() > -7030.0f && m->GetPositionX() > 8100.0f && !p->IsInCombat()) s.road = Begin(s, OnTheRoad);
    if (!s.bridge && !p->IsInCombat() && m->GetDistance2d(Bridge.x, Bridge.y) < 11.0f && std::abs(m->GetPositionZ() - Bridge.z) < 6.0f && Begin(s, OnTheBridge))
    {
        s.bridge = true; s.bridgeHold = 6500;
        Hold(m, s.friends[0], Bridge.x, Bridge.y, Bridge.z, Bridge.o);
    }
    if (s.bridgeHold) { s.bridgeHold = s.bridgeHold > Tick ? s.bridgeHold - Tick : 0; if (!s.bridgeHold) s.friends[0].hold = false; }
    if (Near(p, RoadCamp, 18.0f) && p->GetDistance(m) < 25.0f && !p->IsInCombat()) p->KilledMonsterCredit(MirvedaEscort);
}
void UpdateGraves(Player* p, State& s)
{
    if (!Begun(p, NamesOfTheDead)) return;
    uint32 const found = Kept_(p, s, KeptFound), buried = Kept_(p, s, KeptBuried);
    if (Done(p, NamesOfTheDead) || Ready(p, NamesOfTheDead)) { Keep_(p, s, KeptFound, All); Keep_(p, s, KeptBuried, All); return; }
    if (s.bury > Tick) { s.bury -= Tick; return; }
    uint32 const waiting = found & ~buried;
    if (!waiting || p->IsInCombat() || p->IsMounted() || !p->IsAlive() || !Near(p, Graves, 11.0f, 5.0f)) return;
    uint32 n = 0; while (!(waiting & (1u << n))) ++n;
    Keep_(p, s, KeptBuried, buried | (1u << n));
    p->HandleEmoteCommand(EMOTE_ONESHOT_KNEEL);
    p->Say(Names[n], LANG_UNIVERSAL);
    p->KilledMonsterCredit(CreditLaidToRest);
    s.bury = 4000;
}
void UpdateDeatholme(Player* p, State& s)
{
    if (!Taken(p, EdgeOfDeatholme)) { s.settled = s.sentries = false; s.necromancer = false; }
    else if (Ready(p, EdgeOfDeatholme)) { if (!s.settled && Near(p, CampValanna, 26.0f)) s.settled = true; }
    else
    {
        s.settled = false;
        bool const some = p->GetReqKillOrCastCurrentCount(EdgeOfDeatholme, Necromancer) > 0;
        if (s.fresh && some) s.necromancer = true;
        if (!s.sentries && !p->IsInCombat() && Near(p, Sentries, 14.0f, 8.0f)) s.sentries = Begin(s, CountingSentries);
        if (!s.necromancer && some && !p->IsInCombat()) s.necromancer = Begin(s, FirstNecromancer);
    }
    if (!Taken(p, TraitorsTower)) { s.stairs = s.body = false; return; }
    if (Open(p, TraitorsTower) && !s.stairs && !p->IsInCombat() && Near(p, Stairs, 9.0f, 5.0f)) s.stairs = Begin(s, OnTheStairs);
    if (Ready(p, TraitorsTower) && !s.body && !p->IsInCombat())
    {
        Creature* v = Find(p, s.friends[1].guid); Creature* m = Find(p, s.friends[0].guid);
        Creature* dead = p->FindNearestCreature(DarKhan, 70.0f, false);
        if (!v || !dead || v->GetVictim()) return;
        s.body = true;
        // Valanna on the player's side of the body, Mirveda across from her
        float const o = dead->GetAngle(v);
        auto go = [&](Creature* c, Friend& f, float a, float far)
        {
            float const x = dead->GetPositionX() + far * std::cos(a), y = dead->GetPositionY() + far * std::sin(a);
            Hold(c, f, x, y, Floor(p, x, y, dead->GetPositionZ()), Position::NormalizeOrientation(a + float(M_PI)));
        };
        go(v, s.friends[1], o, 2.4f);
        if (m)
        {
            go(m, s.friends[0], o + 2.4f, 1.8f);
            ObjectGuid const who = m->GetGUID();
            p->m_Events.AddEventAtOffset([p, who] { if (Creature* c = Find(p, who)) if (!c->isMoving() && !c->GetVictim() && Ready(p, TraitorsTower)) c->SetStandState(UNIT_STAND_STATE_KNEEL); }, 7s);
        }
    }
}
void UpdateThrones(Player* p, State& s)
{
    if (!Done(p, TraitorsTower) || s.scene || p->IsInCombat()) return;
    for (uint32 n = 0; n < std::size(Thrones); ++n)
    {
        Throne const& t = Thrones[n];
        if ((Kept_(p, s, KeptScenes) & (1u << n)) || !(Begun(p, t.elf) || Begun(p, t.others)) || !Near(p, t.middle, 13.0f, 6.0f)) continue;
        if (!Speaker(p, s, Val) || !Speaker(p, s, Mir) || !p->FindNearestCreature(t.host, 30.0f, true)) return;
        if ((s.throneWait += Tick) < 1500) return;
        s.throneWait = 0;
        s.scene = t.lines; s.lines = t.count; s.next = 0; s.wait = t.lines[0].wait;
        Keep_(p, s, KeptScenes, Kept_(p, s, KeptScenes) | (1u << n));
        return;
    }
    s.throneWait = 0;
}
// Mirveda goes down to the Scar with a root, and comes back.
void ToTheScar_(Player* p)
{
    Creature* m = p->GetMapId() == 530 ? Spawned(p, MirvedaSpawn) : nullptr;
    if (!m || m->IsInCombat() || m->IsImmuneToPC() || !m->IsImmuneToNPC() || Cots::Route::Busy(m) || p->GetDistance(m) > 40.0f) return;      // not immune: she is under attack in Blizzard's own quest
    Cots::Route::Go(m, ToTheScar, false, [](Creature* c)
    {
        Cots::Route::Hold(c); c->SetStandState(UNIT_STAND_STATE_KNEEL);
        c->m_Events.AddEventAtOffset([c]
        {
            c->SetStandState(UNIT_STAND_STATE_STAND);
            Cots::Route::Go(c, BackFromTheScar, false);
        }, 9s);
    });
}
void HandedIn(Player* p, State& s, uint32 n)
{
    switch (n)
    {
        case Rootbound - 121000: ToTheScar_(p); break;
        case SoilAndArrows - 121000: Begin(s, AfterSoil); break;
        case TraitorsTower - 121000: if (s.friends[1].guid) { s.after = true; for (Friend& f : s.friends) f.hold = false; if (Creature* v = Find(p, s.friends[1].guid)) v->RemoveNpcFlag(UNIT_NPC_FLAG_QUESTGIVER); } break;
        case HighestEsteem - 121000:
            for (uint32 i = 0; i < 3 && s.actors.size() == Crowd; ++i)
                if (Creature* c = Find(p, s.actors[SlotOutside + i]))
                {
                    std::vector<Position> way = FilingPast; float const off = 1.3f * (float(i) - 1.0f);
                    for (Position& w : way) w.Relocate(w.GetPositionX() - off * std::sin(w.GetOrientation()), w.GetPositionY() + off * std::cos(w.GetOrientation()), w.GetPositionZ(), w.GetOrientation());
                    Cots::Route::Go(c, way, false, [](Creature* x) { x->DespawnOrUnsummon(); });
                }
            break;
        default: break;
    }
}
void UpdateQuests(Player* p, State& s)
{
    for (uint32 n = 1; n < s.done.size(); ++n)
    {
        bool const now = Done(p, 121000 + n);
        if (now && !s.done[n] && !s.fresh) HandedIn(p, s, n);
        s.done[n] = now;
        bool const taken = Taken(p, 121000 + n);
        if (taken && !s.took[n] && !s.fresh)      // taken this moment, perhaps for the second time: from the beginning
        {
            if (121000 + n == NamesOfTheDead) { Keep_(p, s, KeptFound, 0); Keep_(p, s, KeptBuried, 0); }
            if (121000 + n == HighestEsteem) Keep_(p, s, KeptTravelers, 0);
        }
        s.took[n] = taken;
    }
}

// ---- overheard
std::array<std::atomic<uint32>, 64> spoken;      // when it was last heard by anybody, so that two players don't start it twice
void UpdateTalk(Player* p, State& s)
{
    if (s.heard.size() != Talks.size()) s.heard.assign(Talks.size(), 0);
    auto who = [p](Heard const& h) -> Creature* { Creature* c = Spawned(p, h.spawn); return c && !c->IsInCombat() && c->IsVisible() && p->HaveAtClient(c) && p->InSamePhase(c) && !Cots::Route::Busy(c) ? c : nullptr; };
    if (s.talk >= 0)
    {
        Talk const& t = Talks[s.talk];
        if (s.talkWait > Tick) { s.talkWait -= Tick; return; }
        Creature* c = p->GetMapId() == t.map ? who(t.lines[s.talkNext]) : nullptr;
        if (!c || p->GetDistance(c) > std::max(35.0f, t.range + 20.0f)) { s.talk = -1; s.quiet = 30000; return; }
        if (!t.lines[s.talkNext].action)
            if (int const k = Partner(t.lines, t.lines.size(), s.talkNext, [](Heard const& x) { return x.spawn; }); k >= 0) if (Creature* he = who(t.lines[k])) { TurnTo(c, he); TurnTo(he, c); }
        Utter(c, t.lines[s.talkNext].emote, t.lines[s.talkNext].action, t.lines[s.talkNext].text);
        if (++s.talkNext >= t.lines.size()) { s.talk = -1; s.quiet = 40000; return; }
        s.talkWait = t.lines[s.talkNext].wait;
        return;
    }
    if (s.quiet > Tick) { s.quiet -= Tick; return; }
    if (Creature* m = p->GetMapId() == 0 ? Spawned(p, 4597) : nullptr; m && Engaged(m) && p->GetDistance(m) < 60.0f) return;      // not while Mathredis has the libram open
    if (s.scene || p->IsInCombat() || p->IsInFlight()) return;
    // the one he has not heard for the longest time, of those within earshot
    int32 best = -1;
    for (std::size_t i = 0; i < Talks.size(); ++i)
    {
        Talk const& t = Talks[i];
        if (t.map != p->GetMapId() || (t.need && !Done(p, t.need)) || (t.need == TestingTheTonic && (Taken(p, Enough) || Taken(p, WhatGathersBelow))) || (t.until && Begun(p, t.until)) || (s.heard[i] && s.now - s.heard[i] < 600000)) continue;
        Creature* first = who(t.lines[0]);
        if (!first || p->GetDistance(first) > t.range || s.hidden.count(first->GetGUID())) continue;
        bool all = true; for (Heard const& h : t.lines) if (!who(h)) { all = false; break; }
        if (!all || (spoken[i] && uint32(GameTime::GetGameTime().count()) - spoken[i] < 60)) continue;
        if (best < 0 || s.heard[i] < s.heard[best] || (s.heard[i] == s.heard[best] && t.need > Talks[best].need)) best = int32(i);
    }
    if (best < 0) { s.stayFor = -1; s.stay = 0; return; }
    if (s.stayFor != best) { s.stayFor = best; s.stay = 0; }
    if ((s.stay += Tick) < 2500) return;      // he has to be passing slowly, not riding through
    s.talk = best; s.talkNext = 0; s.talkWait = 0; s.stay = 0; s.stayFor = -1; s.heard[best] = std::max<uint32>(1, s.now); spoken[best] = uint32(GameTime::GetGameTime().count());
}
void UpdateSalute(Player* p, State& s)
{
    if (p->GetMapId() != 0 || p->GetZoneId() != 130 || !Done(p, ServiceRepaid)) return;
    for (std::size_t i = 0; i < std::size(Deathguards); ++i)
    {
        if (s.saluted[i] && s.now - s.saluted[i] < 120000) continue;
        Creature* c = Spawned(p, Deathguards[i]);
        if (!c || c->IsInCombat() || p->GetDistance(c) > 9.0f || !c->IsWithinLOSInMap(p)) continue;
        s.saluted[i] = std::max<uint32>(1, s.now); c->HandleEmoteCommand(EMOTE_ONESHOT_SALUTE);
    }
}

void Clear(Player* p, State& s)
{
    for (ObjectGuid& g : s.actors) Remove(p, g);
    for (Friend& f : s.friends) { Remove(p, f.guid); f = Friend(); }
    s.scene = nullptr; s.talk = -1; s.quiet = 6000; s.after = false; s.settled = false; s.body = false; s.bridgeHold = 0; s.unpacking = 0; s.hidden.clear(); s.fresh = true;
}
class cots_act_one_player : public PlayerScript
{
public:
    cots_act_one_player() : PlayerScript("cots_act_one_player", { PLAYERHOOK_ON_SEND_INITIAL_PACKETS_BEFORE_ADD_TO_MAP, PLAYERHOOK_ON_UPDATE, PLAYERHOOK_ON_BEFORE_LOGOUT, PLAYERHOOK_ON_BEFORE_TELEPORT }) { }
    // the right phase before the world is shown
    void OnPlayerSendInitialPacketsBeforeAddToMap(Player* p, WorldPacket&) override { State& s = Of(p); if (p->GetTeamId(true) == TEAM_HORDE) UpdatePhase(p, s); }
    void OnPlayerUpdate(Player* p, uint32 diff) override
    {
        if (!p->IsInWorld() || p->GetTeamId(true) != TEAM_HORDE || p->IsBeingTeleported()) return;
        State& s = Of(p);
        s.now += diff; s.timer += diff;
        if (s.timer < Tick) return;
        s.timer = std::min<uint32>(s.timer - Tick, Tick);
        UpdateQuests(p, s);
        UpdateGraves(p, s);
        s.unpacking = s.unpacking > Tick ? s.unpacking - Tick : 0;
        UpdatePhase(p, s);
        UpdateDeatholme(p, s);
        UpdateFriends(p, s);
        UpdateActors(p, s);
        UpdateHides(p, s);
        UpdateEscort(p, s);
        UpdateThrones(p, s);
        RunScene(p, s);
        UpdateTalk(p, s);
        UpdateSalute(p, s);
        s.fresh = false;
    }
    void OnPlayerBeforeLogout(Player* p) override { Clear(p, Of(p)); }
    bool OnPlayerBeforeTeleport(Player* p, uint32, float, float, float, float, uint32, Unit*) override { Clear(p, Of(p)); return true; }
};
}

bool Cots::Click(Player* p, Creature* c)
{
    State& s = Of(p); uint32 const e = c->GetEntry();
    if (e >= FallenFirst && e < FallenFirst + 5)
    {
        uint32 const n = e - FallenFirst;
        if (!Open(p, NamesOfTheDead) || (Kept_(p, s, KeptFound) & (1u << n))) return true;
        Keep_(p, s, KeptFound, Kept_(p, s, KeptFound) | (1u << n));
        p->HandleEmoteCommand(EMOTE_ONESHOT_KNEEL);
        c->DespawnOrUnsummon(1500ms);
        Cots::Route::Hold(c); ObjectGuid const g = c->GetGUID();
        p->m_Events.AddEventAtOffset([g] { Cots::Route::Free(g); }, 2s);
        p->KilledMonsterCredit(CreditFound);
        return true;
    }
    if (e >= TravelerFirst && e <= TravelerThird)
    {
        uint32 const n = e - TravelerFirst;
        if (!Open(p, HighestEsteem) || (Kept_(p, s, KeptTravelers) & (1u << n)) || Cots::Route::Busy(c)) return true;
        Keep_(p, s, KeptTravelers, Kept_(p, s, KeptTravelers) | (1u << n));
        c->SetFacingToObject(p); c->Say(ForPlayer(p, TravelerLines[n]), LANG_UNIVERSAL); c->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
        c->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        Cots::Route::Hold(c);
        c->m_Events.AddEventAtOffset([c, n] { Cots::Route::Go(c, OutOfTheDrag[n], false, [](Creature* x) { x->DespawnOrUnsummon(); }); }, 3500ms);
        p->KilledMonsterCredit(CreditTravelers);
        return true;
    }
    return false;
}
void AddSC_cots_act_one() { new cots_act_one_player(); }
