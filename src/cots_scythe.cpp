// Children of the Sun, the Scythe of Elune: Magister Orindal and the Dark Riders. The ride into Duskwood, the farm, the man in the barn, Roland's Doom
// and the ambush before Karazhan. The places are the author's (GPS table, 29 December 2026).
//
// Each player lives these scenes alone: the people are there for him only. At the farm and at the mound he also stands in a phase of his own (bit 32),
// where neither the Defias nor the worgen are. The other bits of his phase belong to other modules and stay as they are.
#include "cots_scythe.h"
#include "cots_common.h"
#include "GameObject.h"
#include "ObjectMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "TemporarySummon.h"
#include <cstring>

namespace
{
using namespace Cots;
constexpr uint32 Tick = 500, OwnPhase = 32;
constexpr uint32 TeleportFlash = 41232, GhostVisual = 22650, HandOfLight = 1038, ArcaneBurst = 35426, GreatBurst = 63660;
constexpr uint32 OnFoot = 25684, OnHorse = 15649, Unseen = 11686, Hawkstrider = 18696, ScytheItem = 20536, SwordItem = 38632;
constexpr uint32 HorseSnorts = 729, HorseFarOff = 3610, WorgenHowls = 9036, MusicOfTheTower = 12160;
constexpr uint32 TextHaunt = 9700006, TextStonard = 9700007, TextJitters = 9700008;
constexpr bool Does = true, Says = false;

// ---- places
constexpr Place Stonard{ 0, -10475.128f, -3190.7512f, 24.271883f, 0.76455855f }, ArriveHe{ 0, -10486.475f, -3187.2837f, 24.271883f, 6.113124f }, ArriveOrindal{ 0, -10486.494f, -3192.0283f, 24.271883f, 0.16765706f };
constexpr Place Haunt{ 0, -10372.338f, -1517.384f, 87.238884f, 3.2079313f }, Roadside{ 0, -10472.143f, -1434.8405f, 66.50802f, 2.5f };
constexpr Place FarmRider{ 0, -11081.148f, -528.80865f, 32.46789f, 2.8128579f }, FarmWife{ 0, -11094.256f, -527.4282f, 32.40828f, 6.2175493f }, Hide{ 0, -11079.463f, -564.17847f, 32.571968f, 1.725076f };
constexpr Place Indoors{ 0, -11104.3f, -534.9f, 33.21f, 3.76f };
constexpr Place BarnDoor{ 0, -11098.9f, -498.28522f, 32.63195f, 5.373249f }, Stump{ 0, -11113.9f, -511.4f, 32.6f, 3.8f }, MoundAtTheBarn{ 0, -11115.5f, -512.672f, 32.6047f, 0.0f };
constexpr Place Caught{ 0, -11053.952f, -432.10886f, 28.310139f, 4.9609165f }, CaughtOrindal{ 0, -11051.2f, -429.7f, 28.31f, 3.86f };
constexpr Place Mound{ 0, -11141.2f, -1151.89f, 43.4364f, 0.0f }, MineOrindal{ 0, -11145.286f, -1155.5731f, 43.697456f, 0.80615646f }, Vision{ 0, -11142.5f, -1151.78f, 43.61f, 5.28f };
constexpr Place AmbushHe{ 0, -10786.61f, -1948.3212f, 123.32109f, 0.09618011f }, AmbushOrindal{ 0, -10788.857f, -1950.7406f, 123.28284f, 0.22184378f }, Snare{ 0, -10768.299f, -1945.6716f, 122.47322f, 0.07654548f };
constexpr Place LastWords{ 0, -10784.606f, -1952.7906f, 123.44073f, 3.2024317f };
constexpr Place Tracks[] = { { 0, -11155.874f, -2158.4314f, 67.70888f, 0.0f }, { 0, -10845.809f, -2089.617f, 122.19625f, 0.0f }, { 0, -10591.306f, -2123.7976f, 90.90143f, 0.0f }, { 0, -10465.369f, -1630.5421f, 74.15364f, 0.0f } };
constexpr char const* TrackLines[] = { "The hoofprints begin here, at the foot of the tower. They are burned into the rock.", "Two horses, side by side. Both were heading away from the tower.", "These prints are fresh, and still warm to the touch.", "The prints leave the pass. The dark trees ahead belong to Duskwood." };
using Way = std::vector<Position>;
// the ride, in stretches that a client can take in one piece. Between the third and the fourth he leaps down from the rock
Way const TheRide[] = {
    { { -10540.456f, -1369.1816f, 54.507076f, 0 }, { -10543.053f, -1324.8076f, 45.364956f, 0 }, { -10549.695f, -1319.3514f, 43.34902f, 0 } },
    { { -10571.283f, -1302.4335f, 47.575813f, 0 }, { -10593.028f, -1299.329f, 46.200695f, 0 }, { -10600.141f, -1301.1816f, 47.992973f, 0 }, { -10614.01f, -1292.8976f, 49.113293f, 0 }, { -10618.469f, -1286.2646f, 47.921745f, 0 } },
    { { -10637.035f, -1258.6959f, 32.59558f, 2.1633348f } },
    { { -10661.836f, -1219.9161f, 29.25658f, 0 }, { -10675.447f, -1202.2092f, 26.603132f, 0 }, { -10683.879f, -1194.7101f, 27.519838f, 0 }, { -10756.672f, -1143.5022f, 26.920748f, 0 } },
    { { -10779.59f, -1112.9507f, 30.343357f, 0 }, { -10804.793f, -1028.5454f, 47.43427f, 0 }, { -10806.704f, -973.7888f, 55.98045f, 0 } },
    { { -10793.914f, -923.2439f, 55.643993f, 0 }, { -10817.253f, -850.3341f, 55.82586f, 0 }, { -10846.457f, -790.6557f, 55.96049f, 0 } },
    { { -10898.33f, -738.139f, 55.31282f, 0 }, { -10915.143f, -738.3297f, 54.353462f, 0 }, { -10940.271f, -739.80066f, 50.157272f, 0 } },
    { { -11000.182f, -720.3452f, 43.932117f, 0 }, { -11014.069f, -677.1929f, 37.62311f, 0 }, { -11030.288f, -643.81036f, 29.006998f, 0 }, { -11041.284f, -619.9672f, 27.233934f, 0 } },
    { { -11066.151f, -551.978f, 33.719093f, 0 }, { FarmRider.x, FarmRider.y, FarmRider.z, FarmRider.o } } };
constexpr Place RideStart{ 0, -10522.538f, -1395.3496f, 61.575478f, 2.2300987f };
constexpr uint32 Leap = 2, NearDarkshire = 1, OffTheRoad = 7, ToTheFarm = 8, Legs = 9;
Way const HeLeaves = { { -11041.284f, -619.9672f, 27.233934f, 0 }, { -11030.288f, -643.81036f, 29.006998f, 0 }, { -11014.069f, -677.1929f, 37.62311f, 0 }, { -11000.182f, -720.3452f, 43.932117f, 5.02f } };
Way const JittersFlight = { { -11105.2f, -498.3f, 32.85f, 0 }, { -11101.6f, -486.8f, 32.85f, 0 }, { -11099.343f, -479.47696f, 32.317566f, 0 }, { -11090.679f, -464.38522f, 31.528519f, 0 }, { -11065.939f, -442.7007f, 29.74017f, 0 }, { Caught.x, Caught.y, Caught.z, Caught.o } };
Way const JittersGoes = { { -11048.4f, -421.6f, 32.5f, 0 }, { -11044.1f, -410.4f, 36.6f, 0 }, { -11041.2f, -402.9f, 38.9f, 0 }, { -11040.6f, -386.9f, 44.0f, 0 }, { -11040.0f, -372.0f, 45.4f, 0 } };
constexpr Place MineEnters{ 0, -11119.423f, -1172.989f, 42.129093f, 2.7500103f };
Way const IntoTheMine = { { -11129.31f, -1168.3026f, 43.467518f, 0 }, { -11137.36f, -1164.3773f, 42.532475f, 2.0667136f } };
constexpr Place HisWayStart{ 0, -10727.885f, -1979.656f, 121.62694f, 1.7769334f }, NewWayStart{ 0, -10809.385f, -2001.0538f, 123.56699f, 1.238935f };
Way const HisWay = { { -10731.543f, -1961.8131f, 121.553024f, 0 }, { -10753.399f, -1944.3717f, 122.364174f, 0 }, { -10766.976f, -1945.7893f, 122.45317f, 3.2456286f } };
Way const HisWayAgain = { { -10731.543f, -1961.8131f, 121.553024f, 0 }, { -10753.399f, -1944.3717f, 122.364174f, 0 }, { -10763.6f, -1945.4f, 122.45f, 3.2456286f } };
Way const NewWay = { { -10803.888f, -1984.4692f, 123.07446f, 0 }, { -10784.171f, -1955.582f, 123.127556f, 0 }, { -10772.8f, -1948.8f, 122.5f, 0.5281491f } };

struct State;
enum Who : uint32 { Orindal, Rider, RiderB, RiderC, Wife, Son, Daughter, Jitters, Lord, Velinde, CastCount, Nobody = 100, Him };
enum Thing : uint32 { Tree, Bush, Dirt, Scythe, Ring, Wound, ThingCount };
struct Line { uint32 who, to, wait, emote; bool action; char const* text; void (*also)(Player*, State&) = nullptr; uint32 blizzards = 0; };      // blizzards: the number of a text of the original game
enum Stages : uint32 { Idle, Riding, Hiding, Watching, Chasing, InTheMine, Arriving, Laying, Coming, Fighting, Freeing };
enum Modes : uint32 { None, Follows, AtTheCatch, AtTheAmbush, AtTheEnd };
struct State : DataMap::Base
{
    uint32 timer = 0, now = 0; bool fresh = true;
    std::array<ObjectGuid, CastCount> cast{}; std::array<ObjectGuid, ThingCount> things{};
    Line const* scene = nullptr; std::size_t lines = 0, next = 0; uint32 wait = 0; void (*after)(Player*, State&) = nullptr;
    uint32 stage = Idle, since = 0;                  // what is going on, and since when
    uint32 leg = 0; bool holds = false, there = false, called = false, half = false; uint32 warned = 0;      // the ride: the stretch he is on, whether he waits
    bool sheltered = false, rooted = false, hidden = false, apart = false, moving = false, tried = false, left = false, led = false;      // no creature minds him; he can't move; he has another shape; the phase of his own; carried by Orindal; the ambush failed once
    std::array<bool, 8> took{};
};
State& Of(Player* p) { return *p->CustomData.GetDefault<State>("children_scythe"); }
uint32 Count(Player* p, uint32 quest, uint32 credit) { return p->GetReqKillOrCastCurrentCount(quest, int32(credit)); }
Creature* Cast(Player* p, State& s, uint32 who) { return who < CastCount ? Find(p, s.cast[who]) : nullptr; }
void Enter(State& s, uint32 stage) { s.stage = stage; s.since = s.now; }

// ---- his own phase, shelter, shape
void SetApart(Player* p, State& s, bool on)
{
    if (s.apart == on) return;
    s.apart = on;
    uint32 const have = p->GetPhaseMask(), want = on ? (have & ~1u) | OwnPhase : (have & ~OwnPhase) | 1u;
    p->SetPhaseMask(want, true);
    for (ObjectGuid const& g : s.cast) if (Creature* c = Find(p, g)) c->SetPhaseMask(want, true);
}
void Shelter(Player* p, State& s, bool on) { if (s.sheltered == on) return; s.sheltered = on; p->SetImmuneToNPC(on); }
void Root(Player* p, State& s, bool on) { if (s.rooted == on) return; s.rooted = on; p->SetControlled(on, UNIT_STATE_ROOT); }
void Take(Player* p, State& s, uint32 thing) { if (s.things[thing] && p->IsInWorld()) if (GameObject* g = ObjectAccessor::GetGameObject(*p, s.things[thing])) g->Delete(); s.things[thing].Clear(); }
void Put(Player* p, State& s, uint32 thing, uint32 entry, float x, float y, float z, float o, float lean = 0.0f)
{
    Take(p, s, thing);
    // turned by o, and leaning over by so much
    float const a = o * 0.5f, b = lean * 0.5f;
    if (GameObject* g = p->SummonGameObject(entry, x, y, z, o, -std::sin(a) * std::sin(b), std::cos(a) * std::sin(b), std::sin(a) * std::cos(b), std::cos(a) * std::cos(b), 600, false)) s.things[thing] = g->GetGUID();
}
void Unveil(Player* p, State& s)
{
    if (!s.hidden) return;
    s.hidden = false; p->RestoreDisplayId(); Take(p, s, Tree); Take(p, s, Bush);
    if (Creature* c = Cast(p, s, Orindal)) { c->RestoreDisplayId(); c->CastSpell(c, TeleportFlash, true); }
    p->ResummonPetTemporaryUnSummonedIfAny();
}

// ---- people
Creature* Bring(Player* p, State& s, uint32 who, uint32 entry, Place const& at)
{
    Remove(p, s.cast[who]);
    Creature* c = Call(p, entry, at.x, at.y, at.z, at.o);
    if (!c) return nullptr;
    s.cast[who] = c->GetGUID(); c->SetPhaseMask(p->GetPhaseMask(), true);
    if (who != Orindal) { c->SetReactState(REACT_PASSIVE); c->SetImmuneToAll(true); }
    if (entry == RiderSeen || entry == RiderSnared) c->SetSheath(SHEATH_STATE_MELEE);      // the horse and its rider are one model, without a place for a weapon at his back
    if (entry == RiderSeen || entry == RiderSnared) c->SetVisibilityDistanceOverride(VisibilityDistanceType::Large);      // he is seen from afar
    if (who == Orindal) { c->RemoveNpcFlag(UNIT_NPC_FLAG_QUESTGIVER | UNIT_NPC_FLAG_GOSSIP); c->SetSheath(SHEATH_STATE_UNARMED); }
    if (who == Jitters) c->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
    return c;
}
void Holds(Creature* c, uint32 item) { if (c) { c->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, item); c->SetSheath(SHEATH_STATE_MELEE); } }
void Dismounts(Creature* c, bool down) { if (c) c->SetDisplayId(down ? OnFoot : OnHorse); }
void Sweep(Player* p, State& s) { for (ObjectGuid& g : s.cast) Remove(p, g); for (uint32 i = 0; i < ThingCount; ++i) Take(p, s, i); }
// whatever is going on ends here, and everything is as it was
void Stop(Player* p, State& s)
{
    s.scene = nullptr; s.after = nullptr; Unveil(p, s); Root(p, s, false); Shelter(p, s, false); Sweep(p, s); SetApart(p, s, false);
    s.stage = Idle; s.holds = s.there = s.called = s.half = s.moving = s.led = false; s.leg = 0; s.warned = 0;
}
void Giver(Player* p, Creature* c, uint32 flags)
{
    if (!c || (c->GetNpcFlags() & (UNIT_NPC_FLAG_QUESTGIVER | UNIT_NPC_FLAG_GOSSIP)) == flags) return;
    c->RemoveNpcFlag(UNIT_NPC_FLAG_QUESTGIVER | UNIT_NPC_FLAG_GOSSIP); if (flags) c->SetNpcFlag(NPCFlags(flags));
    if (flags & UNIT_NPC_FLAG_QUESTGIVER) p->PlayerTalkClass->SendQuestGiverStatus(uint8(p->GetQuestDialogStatus(c)), c->GetGUID());
}
void Halt(Creature* c) { if (c && c->GetMotionMaster()->GetCurrentMovementGeneratorType() == FOLLOW_MOTION_TYPE) { c->GetMotionMaster()->Clear(); c->GetMotionMaster()->MoveIdle(); } }
void Beside(Player* p, Creature* c)
{
    float x, y, z; p->GetClosePoint(x, y, z, p->GetObjectSize(), 3.0f, float(M_PI) * 0.75f);
    c->CombatStop(true); c->GetThreatMgr().ClearAllThreat(); c->NearTeleportTo(x, y, z, p->GetOrientation()); c->GetMotionMaster()->Clear();
}
// he keeps up with the player, mounted when the player is; during the pursuit he rides in any case
void KeepUp(Player* p, Creature* c, bool ride = false)
{
    if (Route::Busy(c)) return;
    bool const rides = ride || (p->IsMounted() && !p->IsFlying());
    if (rides && !c->IsMounted() && !c->GetVictim()) c->Mount(Hawkstrider); else if (!rides && c->IsMounted()) c->Dismount();
    float const want = std::max(1.2f, p->GetSpeedRate(MOVE_RUN) * 1.08f);
    if (std::abs(c->GetSpeedRate(MOVE_RUN) - want) > 0.03f) c->SetSpeed(MOVE_RUN, want, true);
    if (c->GetVictim() && p->GetDistance(c) < 50.0f) return;
    if (p->GetDistance(c) > 45.0f && !p->IsFalling()) { Beside(p, c); return; }
    // down from the rock after him
    if (c->GetPositionZ() - p->GetPositionZ() > 7.0f && !p->IsFalling() && c->GetMotionMaster()->GetCurrentMovementGeneratorType() != EFFECT_MOTION_TYPE) { float x, y, z; p->GetClosePoint(x, y, z, p->GetObjectSize(), 3.0f, float(M_PI) * 0.75f); c->GetMotionMaster()->Clear(); c->GetMotionMaster()->MoveJump(x, y, z, 14.0f, 4.0f); return; }
    if (c->getStandState() != UNIT_STAND_STATE_STAND) c->SetStandState(UNIT_STAND_STATE_STAND);
    uint8 const now = c->GetMotionMaster()->GetCurrentMovementGeneratorType();
    if (now != FOLLOW_MOTION_TYPE && now != EFFECT_MOTION_TYPE) c->GetMotionMaster()->MoveFollow(p, 2.5f, float(M_PI) * 0.75f);
}

// ---- what is said
template <std::size_t N> bool Begin(State& s, Line const (&l)[N], void (*after)(Player*, State&) = nullptr)
{
    s.scene = l; s.lines = N; s.next = 0; s.wait = l[0].wait; s.after = after;
    return true;
}
void Speak(Player* p, State& s, uint32 who, uint32 emote, char const* text) { if (Creature* c = Cast(p, s, who)) { if (!c->isMoving()) TurnTo(c, p); Tell(p, c, emote, Says, ForPlayer(p, text)); } }
void RunScene(Player* p, State& s)
{
    if (!s.scene) return;
    if (s.wait > Tick) { s.wait -= Tick; return; }
    if (s.next < s.lines)
    {
        Line const& l = s.scene[s.next]; Line const* const before = s.scene;
        if (l.also) l.also(p, s);
        if (s.scene != before) return;      // it has been broken off, or another one has begun
        std::string text = l.text ? l.text : "";
        if (l.blizzards) if (BroadcastText const* b = sObjectMgr->GetBroadcastText(l.blizzards)) { text = b->GetText(LOCALE_enUS, GENDER_FEMALE); if (text.empty()) text = b->GetText(LOCALE_enUS, GENDER_MALE); }
        if (!text.empty()) if (Creature* c = Cast(p, s, l.who))
        {
            Creature* he = Cast(p, s, l.to); WorldObject* to = l.to == Him ? static_cast<WorldObject*>(p) : he;
            if (to && !l.action && !c->isMoving() && !Route::Busy(c)) c->SetFacingToObject(to);
            Tell(p, c, l.emote, l.action, ForPlayer(p, text));
        }
        if (++s.next < s.lines) { uint32 const w = s.scene[s.next].wait; s.wait = w ? w : !text.empty() ? 1300 + 42 * uint32(text.size()) : 1500; return; }
        s.wait = !text.empty() && s.after ? 1300 + 42 * uint32(text.size()) : Tick; if (s.after) return;
    }
    s.scene = nullptr;
    if (auto then = s.after) { s.after = nullptr; then(p, s); }
}

// ---- 177, the ride
// One stretch follows the other without a halt, so nothing may wait for the end of the one before (Route::Go does)
void Gallop(Creature* c, Way const& way, float speed)
{
    c->GetMotionMaster()->Clear(); c->GetMotionMaster()->MoveIdle(); c->SetWalk(false);
    Movement::MoveSplineInit init(c); Movement::PointsArray path; path.push_back(G3D::Vector3(c->GetPositionX(), c->GetPositionY(), c->GetPositionZ()));
    for (Position const& a : way)
    {
        G3D::Vector3 const from = path.back(), to(a.GetPositionX(), a.GetPositionY(), a.GetPositionZ());
        uint32 const n = std::max<uint32>(1, uint32((to - from).length() / 2.0f));
        for (uint32 i = 1; i <= n; ++i)
        {
            G3D::Vector3 q = from + (to - from) * (float(i) / float(n));
            for (float up : { 1.4f, 3.0f, 6.0f }) { float const z = c->GetMap()->GetHeight(c->GetPhaseMask(), q.x, q.y, q.z + up, true, 2.0f * up); if (std::isfinite(z) && std::abs(z - q.z) < up) { q.z = z; break; } }
            path.push_back(q);
        }
    }
    init.MovebyPath(path); init.SetWalk(false); init.SetVelocity(speed); init.Launch();
}
constexpr float PatrolSpeed = 11.2f, PursuitSpeed = PatrolSpeed * 0.8f;      // the riders on the roads go as fast as a first mount
void NextStretch(Player* p, State& s);
void RideOn(Player* p, State& s)
{
    Creature* c = Cast(p, s, Rider);
    if (!c || s.stage != Riding) return;
    s.holds = false;
    if (s.leg == NearDarkshire) Speak(p, s, Orindal, 0, "Lights ahead. That is Darkshire. We go around it.");
    if (s.leg == OffTheRoad) { SetApart(p, s, true); Speak(p, s, Orindal, 0, "He is leaving the road. There, toward the farm!"); }
    if (s.leg == OffTheRoad)
    {
        // they stand there before he comes
        if (Creature* w = Bring(p, s, Wife, FarmersWife, FarmWife)) w->SetSheath(SHEATH_STATE_UNARMED);
        Bring(p, s, Son, FarmersSon, { 0, FarmWife.x - 1.0f, FarmWife.y + 1.3f, FarmWife.z, FarmWife.o }); Bring(p, s, Daughter, FarmersDaughter, { 0, FarmWife.x - 0.8f, FarmWife.y - 1.3f, FarmWife.z, FarmWife.o });
    }
    ObjectGuid const mine = p->GetGUID(); uint32 const leg = s.leg;
    auto then = [mine, leg](Creature* r) { if (Player* q = ObjectAccessor::GetPlayer(*r, mine)) { State& t = Of(q); if (t.stage == Riding && t.leg == leg && Find(q, t.cast[Rider]) == r) { ++t.leg; NextStretch(q, t); } } };
    if (s.leg == Leap)
    {
        Position const& a = TheRide[Leap].back();
        // a leap as a body makes it: up from the edge, over, and down, in less than two seconds
        c->HandleEmoteCommand(EMOTE_ONESHOT_JUMPSTART); c->PlayDirectSound(HorseSnorts, p);
        c->GetMotionMaster()->Clear(); c->GetMotionMaster()->MoveJump(a.GetPositionX(), a.GetPositionY(), a.GetPositionZ(), 17.7f, 17.3f);
        c->m_Events.AddEventAtOffset([c] { c->HandleEmoteCommand(EMOTE_ONESHOT_JUMPEND); }, 1850ms);
        c->m_Events.AddEventAtOffset([c, then] { then(c); }, 2300ms);
        return;
    }
    float const speed = PursuitSpeed;
    float length = 0; Position from = c->GetPosition();
    for (Position const& a : TheRide[s.leg]) { length += from.GetExactDist(&a); from = a; }
    Gallop(c, TheRide[s.leg], speed);
    c->m_Events.AddEventAtOffset([c, then] { then(c); }, Milliseconds(uint32(length / speed * 1000.0f) + (s.leg == ToTheFarm ? 400 : 0)));
}
void NextStretch(Player* p, State& s)
{
    Creature* c = Cast(p, s, Rider);
    if (!c) return;
    if (s.leg >= Legs) { s.there = true; c->SetFacingTo(FarmRider.o); Enter(s, Hiding); return; }
    if (s.leg == ToTheFarm) if (Creature* o = Cast(p, s, Orindal)) { Halt(o); o->Dismount(); o->GetMotionMaster()->Clear(); Walk(o, Hide.x, Hide.y, Hide.z, Hide.o, true); s.led = true; }
    if (p->GetDistance(c) > 78.0f && s.leg != ToTheFarm) { s.holds = true; c->SetFacingToObject(p); return; }      // he waits for them without knowing it
    RideOn(p, s);
}
void RideBegins(Player* p, State& s)
{
    Stop(p, s); Enter(s, Riding); s.warned = s.now;
    Creature* o = Bring(p, s, Orindal, OrindalBeside, Haunt); Creature* r = Bring(p, s, Rider, RiderSeen, RideStart);
    if (!o || !r) { Stop(p, s); return; }
    Shelter(p, s, true); s.led = true; s.holds = true;
    Speak(p, s, Orindal, EMOTE_ONESHOT_POINT, "He is on the road below us. Come!");
    o->Mount(Hawkstrider);
    o->m_Events.AddEventAtOffset([o] { Walk(o, Roadside.x, Roadside.y, Roadside.z, Roadside.o, true); }, 1500ms);
}
void RideFails(Player* p, State& s) { if (p->IsAlive()) Speak(p, s, Orindal, 0, "We have lost him. Meet me at Beggar's Haunt."); Stop(p, s); }

// ---- 177, the farm
void Light(Player* p, State& s) { if (Creature* c = Cast(p, s, Rider)) { c->SetFacingToObject(Cast(p, s, Wife) ? static_cast<WorldObject*>(Cast(p, s, Wife)) : p); c->HandleEmoteCommand(EMOTE_ONESHOT_SPELL_CAST); } if (Creature* w = Cast(p, s, Wife)) w->CastSpell(w, HandOfLight, true); }
void SheFalls(Player* p, State& s) { if (Creature* w = Cast(p, s, Wife)) { w->HandleEmoteCommand(EMOTE_ONESHOT_TALK); w->m_Events.AddEventAtOffset([w] { w->SetStandState(UNIT_STAND_STATE_KNEEL); }, 2500ms); } }
void LordSpeaks(Player* p, State& s) { Bring(p, s, Lord, TheLord, { 0, FarmRider.x, FarmRider.y, FarmRider.z + 2.0f, 0.0f }); }
void HeGoesIn(Player* p, State& s)
{
    Remove(p, s.cast[Lord]);
    float shift = 0;
    for (uint32 who : { Son, Daughter, Wife }) if (Creature* c = Cast(p, s, who)) { c->SetStandState(UNIT_STAND_STATE_STAND); Walk(c, Indoors.x - shift, Indoors.y - shift * 0.5f, Indoors.z, Indoors.o, who != Wife); shift += 0.5f; c->DespawnOrUnsummon(who == Wife ? 5200ms : 2600ms); }
    if (Creature* r = Cast(p, s, Rider))
    {
        Dismounts(r, true); r->HandleEmoteCommand(EMOTE_ONESHOT_NONE);
        r->m_Events.AddEventAtOffset([r] { Walk(r, Indoors.x, Indoors.y, Indoors.z, Indoors.o); }, 2500ms);
        r->m_Events.AddEventAtOffset([r] { r->SetVisible(false); }, 8200ms);
    }
}
void HeComesOut(Player* p, State& s) { if (Creature* r = Cast(p, s, Rider)) { r->SetVisible(true); Walk(r, FarmRider.x, FarmRider.y, FarmRider.z, 5.3f); } }
void HeMounts(Player* p, State& s) { if (Creature* r = Cast(p, s, Rider)) { Dismounts(r, false); r->PlayDirectSound(HorseSnorts, p); r->SetFacingToObject(p); } }
void Veil(Player* p, State& s)
{
    p->RemoveAurasByType(SPELL_AURA_MOD_SHAPESHIFT); p->UnsummonPetTemporaryIfAny();
    s.hidden = true; p->CastSpell(p, TeleportFlash, true); p->SetDisplayId(Unseen);
    Put(p, s, Tree, FalseTree, p->GetPositionX(), p->GetPositionY(), p->GetPositionZ() - 0.1f, 1.0f);
    if (Creature* o = Cast(p, s, Orindal)) { o->CastSpell(o, TeleportFlash, true); o->SetDisplayId(Unseen); Put(p, s, Bush, FalseBush, o->GetPositionX(), o->GetPositionY(), o->GetPositionZ() - 0.05f, 2.0f); }
}
void HeRidesUp(Player* p, State& s)
{
    Creature* r = Cast(p, s, Rider);
    if (!r) return;
    float const a = p->GetAngle(r), x = p->GetPositionX() + 3.4f * std::cos(a), y = p->GetPositionY() + 3.4f * std::sin(a), z = Floor(p, x, y, p->GetPositionZ());
    Route::Go(r, { { x, y, z, Position::NormalizeOrientation(a + float(M_PI)) } }, true, [](Creature*) { }, 4.6f);
}
void HeRidesOff(Player* p, State& s)
{
    Creature* r = Cast(p, s, Rider);
    if (!r) return;
    // around the tree, on the side where the bush isn't
    Way w = { { p->GetPositionX() + 6.0f, p->GetPositionY() + 1.0f, p->GetPositionZ(), 0 }, { p->GetPositionX() + 9.0f, p->GetPositionY() - 10.0f, p->GetPositionZ(), 0 } }; w.insert(w.end(), HeLeaves.begin(), HeLeaves.end());
    r->PlayDirectSound(HorseSnorts, p); Route::Go(r, w, true, [](Creature* c) { c->DespawnOrUnsummon(); }, 6.5f);
}
void JittersComes(Player* p, State& s)
{
    Unveil(p, s); Root(p, s, false);
    Creature* c = Bring(p, s, Jitters, JittersOurs, BarnDoor);
    if (!c) return;
    Walk(c, Stump.x, Stump.y, Stump.z, Stump.o); ObjectGuid const mine = p->GetGUID();
    c->m_Events.AddEventAtOffset([c, mine]
    {
        c->SetFacingTo(c->GetAngle(MoundAtTheBarn.x, MoundAtTheBarn.y)); c->SetStandState(UNIT_STAND_STATE_KNEEL);
        if (Player* q = ObjectAccessor::GetPlayer(*c, mine)) Put(q, Of(q), Dirt, DirtMound, MoundAtTheBarn.x, MoundAtTheBarn.y, MoundAtTheBarn.z, 0.0f);
    }, 9500ms);
}
void JittersRuns(Player* p, State& s)
{
    if (Creature* c = Cast(p, s, Jitters)) { c->SetStandState(UNIT_STAND_STATE_STAND); Route::Go(c, JittersFlight, true, [](Creature* j) { j->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_COWER); }, 7.6f); }
    s.led = false; Enter(s, Chasing);
}
constexpr Line TheFarm[] = {
    { Wife, Nobody, 1500, 0, Does, "A woman stands before her door. Two children hold on to her skirt." },
    { Rider, Wife, 4500, EMOTE_ONESHOT_NONE, Says, "The Scythe of Elune. Where is it?" },
    { Wife, Rider, 3500, EMOTE_ONESHOT_QUESTION, Says, "The scythe? Everybody around here knows about that." },
    { Wife, Rider, 0, EMOTE_ONESHOT_POINT, Says, "I can show you the place. It's a long way from here." },
    { Wife, Rider, 0, EMOTE_ONESHOT_TALK, Says, "The little ones would only slow us down. Leave them, and I'll come with you." },
    { Rider, Wife, 0, 0, Does, "The rider raises a small gem. A pale light creeps out of it, takes the shape of a hand, and closes around her head.", Light },
    { Wife, Nobody, 5500, 0, Does, "Her lips move, but she makes no sound. Then she falls to her knees.", SheFalls },
    { Lord, Nobody, 5000, 0, Says, "She has never seen it. She was thinking of her children.", LordSpeaks },
    { Rider, Wife, 0, 0, Says, "The lord has judged." },
    { Rider, Nobody, 3000, 0, Does, "The rider dismounts. The door of the farmhouse closes behind him. One after another, the lamps go out.", HeGoesIn },
    { Orindal, Him, 11000, 0, Says, "He is coming this way. Hold still!", HeComesOut },
    { Orindal, Him, 3000, EMOTE_ONESHOT_SPELL_CAST, Says, "You are a tree, $N. I suggest that you believe it." },
    { Nobody, Nobody, 1200, 0, Does, nullptr, Veil },
    { Nobody, Nobody, 2500, 0, Does, nullptr, HeMounts },
    { Nobody, Nobody, 1500, 0, Does, nullptr, HeRidesUp },
    { Rider, Nobody, 7500, 0, Does, "The rider stops in front of you. His horse lowers its head and breathes upon your bark." },
    { Rider, Nobody, 8000, 0, Does, "For a long moment nothing moves. Then the hooves fade away along the road.", HeRidesOff },
    { Orindal, Nobody, 8000, 0, Says, "Not yet." },
    { Orindal, Nobody, 6000, 0, Says, "Now." },
    { Jitters, Nobody, 1500, 0, Does, "The barn door opens by a hand's width. A man creeps out, drops a small book into a hole behind the old stump, and covers it with earth.", JittersComes },
    { Orindal, Him, 12500, EMOTE_ONESHOT_POINT, Says, "He was in there the entire time. After him!" },
    { Jitters, Nobody, 1500, 0, Says, "No! No, no, no! Stay away from me!", JittersRuns } };
void FarmWitnessed(Player* p, State& s) { if (Open(p, YorgenFarm) && !Count(p, YorgenFarm, CreditFarm)) p->KilledMonsterCredit(CreditFarm); if (s.stage == Watching) JittersRuns(p, s); }
void HeIsCaught(Player* p, State& s)
{
    Creature* o = Cast(p, s, Orindal);
    if (!o) o = Bring(p, s, Orindal, OrindalBeside, CaughtOrindal);
    if (o) { Halt(o); o->Dismount(); o->GetMotionMaster()->Clear(); o->NearTeleportTo(CaughtOrindal.x, CaughtOrindal.y, Floor(p, CaughtOrindal.x, CaughtOrindal.y, CaughtOrindal.z), CaughtOrindal.o); o->CastSpell(o, TeleportFlash, true); }
    if (Creature* j = Cast(p, s, Jitters)) { ObjectGuid const mine = p->GetGUID(); j->m_Events.AddEventAtOffset([j, mine] { if (Player* q = ObjectAccessor::GetPlayer(*j, mine)) { State& t = Of(q); if (Creature* x = Cast(q, t, Orindal)) Tell(q, x, EMOTE_ONESHOT_NONE, Says, "That is far enough."); } }, 900ms); }
    SetApart(p, s, false); Shelter(p, s, false); Take(p, s, Dirt); s.stage = Idle;
    if (Open(p, YorgenFarm) && !Count(p, YorgenFarm, CreditCaught)) p->KilledMonsterCredit(CreditCaught);
}

// ---- 178, the man in the barn
constexpr Line TheQuestion[] = {
    { Jitters, Him, 1500, EMOTE_ONESHOT_EXCLAMATION, Says, "I didn't know what it was! It was just sticking out of the rubble, down in the mine. Roland's Doom!" },
    { Jitters, Him, 0, EMOTE_ONESHOT_TALK, Says, "I pulled it out. That's all I did! Then they came out of the walls. Wolves that walk like men!" },
    { Orindal, Jitters, 0, EMOTE_ONESHOT_QUESTION, Says, "And the scythe?" },
    { Jitters, Orindal, 0, EMOTE_ONESHOT_EXCLAMATION, Says, "I dropped it and ran! It's still down there, I swear it!" },
    { Jitters, Nobody, 0, EMOTE_ONESHOT_CRY, Says, "She never even knew that I was in her barn. I heard everything. I didn't do anything." },
    { Orindal, Jitters, 6500, EMOTE_ONESHOT_POINT, Says, "There is an abandoned town in the west, Raven Hill. Go there and hide. You have met nobody tonight." },
    { Jitters, Orindal, 0, EMOTE_ONESHOT_EXCLAMATION, Says, "They'll find me. They find everybody!" },
    { Orindal, Jitters, 0, EMOTE_ONESHOT_TALK, Says, "Then I advise you to start running." } };
void Answered(Player* p, State& s)
{
    if (Creature* j = Cast(p, s, Jitters)) { j->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0); Route::Go(j, JittersGoes, true, [](Creature* c) { c->DespawnOrUnsummon(); }, 7.6f); }
    if (Open(p, ManInTheBarn)) p->KilledMonsterCredit(CreditQuestioned);
}

// ---- 179, the mine
void SheComes(Player* p, State& s) { if (Creature* v = Bring(p, s, Velinde, VelindeOurs, Vision)) { v->AddAura(GhostVisual, v); v->SetStandState(UNIT_STAND_STATE_KNEEL); } }
void SheGoes(Player* p, State& s) { Remove(p, s.cast[Velinde]); }
void ItLiesThere(Player* p, State& s) { if (Creature* o = Cast(p, s, Orindal)) o->SetFacingTo(o->GetAngle(Mound.x, Mound.y)); Put(p, s, Scythe, ScytheInTheRubble, Mound.x + 0.3f, Mound.y + 0.4f, Mound.z + 0.35f, 2.2f, 1.1f); }
void HeEntersTheMine(Player* p, State& s) { if (Creature* r = Bring(p, s, Rider, RiderSeen, MineEnters)) { r->PlayDirectSound(HorseSnorts, p); Route::Go(r, IntoTheMine, false, [](Creature*) { }, 3.6f); } }
void ItFliesToHim(Player* p, State& s)
{
    Creature* r = Cast(p, s, Rider);
    if (!r) return;
    r->HandleEmoteCommand(EMOTE_ONESHOT_SPELL_CAST); ObjectGuid const mine = p->GetGUID();
    r->m_Events.AddEventAtOffset([r, mine] { if (Player* q = ObjectAccessor::GetPlayer(*r, mine)) Take(q, Of(q), Scythe); r->CastSpell(r, ArcaneBurst, true); Holds(r, ScytheItem); }, 900ms);
    r->m_Events.AddEventAtOffset([r, mine] { if (Player* q = ObjectAccessor::GetPlayer(*r, mine)) r->PlayDirectSound(WorgenHowls, q); }, 2200ms);
}
void Away(Player* p, State& s)
{
    if (Creature* o = Cast(p, s, Orindal)) { o->HandleEmoteCommand(EMOTE_ONESHOT_SPELL_CAST); o->CastSpell(o, TeleportFlash, true); }
    p->CastSpell(p, TeleportFlash, true);
}
constexpr Line TheMine[] = {
    { Velinde, Nobody, 2000, 0, Says, nullptr, SheComes, 1359 },
    { Velinde, Nobody, 0, 0, Says, nullptr, nullptr, 1360 },
    { Orindal, Nobody, 0, EMOTE_ONESHOT_TALK, Says, "So this is where her journey ended.", SheGoes },
    { Orindal, Him, 3500, EMOTE_ONESHOT_POINT, Says, "There, beneath the stones! Do not touch it.", ItLiesThere },
    { Orindal, Nobody, 4000, 0, Does, "The torches burn low. Behind you, a horse snorts.", HeEntersTheMine },
    { Rider, Him, 6500, 0, Says, "Found." },
    { Orindal, Him, 2500, EMOTE_ONESHOT_NO, Says, "Take your hand off your weapon, $N. He is looking at the scythe. Let him look!" },
    { Rider, Nobody, 0, 0, Does, "The rider stretches out his hand. The scythe tears itself out of the rubble and flies into it. From every tunnel of the mine comes a howl.", ItFliesToHim },
    { Orindal, Him, 5500, EMOTE_ONESHOT_EXCLAMATION, Says, "Hold on to me. Now!" },
    { Nobody, Nobody, 1800, 0, Does, nullptr, Away },
    { Nobody, Nobody, 1000, 0, Does, nullptr } };
void ToStonard(Player* p, State& s)
{
    if (Open(p, RolandsDoom)) p->KilledMonsterCredit(CreditMound);
    Stop(p, s); Enter(s, Arriving); s.moving = true;
    p->Dismount(); p->CombatStop(true);
    p->TeleportTo(ArriveHe.map, ArriveHe.x, ArriveHe.y, ArriveHe.z, ArriveHe.o);
}

// ---- 180, the ambush
void HeDrawsTheRing(Player* p, State& s)
{
    if (Creature* o = Cast(p, s, Orindal)) { o->SetFacingTo(o->GetAngle(Snare.x, Snare.y)); o->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_SPELL_CHANNEL_DIRECTED); }
    Put(p, s, Ring, RingOfRunes, Snare.x, Snare.y, Snare.z + 0.05f, 0.0f);
}
void HeWalksOut(Player* p, State& s) { if (Creature* o = Cast(p, s, Orindal)) Walk(o, Snare.x - 4.5f, Snare.y - 0.6f, Floor(p, Snare.x - 4.5f, Snare.y - 0.6f, Snare.z), 0.1f); }
void HeWalksBack(Player* p, State& s) { Take(p, s, Ring); if (Creature* o = Cast(p, s, Orindal)) { o->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0); Walk(o, AmbushOrindal.x, AmbushOrindal.y, AmbushOrindal.z, AmbushOrindal.o, true); } }
constexpr Line TheSnare[] = {
    { Orindal, Him, 2500, EMOTE_ONESHOT_POINT, Says, "Here, where the road narrows. Stay out of the circle." },
    { Nobody, Nobody, 1500, 0, Does, nullptr, HeWalksOut },
    { Orindal, Nobody, 6500, 0, Does, "Orindal draws a ring of runes upon the ground. They glow for a moment, then fade into the dust.", HeDrawsTheRing },
    { Orindal, Nobody, 6000, 0, Says, "Behind the rocks, $N. Wait for my word.", HeWalksBack } };
void HeComes(Player* p, State& s)
{
    Enter(s, Coming);
    Creature* r = Bring(p, s, Rider, RiderSnared, HisWayStart);
    if (!r) { Stop(p, s); s.tried = true; return; }
    r->PlayDirectSound(HorseFarOff, p); ObjectGuid const mine = p->GetGUID();
    r->m_Events.AddEventAtOffset([r, mine]
    {
        Route::Go(r, HisWay, true, [mine](Creature* c) { if (Player* q = ObjectAccessor::GetPlayer(*c, mine)) if (Of(q).stage == Coming) Of(q).there = true; }, 9.0f);
    }, 2500ms);
}
void TheSnareCloses(Player* p, State& s)
{
    s.there = false; Enter(s, Fighting); s.half = false;
    Creature* r = Cast(p, s, Rider);
    if (!r) return;
    Dismounts(r, true); Holds(r, ScytheItem); r->CastSpell(r, ArcaneBurst, true); r->SetControlled(true, UNIT_STATE_ROOT);
    Put(p, s, Ring, RingOfRunes, Snare.x, Snare.y, Snare.z + 0.05f, 0.0f);
    r->SetImmuneToAll(false); r->SetReactState(REACT_DEFENSIVE); r->SetControlled(true, UNIT_STATE_STUNNED); Helper::Home(r);
    Tell(p, r, 0, Does, "Hooves approach. The rider passes between the rocks, and the runes blaze up beneath him.");
    ObjectGuid const mine = p->GetGUID();
    r->m_Events.AddEventAtOffset([r, mine] { if (Player* q = ObjectAccessor::GetPlayer(*r, mine)) { State& t = Of(q); if (t.stage != Fighting) return; Speak(q, t, Orindal, EMOTE_ONESHOT_EXCLAMATION, "Now! Strike!"); if (Creature* o = Cast(q, t, Orindal)) { o->SetImmuneToNPC(false); Against(o, 14); Helper::Engage(o, r); } } }, 1200ms);
    // dazed for a while, then on his feet
    r->m_Events.AddEventAtOffset([r, mine]
    {
        Player* q = ObjectAccessor::GetPlayer(*r, mine);
        if (!q || Of(q).stage != Fighting || !r->IsAlive()) return;
        r->SetControlled(false, UNIT_STATE_STUNNED); Tell(q, r, 0, Says, "You. You were the tree.");
        if (q->IsAlive()) { r->EngageWithTarget(q); r->AI()->AttackStart(q); }
    }, 6500ms);
}
void Calm(Player* p, State& s)
{
    Creature* r = Cast(p, s, Rider);
    if (r) { r->SetControlled(false, UNIT_STATE_STUNNED); r->SetImmuneToAll(true); r->SetReactState(REACT_PASSIVE); r->CombatStop(true); r->GetThreatMgr().ClearAllThreat(); r->SetFaction(35); r->SetStandState(UNIT_STAND_STATE_KNEEL); }
    if (Creature* o = Cast(p, s, Orindal)) { o->CombatStop(true); o->GetThreatMgr().ClearAllThreat(); o->InterruptNonMeleeSpells(false); o->SetFaction(o->GetCreatureTemplate()->faction); o->SetImmuneToNPC(true); o->GetMotionMaster()->Clear(); o->GetMotionMaster()->MoveIdle(); o->SetSheath(SHEATH_STATE_UNARMED); }
    p->CombatStop(true); p->AttackStop();
}
void TheOthersCome(Player* p, State& s)
{
    if (Creature* c = Bring(p, s, RiderB, RiderSeen, NewWayStart)) { c->PlayDirectSound(HorseFarOff, p); Route::Go(c, NewWay, true, [](Creature*) { }, 11.0f); }
    if (Creature* c = Bring(p, s, RiderC, RiderSeen, HisWayStart)) Route::Go(c, HisWayAgain, true, [](Creature*) { }, 10.0f);
}
void HeIsFree(Player* p, State& s) { Take(p, s, Ring); if (Creature* r = Cast(p, s, Rider)) { r->SetStandState(UNIT_STAND_STATE_STAND); r->SetControlled(false, UNIT_STATE_ROOT); r->CastSpell(r, ArcaneBurst, true); Holds(r, ScytheItem); } }
void HeSwingsIt(Player* p, State& s)
{
    Creature* r = Cast(p, s, Rider);
    if (!r) return;
    float const a = 3.31f, x = Snare.x + 4.0f * std::cos(a + 1.1f), y = Snare.y + 4.0f * std::sin(a + 1.1f), z = Floor(p, x, y, Snare.z);
    r->SetFacingTo(r->GetAngle(x, y)); r->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK2HTIGHT); ObjectGuid const mine = p->GetGUID();
    r->m_Events.AddEventAtOffset([r, mine, x, y, z] { if (Player* q = ObjectAccessor::GetPlayer(*r, mine)) { r->CastSpell(r, GreatBurst, true); Put(q, Of(q), Wound, WoundInTheAir, x, y, z + 0.6f, r->GetOrientation() + float(M_PI)); } }, 900ms);
}
void LordCalls(Player* p, State& s) { Bring(p, s, Lord, TheLord, { 0, Snare.x - 8.0f, Snare.y - 1.4f, Snare.z + 6.0f, 0.0f }); }
void TheyAreTaken(Player* p, State& s)
{
    for (uint32 who : { Rider, RiderB, RiderC }) if (Creature* c = Cast(p, s, who)) { c->CastSpell(c, HandOfLight, true); c->m_Events.AddEventAtOffset([c] { c->CastSpell(c, TeleportFlash, true); }, 2600ms); c->DespawnOrUnsummon(3400ms); }
    Remove(p, s.cast[Lord]);
}
void ItCloses(Player* p, State& s) { Take(p, s, Wound); if (Creature* o = Cast(p, s, Orindal)) Walk(o, LastWords.x, LastWords.y, LastWords.z, LastWords.o); }
void LightsInTheTower(Player* p, State& s) { if (Creature* o = Cast(p, s, Orindal)) { o->SetFacingTo(LastWords.o); o->PlayDirectMusic(MusicOfTheTower, p); } }
constexpr Line TheOthers[] = {
    { Rider, Nobody, 500, 0, Does, "Hooves answer from both sides of the road.", TheOthersCome },
    { Orindal, Him, 2000, EMOTE_ONESHOT_EXCLAMATION, Says, "There are more of them! Get away from him, $N!" },
    { Rider, Nobody, 6000, 0, Does, "Two riders break through the ring of runes, and its light goes out. The fallen rider rises with the scythe in his hand.", HeIsFree },
    { Rider, Nobody, 6500, 0, Does, "He swings it once. The air tears open, and the wound does not close. Behind it hangs a red sky full of strange stars.", HeSwingsIt },
    { Orindal, Nobody, 7000, EMOTE_ONESHOT_TALK, Says, "Another world. It truly opens the way..." },
    { Lord, Nobody, 4500, 0, Says, "Enough. Bring it to me.", LordCalls },
    { Orindal, Nobody, 3500, 0, Does, "A pale hand of light reaches across from the tower and closes around the riders. When it fades, they are gone. The tear in the air closes behind them.", TheyAreTaken },
    { Nobody, Nobody, 4000, 0, Does, nullptr, ItCloses },
    { Orindal, Nobody, 7500, 0, Does, "High above, light appears behind the windows of the tower, one floor after another.", LightsInTheTower },
    { Orindal, Him, 6000, EMOTE_ONESHOT_QUESTION, Says, "Do you hear that, $N? Music. Somebody is giving a feast in there." },
    { Orindal, Nobody, 0, EMOTE_ONESHOT_QUESTION, Says, "The master of this tower is dead. So who is receiving his guests?" },
    { Orindal, Nobody, 0, EMOTE_ONESHOT_NO, Says, "These gates are sealed. No power of mine will move them tonight." },
    { Orindal, Him, 0, EMOTE_ONESHOT_TALK, Says, "But one day they will open. I intend to be standing here when they do, and you had better be ready." } };
void ItIsOver(Player* p, State& s) { s.stage = Idle; if (Open(p, GatesOfKarazhan)) p->KilledMonsterCredit(CreditAmbush); }
void AmbushFails(Player* p, State& s) { Stop(p, s); s.tried = true; }

// ---- where Orindal is when nothing is going on
uint32 Mode(Player* p, State& s)
{
    if (p->GetMapId() != 0) return None;
    if (Ready(p, GatesOfKarazhan)) return AtTheEnd;
    if (Open(p, GatesOfKarazhan)) return s.tried ? AtTheAmbush : None;
    if (Open(p, RolandsDoom)) return Follows;
    if (Begun(p, RolandsDoom)) return None;
    if (Done(p, YorgenFarm) || Ready(p, YorgenFarm) || (Open(p, YorgenFarm) && Count(p, YorgenFarm, CreditFarm))) return AtTheCatch;
    return None;
}
void UpdateIdle(Player* p, State& s)
{
    if (s.stage != Idle) return;
    uint32 const mode = Mode(p, s); Creature* o = Cast(p, s, Orindal);
    if (o && !o->IsAlive()) { Remove(p, s.cast[Orindal]); o = nullptr; }
    if (mode == Follows)
    {
        bool const possible = p->IsAlive() && !p->IsInFlight() && !p->IsFlying() && p->GetDistance2d(Mound.x, Mound.y) < 1500.0f;
        if (!possible) { if (o && (!p->IsAlive() || p->IsInFlight() || p->GetDistance(o) > 60.0f)) Remove(p, s.cast[Orindal]); return; }
        if (!o)
        {
            float x, y, z; p->GetClosePoint(x, y, z, p->GetObjectSize(), 3.0f, float(M_PI) * 0.75f);
            o = Bring(p, s, Orindal, OrindalBeside, { 0, x, y, z, p->GetOrientation() });
            if (!o) return;
            o->CastSpell(o, TeleportFlash, true);
        }
        if (o->HasNpcFlag(UNIT_NPC_FLAG_QUESTGIVER)) Giver(p, o, 0);
        if (o->IsImmuneToNPC()) { o->SetImmuneToNPC(false); Against(o, 24); }
        KeepUp(p, o);
        return;
    }
    Place const* const at = mode == AtTheCatch ? &CaughtOrindal : mode == AtTheAmbush ? &AmbushOrindal : mode == AtTheEnd ? &LastWords : nullptr;
    if (!at || !Near(p, *at, 110.0f, 60.0f))
    {
        if (o && (p->GetDistance(o) > 40.0f || !p->IsAlive())) { for (uint32 i = 0; i < CastCount; ++i) Remove(p, s.cast[i]); }
        else if (o && !at) Giver(p, o, 0);
        return;
    }
    if (!o) { o = Bring(p, s, Orindal, OrindalBeside, *at); if (!o) return; }
    if (!o->isMoving() && !s.scene && o->GetExactDist2d(at->x, at->y) > 6.0f) { Halt(o); o->NearTeleportTo(at->x, at->y, at->z, at->o); }
    if (!s.scene) Giver(p, o, mode == AtTheAmbush ? UNIT_NPC_FLAG_GOSSIP : UNIT_NPC_FLAG_QUESTGIVER);
    if (mode == AtTheCatch)
    {
        bool const answered = Ready(p, ManInTheBarn) || Done(p, ManInTheBarn) || Count(p, ManInTheBarn, CreditQuestioned);
        Creature* j = Cast(p, s, Jitters);
        if (!answered && !j) { j = Bring(p, s, Jitters, JittersOurs, Caught); if (j) j->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_COWER); }
        if (j && !answered) { bool const asks = Open(p, ManInTheBarn) && !s.scene; if (asks != j->HasNpcFlag(UNIT_NPC_FLAG_GOSSIP)) Giver(p, j, asks ? UNIT_NPC_FLAG_GOSSIP : 0); }
        if (Open(p, YorgenFarm) && !Count(p, YorgenFarm, CreditCaught) && Near(p, Caught, 20.0f)) HeIsCaught(p, s);
    }
    // the mine is reached: see UpdateMine
}

// ---- what is going on
void UpdateRide(Player* p, State& s)
{
    if (s.stage != Riding && s.stage != Hiding) return;
    Creature* o = Cast(p, s, Orindal); Creature* r = Cast(p, s, Rider);
    if (!o || !r || !p->IsAlive() || !Open(p, YorgenFarm) || p->IsInFlight() || p->GetDistance2d(r) > 330.0f) { RideFails(p, s); return; }
    if (s.stage == Riding && s.led && s.leg == 0)
    {
        // he shows the way down to the road, and waits there
        if (Near(p, Roadside, 9.0f, 15.0f)) { s.led = false; s.warned = s.now; if (s.holds) RideOn(p, s); }
        else return;
    }
    if (s.stage == Riding && s.holds && p->GetDistance(r) < 68.0f) RideOn(p, s);
    if (s.stage == Riding && !s.led)
    {
        KeepUp(p, o, true);
        bool const close = p->GetDistance(r) < 17.0f, first = !s.half && s.now - s.warned > 9000;
        if (first || (close && s.now - s.warned > 15000)) { s.warned = s.now; s.half = true; Speak(p, s, Orindal, 0, "Slower. He must not hear us."); }
    }
    if (s.led && s.leg >= ToTheFarm)
    {
        bool const down = o->GetExactDist2d(Hide.x, Hide.y) < 2.5f;
        if (!down && !o->isMoving()) Walk(o, Hide.x, Hide.y, Hide.z, Hide.o, true);
        if (down && (!s.called || s.now - s.warned > 14000) && !Near(p, Hide, 7.0f)) { s.called = true; s.warned = s.now; Speak(p, s, Orindal, 0, "Here, $N. Down, beside me!"); }
        if (s.stage == Hiding && down && Near(p, Hide, 7.0f) && !p->IsFalling())
        {
            Enter(s, Watching); p->Dismount(); p->CombatStop(true); Root(p, s, true); p->SetFacingToObject(r); o->SetFacingToObject(r); Begin(s, TheFarm, FarmWitnessed);
        }
    }
}
void UpdateFarm(Player* p, State& s)
{
    if (s.stage != Watching && s.stage != Chasing) return;
    if (!p->IsAlive() || !Taken(p, YorgenFarm) || !Near(p, Hide, 260.0f, 120.0f)) { RideFails(p, s); return; }
    if (s.stage != Chasing) return;
    if (Creature* o = Cast(p, s, Orindal)) KeepUp(p, o);
    Creature* j = Cast(p, s, Jitters);
    if (!j) { Stop(p, s); return; }
    if (!s.scene && !Route::Busy(j) && !j->isMoving() && p->GetDistance(j) < 18.0f) HeIsCaught(p, s);
}
void UpdateMine(Player* p, State& s)
{
    if (s.stage == Idle)
    {
        Creature* o = Cast(p, s, Orindal);
        if (!Open(p, RolandsDoom) || !p->IsAlive() || !Near(p, Mound, 6.0f, 5.0f) || p->IsBeingTeleported()) return;
        if (!o && !(o = Bring(p, s, Orindal, OrindalBeside, MineOrindal))) return;
        Enter(s, InTheMine); p->Dismount(); p->CombatStop(true); Shelter(p, s, true); SetApart(p, s, true);
        Halt(o); o->CombatStop(true); o->GetThreatMgr().ClearAllThreat(); o->SetFaction(o->GetCreatureTemplate()->faction); o->SetImmuneToNPC(true); o->Dismount(); Walk(o, MineOrindal.x, MineOrindal.y, MineOrindal.z, MineOrindal.o);
        Put(p, s, Dirt, DirtMound, Mound.x, Mound.y, Mound.z, 0.0f);
        Begin(s, TheMine, ToStonard);
        return;
    }
    if (s.stage == InTheMine && (!p->IsAlive() || !Open(p, RolandsDoom) || !Near(p, Mound, 32.0f, 15.0f))) Stop(p, s);
}
void UpdateArrival(Player* p, State& s)
{
    if (s.stage != Arriving) return;
    if (s.moving)
    {
        if (!Near(p, ArriveHe, 12.0f)) { if (s.now - s.since > 20000) Stop(p, s); return; }
        s.moving = false; s.since = s.now; p->CastSpell(p, TeleportFlash, true);
        if (Creature* o = Bring(p, s, Orindal, OrindalBeside, ArriveOrindal))
        {
            o->CastSpell(o, TeleportFlash, true);
            o->m_Events.AddEventAtOffset([o] { Walk(o, Stonard.x, Stonard.y, Stonard.z, Stonard.o); }, 3000ms);
        }
        return;
    }
    Creature* o = Cast(p, s, Orindal);
    // there he stays: the one who always stands in Stonard takes his place
    if (!o || (s.now - s.since > 4500 && !o->isMoving() && o->GetExactDist2d(Stonard.x, Stonard.y) < 1.2f) || s.now - s.since > 14000 || !Near(p, Stonard, 90.0f, 50.0f)) { Stop(p, s); }
}
void AmbushBegins(Player* p, State& s)
{
    Stop(p, s); Enter(s, Laying); s.moving = true;
    p->Dismount(); p->CombatStop(true); p->TeleportTo(AmbushHe.map, AmbushHe.x, AmbushHe.y, AmbushHe.z, AmbushHe.o);
}
void UpdateAmbush(Player* p, State& s)
{
    if (s.stage < Laying) return;
    if (s.moving)
    {
        if (!Near(p, AmbushHe, 12.0f)) { if (s.now - s.since > 20000) Stop(p, s); return; }
        s.moving = false; p->CastSpell(p, TeleportFlash, true); Shelter(p, s, true);
        if (Creature* o = Bring(p, s, Orindal, OrindalBeside, AmbushOrindal)) { o->CastSpell(o, TeleportFlash, true); Begin(s, TheSnare, HeComes); } else Stop(p, s);
        return;
    }
    Creature* r = Cast(p, s, Rider); Creature* o = Cast(p, s, Orindal);
    if (!p->IsAlive() || !o || !Taken(p, GatesOfKarazhan) || !Near(p, Snare, s.stage == Freeing ? 90.0f : 60.0f, 40.0f)) { AmbushFails(p, s); return; }
    if (s.stage == Coming && s.there) { Shelter(p, s, false); TheSnareCloses(p, s); return; }
    if (s.stage == Coming && s.now - s.since > 30000) { AmbushFails(p, s); return; }
    if (s.stage != Fighting) return;
    if (!r) { AmbushFails(p, s); return; }
    if (!s.half && r->GetHealthPct() < 55.0f) { s.half = true; Speak(p, s, Orindal, EMOTE_ONESHOT_NONE, "The snare is holding! Do not let him rise!"); }
    if (r->GetHealthPct() <= 14.0f) { Enter(s, Freeing); Calm(p, s); Shelter(p, s, true); Begin(s, TheOthers, [](Player* q, State& t) { Shelter(q, t, false); ItIsOver(q, t); }); return; }
    if (!r->GetVictim() && s.now - s.since > 8000) { r->EngageWithTarget(p); r->AI()->AttackStart(p); }
    if (!o->GetVictim() && s.now - s.since > 2000) { if (o->IsImmuneToNPC()) o->SetImmuneToNPC(false); Helper::Engage(o, r); }
}

constexpr uint32 Watched[] = { RidersInBlack, YorgenFarm, ManInTheBarn, RolandsDoom, GatesOfKarazhan };
void UpdateQuests(Player* p, State& s)
{
    for (std::size_t i = 0; i < std::size(Watched); ++i)
    {
        bool const taken = Taken(p, Watched[i]);
        if (taken && !s.took[i] && !s.fresh)
        {
            if (Watched[i] == RidersInBlack) Remember(p, KeptTracks, 0);
            if (Watched[i] == YorgenFarm && s.stage == Idle && Near(p, Haunt, 25.0f)) RideBegins(p, s);
            if (Watched[i] == GatesOfKarazhan) s.tried = false;
        }
        s.took[i] = taken;
    }
    // he leaves Stonard behind the player's back, not before his eyes
    if (!Begun(p, RidersInBlack)) s.left = false;
    else if (!s.left) { Creature* c = Spawned(p, SpawnOrindalStonard); if (s.fresh || !c || p->GetDistance(c) > 35.0f) s.left = true; }
}
void UpdateSight(Player* p)
{
    for (uint32 g : { uint32(SpawnOrindalStonard), uint32(SpawnOrindalHaunt) })
        if (Creature* c = Spawned(p, g)) if (p->IsWithinDist(c, 120.0f) && p->HaveAtClient(c) != p->CanSeeOrDetect(c, false, true)) p->UpdateVisibilityOf(c);
    for (uint32 g : { 9700030u, 9700031u }) if (Creature* c = Spawned(p, g)) if (p->IsWithinDist(c, 120.0f) && p->HaveAtClient(c) != p->CanSeeOrDetect(c, false, true)) p->UpdateVisibilityOf(c);
}
class cots_scythe_player : public PlayerScript
{
public:
    cots_scythe_player() : PlayerScript("cots_scythe_player", { PLAYERHOOK_ON_UPDATE, PLAYERHOOK_ON_BEFORE_LOGOUT, PLAYERHOOK_ON_BEFORE_TELEPORT }) { }
    void OnPlayerUpdate(Player* p, uint32 diff) override
    {
        if (!p->IsInWorld() || p->GetTeamId(true) != TEAM_HORDE || p->IsBeingTeleported()) return;
        State& s = Of(p);
        s.now += diff; s.timer += diff;
        if (s.timer < Tick) return;
        s.timer = std::min<uint32>(s.timer - Tick, Tick);
        // another module may have written his phase anew
        if (s.apart && (p->GetPhaseMask() & (OwnPhase | 1u)) != OwnPhase) { uint32 const want = (p->GetPhaseMask() & ~1u) | OwnPhase; p->SetPhaseMask(want, true); for (ObjectGuid const& g : s.cast) if (Creature* c = Find(p, g)) c->SetPhaseMask(want, true); }
        UpdateQuests(p, s);
        if (p->GetMapId() == 0)
        {
            UpdateRide(p, s); UpdateFarm(p, s); UpdateMine(p, s); UpdateArrival(p, s); UpdateAmbush(p, s); UpdateIdle(p, s);
            RunScene(p, s);
            UpdateSight(p);
        }
        s.fresh = false;
    }
    void OnPlayerBeforeLogout(Player* p) override { State& s = Of(p); Stop(p, s); s.fresh = true; }
    bool OnPlayerBeforeTeleport(Player* p, uint32 map, float x, float y, float, float, uint32, Unit*) override
    {
        State& s = Of(p);
        if (s.moving) return true;
        if (p->GetMapId() != map || p->GetDistance2d(x, y) > 120.0f) Stop(p, s);      // a short step (a blink, a door) ends nothing
        return true;
    }
};

// ---- 176: four places, each of them counts once
class cots_tracks : public GameObjectScript
{
public:
    cots_tracks() : GameObjectScript("cots_tracks") { }
    bool OnGossipHello(Player* p, GameObject* g) override
    {
        if (!Open(p, RidersInBlack)) return true;
        uint32 const seen = Remembered(p, KeptTracks);
        for (uint32 n = 0; n < 4; ++n)
            if (g->GetExactDist2d(Tracks[n].x, Tracks[n].y) < 5.0f)
            {
                if (seen & (1u << n)) { Show(p, "You have already examined these."); return true; }
                Remember(p, KeptTracks, seen | (1u << n)); p->HandleEmoteCommand(EMOTE_ONESHOT_KNEEL); Show(p, TrackLines[n]); p->KilledMonsterCredit(CreditTracks);
                return true;
            }
        return true;
    }
};

// ---- the riders on the roads: there and back, for everybody. They pay no heed to anyone but players
struct Patrol : public ScriptedAI
{
    Patrol(Creature* c) : ScriptedAI(c) { }
    uint32 cleave = 0, terror = 0, ears = 0; std::map<ObjectGuid, uint32> heard; uint32 clock = 0;
    // whoever is living through one of the scenes doesn't meet him
    bool CanBeSeen(Player const* p) override { return SeenScythe(p, DarkRider); }
    bool CanAIAttack(Unit const* u) const override { Player const* p = u ? u->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr; return !p || SeenScythe(p, DarkRider); }
    void Reset() override { cleave = 5000; terror = 11000; me->SetNoCallAssistance(true); me->SetSheath(SHEATH_STATE_MELEE); }
    void JustEngagedWith(Unit* who) override { me->PlayDistanceSound(HorseSnorts); if (Player* p = who->ToPlayer()) Tell(p, me, 0, Says, "The Scythe of Elune. Where is it?"); }
    void KilledUnit(Unit* who) override { if (Player* p = who->ToPlayer()) Tell(p, me, 0, Says, "The lord has judged."); }
    void UpdateAI(uint32 diff) override
    {
        clock += diff;
        if (!UpdateVictim())
        {
            // one hears him before one sees him
            if (ears > diff) { ears -= diff; return; }
            ears = 1000;
            for (auto const& ref : me->GetMap()->GetPlayers())
                if (Player* p = ref.GetSource()) if (p->IsAlive() && p->InSamePhase(me) && SeenScythe(p, DarkRider) && me->GetDistance(p) < 95.0f && (!heard.count(p->GetGUID()) || clock - heard[p->GetGUID()] > 60000)) { heard[p->GetGUID()] = clock; me->PlayDirectSound(HorseFarOff, p); }
            if (heard.size() > 60) heard.clear();
            return;
        }
        if (me->HasUnitState(UNIT_STATE_CASTING)) return;
        cleave = cleave > diff ? cleave - diff : 0; terror = terror > diff ? terror - diff : 0;
        if (!terror) { terror = 24000; DoCastSelf(19134, true); return; }
        if (!cleave && me->IsWithinMeleeRange(me->GetVictim())) { cleave = 8000; DoCastVictim(15284); return; }
        DoMeleeAttackIfReady();
    }
};
class cots_dark_rider : public CreatureScript { public: cots_dark_rider() : CreatureScript("cots_dark_rider") { } CreatureAI* GetAI(Creature* c) const override { return new Patrol(c); } };

// ---- the one in the snare: he can't leave the ring, and he can't fall in it
struct Snared : public ScriptedAI
{
    Snared(Creature* c) : ScriptedAI(c) { me->SetReactState(REACT_PASSIVE); }
    uint32 bolt = 2500;
    void MoveInLineOfSight(Unit*) override { }
    void EnterEvadeMode(EvadeReason) override { }
    void AttackStart(Unit* who) override { if (who && !me->IsImmuneToPC() && !me->HasUnitState(UNIT_STATE_STUNNED)) me->Attack(who, true); }
    void DamageTaken(Unit*, uint32& damage, DamageEffectType, SpellSchoolMask) override
    {
        uint32 const floor = me->CountPctFromMaxHealth(12);
        damage = me->GetHealth() <= floor ? 0 : std::min(damage, me->GetHealth() - floor);
    }
    void UpdateAI(uint32 diff) override
    {
        if (me->IsImmuneToPC() || me->HasUnitState(UNIT_STATE_STUNNED)) return;
        Unit* v = me->GetVictim();
        if (Player* p = Helper::Master(me)) if (v != p && p->IsAlive()) { me->Attack(p, true); v = p; }      // it is the player he wants
        if (!v || !v->IsAlive() || me->HasUnitState(UNIT_STATE_CASTING)) return;
        bolt = bolt > diff ? bolt - diff : 0;
        if (!me->HasInArc(2.4f, v)) me->SetFacingToObject(v);
        if (me->IsWithinMeleeRange(v)) { DoMeleeAttackIfReady(); return; }
        if (!bolt) { bolt = 4200; DoCast(v, 20825); }
    }
};
class cots_snared : public CreatureScript { public: cots_snared() : CreatureScript("cots_snared") { } CreatureAI* GetAI(Creature* c) const override { return new Snared(c); } };
}

// ---- who stands where, for whom
bool Cots::SeenScythe(Player const* seer, uint32 entry)
{
    if (entry == DarkRider) { Player* p = const_cast<Player*>(seer); return p->IsGameMaster() || p->GetTeamId(true) != TEAM_HORDE || Of(p).stage == Idle; }
    if (entry != OrindalStonard && entry != OrindalHaunt) return true;
    Player* p = const_cast<Player*>(seer);
    if (p->IsGameMaster()) return true;
    if (p->GetTeamId(true) != TEAM_HORDE) return entry == OrindalStonard;
    State& s = Of(p);
    if (entry == OrindalHaunt) return s.stage == Idle && (Taken(p, RidersInBlack) || (Done(p, RidersInBlack) && !Ready(p, YorgenFarm) && !Done(p, YorgenFarm) && !Count(p, YorgenFarm, CreditFarm)));
    if (!Begun(p, RidersInBlack)) return true;
    if (Taken(p, RidersInBlack) || !Done(p, RidersInBlack)) return !s.left;
    if (!Done(p, RolandsDoom)) return Ready(p, RolandsDoom) && s.stage != Arriving;
    if (Ready(p, GatesOfKarazhan)) return false;
    return s.stage < Laying && !s.cast[Orindal];
}
bool Cots::ClickScythe(Player* p, Creature* c)
{
    uint32 const e = c->GetEntry(); State& s = Of(p);
    if (e < OrindalStonard || e > JittersOurs) return false;
    if (e == JittersOurs)
    {
        if (!Open(p, ManInTheBarn) || s.scene || c->GetGUID() != s.cast[Jitters]) return true;
        ClearGossipMenuFor(p); AddGossipItemFor(p, GOSSIP_ICON_CHAT, "Nobody is going to hurt you. Where is the scythe?", GOSSIP_SENDER_MAIN, 9700178); SendGossipMenuFor(p, TextJitters, c);
        return true;
    }
    bool const ride = e == OrindalHaunt && Open(p, YorgenFarm) && s.stage == Idle, ambush = (e == OrindalStonard || e == OrindalBeside) && Open(p, GatesOfKarazhan) && s.stage == Idle && !s.scene;
    if (!ride && !ambush) return false;
    ClearGossipMenuFor(p); AddGossipItemFor(p, GOSSIP_ICON_CHAT, "I am ready.", GOSSIP_SENDER_MAIN, ride ? 9700177 : 9700180);
    if (c->IsQuestGiver()) p->PrepareQuestMenu(c->GetGUID());
    SendGossipMenuFor(p, ride ? TextHaunt : TextStonard, c);
    return true;
}
bool Cots::SelectScythe(Player* p, Creature* c, uint32 action)
{
    if (action != 9700177 && action != 9700178 && action != 9700180) return false;
    CloseGossipMenuFor(p); State& s = Of(p);
    if (!p->IsAlive() || p->IsInCombat() || s.stage != Idle || s.scene) return true;
    if (action == 9700177 && c->GetEntry() == OrindalHaunt && Open(p, YorgenFarm)) RideBegins(p, s);
    if (action == 9700178 && c->GetGUID() == s.cast[Jitters] && Open(p, ManInTheBarn)) { c->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP); Begin(s, TheQuestion, Answered); }
    if (action == 9700180 && (c->GetEntry() == OrindalStonard || c->GetEntry() == OrindalBeside) && Open(p, GatesOfKarazhan))
    {
        c->SetFacingToObject(p); c->HandleEmoteCommand(EMOTE_ONESHOT_SPELL_CAST); p->CastSpell(p, TeleportFlash, true);
        p->m_Events.AddEventAtOffset([p] { if (p->IsInWorld() && p->IsAlive() && !p->IsBeingTeleported() && Open(p, GatesOfKarazhan) && Of(p).stage == Idle) AmbushBegins(p, Of(p)); }, 1200ms);
    }
    return true;
}
void AddSC_cots_scythe() { new cots_scythe_player(); new cots_tracks(); new cots_dark_rider(); new cots_snared(); }
