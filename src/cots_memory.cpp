// Children of the Sun: the fall of Eldarath, for one player at a time. The barrier, the streets, the temple, the deep.
// Everybody in it is a real creature with real health; the soldiers have less of it than the Legion, and nobody but the player is
// kept from dying. The player is struck down instead of killed, so that there is no corpse to run to.
#include "cots_azshara.h"
#include "cots_common.h"
#include "cots_memory_objects.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuras.h"
#include "TemporarySummon.h"
#include "UnitScript.h"
#include <cstring>

namespace
{
using namespace Cots;
using Way = std::vector<Position>;
constexpr uint32 Tick = 500;
// spells and sounds: Blizzard's own, none of them does any damage except the arrow
constexpr uint32 GhostVisual = 22650, Drowned = 58806, FeignDeath = 65985, Breathing = 11789, TeleportFlash = 41232, Quake = 33271, Burst = 46225, Shoot = 6660;
constexpr uint32 SoundHorn = 7054, SoundGlass = 12334, SoundTide = 15068, SoundRoar = 14828, SoundTremor = 12549, WhiteLight = 9700155;
constexpr uint32 Beam = 38015, Circle = 54111, Outburst = 35426, GreatOutburst = 63660, LegionFlash = 60427;      // the light from a wizard's hand, the ring of runes at the feet, arcane explosions, the Legion's way of appearing
constexpr uint32 ZoneLight = 247, GhostSky = 1813;     // Azshara's own light, and the dark blue sky over Icecrown Citadel
constexpr float DomeX = 3546.219f, DomeY = -5237.959f, DomeZ = 90.428f, Inside = 141.0f;
constexpr Place Deep{ 1, 3613.5688f, -6318.819f, -31.894234f, 2.253705f }, PrinceAt{ 1, 3598.2976f, -6295.094f, -34.848835f, 5.250002f };
constexpr Place Square{ 1, 3546.0f, -5184.5f, 81.05f, 1.57f }, HallMiddle{ 1, 3546.2f, -5338.0f, 105.75f, 1.57f }, Threshold{ 1, 3546.9521f, -5317.8813f, 107.99f, 4.74f };
constexpr Place Rocks{ 1, 3546.6597f, -5299.254f, 109.83618f, 4.739486f }, PortalAt{ 1, 3551.4988f, -5397.3604f, 108.33963f, 1.621432f }, MarkriTemple{ 1, 3552.895f, -5387.352f, 106.10122f, 4.7041173f };
constexpr Place YsendraSquare{ 1, 3545.4802f, -5205.982f, 83.30173f, 1.5546991f }, YsendraTemple{ 1, 3546.496f, -5329.855f, 106.008575f, 1.5586236f };
constexpr Place HeraldAt{ 1, 3398.201f, -5250.098f, 85.221f, 0.28f }, SaelhaiAt{ 1, 3410.841f, -5245.074f, 85.338f, 3.66f };
constexpr Place LateReaver{ 1, 3390.875f, -5256.705f, 86.333f, 0.12f };
constexpr Place Archers[] = { { 1, 3539.8438f, -5325.823f, 106.90902f, 1.5743315f }, { 1, 3550.8242f, -5325.7847f, 106.431f, 1.5743315f } };
enum Roads : uint8 { North, South, West, RoadCount };
constexpr Place Breach[RoadCount] = { { 1, 3683.499f, -5186.299f, 80.202f, 2.4f }, { 1, 3402.813f, -5252.922f, 86.394f, 0.6f }, { 1, 3513.92f, -5096.211f, 82.357f, 5.1f } };
Way const Road[RoadCount] = {
    { { 3636.668f, -5156.653f, 79.89f }, { 3605.838f, -5149.391f, 80.32f }, { 3575.022f, -5145.991f, 81.11f }, { 3563.871f, -5165.901f, 81.0f }, { 3548.076f, -5182.693f, 81.01f } },
    { { 3414.643f, -5244.806f, 85.38f }, { 3438.053f, -5224.816f, 82.81f }, { 3460.534f, -5207.206f, 82.71f }, { 3482.125f, -5191.148f, 82.19f }, { 3497.306f, -5179.374f, 83.24f }, { 3516.665f, -5165.102f, 81.16f }, { 3544.443f, -5181.847f, 81.01f } },
    { { 3522.096f, -5104.192f, 82.61f }, { 3528.518f, -5119.058f, 81.62f }, { 3519.473f, -5141.071f, 81.41f }, { 3520.61f, -5162.686f, 81.2f }, { 3544.013f, -5184.326f, 81.05f } } };
Way const Up = { { 3546.522f, -5186.93f, 81.12f }, { 3546.652f, -5209.231f, 83.94f }, { 3545.694f, -5231.996f, 88.78f }, { 3545.835f, -5246.395f, 93.94f }, { 3545.959f, -5259.134f, 99.45f }, { 3546.11f, -5274.505f, 105.45f }, { 3546.188f, -5282.499f, 107.83f },
    { 3546.245f, -5288.337f, 109.93f }, { 3546.574f, -5305.035f, 109.5f }, { 3546.648f, -5307.554f, 109.38f }, { 3546.952f, -5317.881f, 107.99f }, { 3545.348f, -5325.984f, 106.32f }, { 3546.184f, -5334.05f, 105.74f } };
Way const LeftWay = { { 3535.4194f, -5376.5938f, 105.82f }, { 3539.2253f, -5381.249f, 105.91f }, { 3549.5469f, -5380.547f, 105.63f }, { 3550.3164f, -5389.333f, 106.6f }, { 3551.4988f, -5397.0f, 108.34f } };
Way const RightWay = { { 3561.507f, -5376.656f, 105.77f }, { 3559.4734f, -5381.0234f, 105.77f }, { 3554.7126f, -5383.651f, 105.77f }, { 3554.4482f, -5391.486f, 107.11f }, { 3551.4988f, -5397.0f, 108.34f } };
// where people cower: the first seven are the author's, the others crouch beside them
constexpr Place Corners[] = { { 1, 3534.0413f, -5373.4575f, 105.82f, 1.33f }, { 1, 3532.9177f, -5383.6406f, 105.87f, 1.31f }, { 1, 3544.816f, -5378.9478f, 105.82f, 1.45f }, { 1, 3558.2249f, -5380.484f, 105.77f, 1.67f }, { 1, 3559.9805f, -5371.2056f, 105.77f, 1.5f }, { 1, 3563.0664f, -5380.1997f, 105.77f, 1.29f }, { 1, 3540.8062f, -5385.2344f, 105.93f, 1.48f },
    { 1, 3535.9f, -5372.0f, 105.82f, 1.6f }, { 1, 3532.6f, -5375.6f, 105.82f, 1.2f }, { 1, 3534.9f, -5385.1f, 105.87f, 1.5f }, { 1, 3532.4f, -5380.9f, 105.85f, 1.0f }, { 1, 3543.0f, -5377.6f, 105.82f, 1.3f }, { 1, 3546.4f, -5377.4f, 105.82f, 1.7f }, { 1, 3560.4f, -5382.0f, 105.77f, 1.8f }, { 1, 3556.6f, -5378.9f, 105.77f, 1.5f }, { 1, 3562.0f, -5372.9f, 105.77f, 1.9f }, { 1, 3558.1f, -5369.9f, 105.77f, 1.4f }, { 1, 3564.4f, -5378.1f, 105.77f, 1.6f }, { 1, 3539.0f, -5383.8f, 105.92f, 1.3f } };
constexpr uint32 Nineteen = std::size(Corners); static_assert(Nineteen == 19);
struct Spot { float x, y, o; };
// the garrison inside the barrier: around their captain, at the mouths of the three roads, further out in the streets, and two with each wizard
constexpr Spot Garrison[] = {
    { 3539.0f, -5203.0f, 1.55f }, { 3542.0f, -5202.5f, 1.55f }, { 3552.0f, -5203.0f, 1.55f }, { 3540.5f, -5208.5f, 1.55f }, { 3550.5f, -5208.5f, 1.55f },
    { 3570.0f, -5152.0f, 0.6f }, { 3576.0f, -5148.0f, 0.2f }, { 3568.0f, -5158.0f, 0.8f }, { 3579.0f, -5146.0f, 0.1f },
    { 3510.0f, -5168.0f, 3.8f }, { 3508.0f, -5172.0f, 3.8f }, { 3505.0f, -5175.0f, 3.8f }, { 3514.0f, -5166.0f, 3.8f },
    { 3517.0f, -5137.0f, 1.5f }, { 3525.0f, -5133.0f, 1.4f }, { 3522.0f, -5141.0f, 1.5f },
    { 3607.0f, -5151.0f, 6.1f }, { 3484.0f, -5189.0f, 3.8f },
    { 3540.4f, -5143.8f, 1.6f }, { 3547.4f, -5143.8f, 1.6f }, { 3643.2f, -5289.7f, 5.9f }, { 3639.5f, -5297.8f, 5.9f }, { 3460.2f, -5296.8f, 3.6f }, { 3456.3f, -5288.8f, 3.6f } };      // before the gazebos. The two with Sael'hai are Ilyssa and Veredra
constexpr Place Infernals[] = { { 1, 3420.439f, -5155.455f, 81.873f, 0 }, { 1, 3478.128f, -5104.227f, 83.998f, 0 }, { 1, 3598.811f, -5096.879f, 84.358f, 0 }, { 1, 3619.594f, -5108.158f, 85.927f, 0 }, { 1, 3668.962f, -5152.891f, 82.811f, 0 }, { 1, 3693.409f, -5270.107f, 86.965f, 0 } };
constexpr uint8 InfernalRoad[] = { South, West, North, North, North, North };
constexpr Place Reavers[] = { { 1, 3509.375f, -5081.295f, 81.566f, 0 }, { 1, 3704.443f, -5233.922f, 85.668f, 0 } };
constexpr uint8 ReaverRoad[] = { West, North };

enum Stage : uint8 { Nothing, Words, Barrier, Horn, Betrayal, Streets, Retreat, Temple, Last, Fallen, Sinking, InTheDeep, Rising };
enum Kind : uint8 { Soldier, Archer, Captain, Wizard, Folk, Demon, Reaver, Herald };
enum Mode : uint8 { Stands, Beats, Marches, Climbs, Cowers, Escapes, Halts, Acts, Returns };      // Acts: a scene moves him. Returns: the captain runs back to the square
struct Soul { ObjectGuid guid; Kind kind; Mode mode; uint8 road; int8 lane; bool outside; bool counted; Position post; uint32 wait; uint32 number; };
struct Dream;
// who speaks, to whom he turns, how long after the line before it (0: as long as that one takes to read), gesture, loud or not, the words, what happens with them
struct Line { uint32 who, to, wait, emote; bool yell; char const* text; void (*also)(Player*, Dream&) = nullptr; };
struct Dream : DataMap::Base
{
    uint32 timer = 0; Stage stage = Nothing; uint32 in = 0;           // how long the stage has lasted
    std::vector<Soul> souls;
    std::vector<ObjectGuid> things;                                    // objects
    ObjectGuid dome, rocks, portal, ysendra, prince, pillar, light, ilyssa, veredra, apprentice;
    std::vector<ObjectGuid> marks, riders, attackers;                 // where the light of the wizards goes; the herald's two; the four demons they strike down
    std::array<bool, 4> lit{};
    ObjectGuid guide; char const* news = nullptr; uint32 newsEmote = 0, guideStep = 0, guideWait = 0; Position guideTo;      // somebody of the garrison who comes to tell him where he is needed
    uint32 flicker = 0, show = 0; bool square = false;
    std::array<ObjectGuid, 4> wizards{}, voices{};                    // Beth'Amara, Jin'yael, Markri, Sael'hai
    uint32 spoken = 0, outside = 1; bool mine = false;
    uint32 people = 0, wave = 0, turn = 0, next = 0, told = 0, soldiers = 0, relief = 0;
    uint32 saved = 0, called = 0; bool closed = false, burst = false, opened = false; uint32 step = 0, since = 0;
    float fury = 1.0f;                                                // how hard the Legion strikes the elves
    bool struck = false; uint32 pulled = 0, down = 0;                             // the player has been struck down; how long he still lies there
    Position good;
    Line const* scene = nullptr; std::size_t lines = 0, at = 0; uint32 wait = 0; void (*after)(Player*, Dream&) = nullptr;
};
Dream& Of(Player* p) { return *p->CustomData.GetDefault<Dream>("children_dream"); }
uint32 Count(Player* p, uint32 credit) { return p->GetReqKillOrCastCurrentCount(FallOfEldarath, int32(credit)); }
void Credit(Player* p, uint32 credit, uint32 most) { if (Open(p, FallOfEldarath) && Count(p, credit) < most) p->KilledMonsterCredit(credit); }
void Go(Dream& d, Stage s) { d.stage = s; d.in = 0; d.step = 0; d.since = 0; }
bool Early(Stage s) { return s >= Barrier && s <= Betrayal; }

// ---- who they are
struct Fighter : public Cots::Helper::Brawler
{
    Fighter(Creature* c) : Brawler(c), archer(c->GetEntry() == EldarathArcher) { }
    bool const archer; uint32 shot = 800, look = 1000;
    Dream* In() { Player* p = Cots::Helper::Master(me); return p ? &Of(p) : nullptr; }
    void AttackStart(Unit* who) override
    {
        if (!archer) { Brawler::AttackStart(who); return; }
        Cots::Helper::Home(me);
        if (who && me->Attack(who, true)) me->GetMotionMaster()->MoveChase(who, 18.0f);
    }
    void DamageTaken(Unit* by, uint32& damage, DamageEffectType, SpellSchoolMask) override
    {
        Dream* d = In();
        if (!d || me->GetEntry() >= DreamFelguard) return;
        if (by && by->IsCreature() && by->GetEntry() >= DreamFelguard) damage = uint32(float(damage) * d->fury);
        // the captain is needed in the temple: she leaves the streets when they are lost, and dies at the end like everybody else
        if (me->GetEntry() == Ysendra && d->stage < Last) damage = std::min(damage, me->GetHealth() - 1);
    }
    void UpdateAI(uint32 diff) override
    {
        if (me->IsInCombat() || me->GetVictim()) Cots::Helper::Home(me);
        if (!Keep()) return;
        if (look > diff) look -= diff; else { look = 1000; if (me->GetEntry() >= DreamFelguard) Choose(); }
        shot = shot > diff ? shot - diff : 0;
        Unit* v = me->GetVictim();
        if (!v) return;
        if (!archer || me->IsWithinMeleeRange(v)) { Strike(diff); return; }
        if (shot || me->HasUnitState(UNIT_STATE_CASTING | UNIT_STATE_LOST_CONTROL) || me->GetDistance(v) > 28.0f || !me->IsWithinLOSInMap(v)) return;
        me->SetFacingToObject(v); me->SetSheath(SHEATH_STATE_RANGED); me->CastSpell(v, Shoot, false); shot = 2300;
    }
};
class cots_dream : public CreatureScript
{
public:
    cots_dream() : CreatureScript("cots_dream") { }
    bool OnGossipHello(Player* p, Creature* c) override { return ClickDream(p, c); }
    CreatureAI* GetAI(Creature* c) const override { return new Fighter(c); }
};

// ---- small tools
void Sky(Player* p, uint32 light, uint32 fade) { WorldPacket data(SMSG_OVERRIDE_LIGHT, 4 + 4 + 4); data << uint32(ZoneLight) << uint32(light) << uint32(fade); p->SendDirectMessage(&data); }
void Sound(Player* p, uint32 id) { p->PlayDirectSound(id, p); }
void Shake(Player* p) { p->CastSpell(p, Quake, true); }
float Ground(Player* p, float x, float y, float z, float up = 6.0f)
{
    float const g = p->GetMap()->GetHeight(p->GetPhaseMask(), x, y, z + up, true, up + 14.0f);
    return std::isfinite(g) && std::abs(g - z) < 14.0f ? g : z;
}
float ToDome(float x, float y) { return std::atan2(DomeY - y, DomeX - x); }
void Yell(Player* p, Creature* c, uint32 emote, char const* text)
{
    WorldPacket data; ChatHandler::BuildChatPacket(data, CHAT_MSG_MONSTER_YELL, LANG_UNIVERSAL, c, p, text); p->SendDirectMessage(&data);
    if (emote && !c->GetVictim()) c->HandleEmoteCommand(emote);
}
GameObject* Put(Player* p, Dream& d, uint32 entry, float x, float y, float z, float o, bool far = false)
{
    GameObject* g = p->SummonGameObject(entry, x, y, z, o, 0.0f, 0.0f, std::sin(o / 2), std::cos(o / 2), 3600, false);
    if (!g) return nullptr;
    if (far) g->SetVisibilityDistanceOverride(VisibilityDistanceType::Gigantic);
    d.things.push_back(g->GetGUID());
    return g;
}
GameObject* Thing(Player* p, ObjectGuid const& g) { return g && p->IsInWorld() ? ObjectAccessor::GetGameObject(*p, g) : nullptr; }
void Take(Player* p, ObjectGuid& g) { if (GameObject* o = Thing(p, g)) o->Delete(); g.Clear(); }
Creature* Raise(Player* p, uint32 entry, float x, float y, float z, float o)
{
    Creature* c = p->SummonCreature(entry, x, y, z, o, TEMPSUMMON_MANUAL_DESPAWN, 0, nullptr, true);
    if (!c) return nullptr;
    c->setActive(true); Cots::Helper::Look(c);
    c->SetVisibilityDistanceOverride(entry == DreamReaver || entry == DreamHerald ? VisibilityDistanceType::Gigantic : VisibilityDistanceType::Large);
    c->AddAura(GhostVisual, c);
    if (entry < DreamFelguard) Against(c, 14);
    return c;
}
Soul* Add(Player* p, Dream& d, Kind kind, uint32 entry, float x, float y, float z, float o, Mode mode, uint8 road = North, int8 lane = 0, bool outside = false)
{
    Creature* c = Raise(p, entry, x, y, Ground(p, x, y, z), o);
    if (!c) return nullptr;
    if (kind == Archer) c->SetSheath(SHEATH_STATE_RANGED);
    else if (kind == Folk || kind == Wizard) { c->SetSheath(SHEATH_STATE_UNARMED); c->SetReactState(REACT_PASSIVE); }
    else c->SetSheath(SHEATH_STATE_MELEE);
    if (kind == Soldier || kind == Archer || kind == Captain) c->SetUInt32Value(UNIT_NPC_EMOTESTATE, kind == Archer ? EMOTE_STATE_READY_BOW : EMOTE_STATE_READY1H);
    if (mode == Cowers) c->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_COWER);
    d.souls.push_back({ c->GetGUID(), kind, mode, road, lane, outside, false, c->GetPosition(), urand(0, 2200), d.turn++ });
    return &d.souls.back();
}
uint32 Citizen() { return urand(0, 1) ? CitizenMale : CitizenFemale; }
uint32 AnyDemon(bool strong) { uint32 const r = urand(0, 9); return r < 5 ? DreamFelguard : r < 8 || !strong ? DreamInfernal : DreamDoomguard; }
void Dismiss(Player* p, Soul& s) { Remove(p, s.guid); }

// ---- walking the author's ways, at most three side by side
Position Beside(Way const& w, std::size_t i, int8 lane)
{
    Position const& a = w[i ? i - 1 : 0]; Position const& b = w[i ? i : 1];
    float const o = std::atan2(b.GetPositionY() - a.GetPositionY(), b.GetPositionX() - a.GetPositionX());
    return { w[i].GetPositionX() - 1.7f * lane * std::sin(o), w[i].GetPositionY() + 1.7f * lane * std::cos(o), w[i].GetPositionZ(), o };
}
// true once he is at the end of it
bool Along(Creature* c, Way const& w, int8 lane, float speed = 0.0f)
{
    std::size_t best = 0; float near = 1e9f;
    for (std::size_t i = 0; i < w.size(); ++i) { float const f = c->GetExactDist(w[i].GetPositionX(), w[i].GetPositionY(), w[i].GetPositionZ()); if (f < near) { near = f; best = i; } }
    if (best + 1 == w.size() && near < 4.0f) return true;
    if (!c->movespline->Finalized()) return false;
    // already past the nearest point?
    if (best + 1 < w.size())
    {
        float const leg = std::hypot(w[best + 1].GetPositionX() - w[best].GetPositionX(), w[best + 1].GetPositionY() - w[best].GetPositionY());
        if (near < 2.5f || c->GetExactDist2d(w[best + 1].GetPositionX(), w[best + 1].GetPositionY()) < leg) ++best;
    }
    if (near > 16.0f)      // off the road: he finds his own way to it
    {
        Position const q = Beside(w, best, lane); c->SetWalk(false);
        c->GetMotionMaster()->Clear(); c->GetMotionMaster()->MovePoint(0, q.GetPositionX(), q.GetPositionY(), q.GetPositionZ(), FORCED_MOVEMENT_RUN, 0.0f, 0.0f, true, true);
        return false;
    }
    Way rest; for (std::size_t i = best; i < w.size(); ++i) rest.push_back(Beside(w, i, lane));
    Cots::Route::Go(c, rest, true, [](Creature*) { }, speed);
    return false;
}
void Home(Creature* c, Position const& post)
{
    if (!c->movespline->Finalized() || c->GetExactDist2d(&post) < 2.5f) return;
    c->SetWalk(false); c->GetMotionMaster()->Clear(); c->GetMotionMaster()->MovePoint(0, post.GetPositionX(), post.GetPositionY(), post.GetPositionZ(), FORCED_MOVEMENT_RUN, 0.0f, post.GetOrientation(), true, true);
}

// ---- lines
enum Speakers : uint32 { BethAmara, JinYael, MarkRi, SaelHai, TheCaptain = 100, TheHerald, ThePrince, TheIlyssa, TheVeredra, TheRider, TheApprentice, ThePlayer, OldVoice /* to +3 */ = 120, Nobody = 1000 };
Creature* HeraldOf(Player* p, Dream& d) { for (Soul& s : d.souls) if (s.kind == Herald) return Find(p, s.guid); return nullptr; }
Creature* Who(Player* p, Dream& d, uint32 who)
{
    if (who < 4) return Find(p, d.wizards[who]);
    if (who == TheCaptain) return Find(p, d.ysendra);
    if (who == TheHerald) return HeraldOf(p, d);
    if (who == ThePrince) return Find(p, d.prince);
    if (who == TheIlyssa) return Find(p, d.ilyssa);
    if (who == TheVeredra) return Find(p, d.veredra);
    if (who == TheRider) return d.riders.empty() ? nullptr : Find(p, d.riders[0]);
    if (who == TheApprentice) return Find(p, d.apprentice);
    if (who >= OldVoice && who < OldVoice + 4) return Find(p, d.voices[who - OldVoice]);
    return nullptr;
}
// ---- the light that leaves a wizard's hand. The client shows it for as long as these two fields say so, with the gesture that belongs to it
bool Channels(Creature* c) { return c->GetUInt32Value(UNIT_CHANNEL_SPELL) != 0; }
void Channel(Creature* c, ObjectGuid const& to) { c->SetGuidValue(UNIT_FIELD_CHANNEL_OBJECT, to); c->SetUInt32Value(UNIT_CHANNEL_SPELL, Beam); }
void Lower(Creature* c) { c->SetUInt32Value(UNIT_CHANNEL_SPELL, 0); c->SetGuidValue(UNIT_FIELD_CHANNEL_OBJECT, ObjectGuid::Empty); c->RemoveAurasDueToSpell(Circle); }
Creature* Mark(Player* p, Dream& d, float x, float y, float z)
{
    Creature* c = Call(p, PillarMark, x, y, z, 0.0f);
    if (c) { c->SetDisableGravity(true); c->setActive(true); c->SetVisibilityDistanceOverride(VisibilityDistanceType::Large); d.marks.push_back(c->GetGUID()); }
    return c;
}
bool Idle(Creature* c) { return c->IsAlive() && !c->GetVictim() && !Channels(c) && c->movespline->Finalized(); }
// says his line, turned to the one it is meant for, who looks back at him
void Speak(Player* p, Dream& d, Line const& l)
{
    Creature* c = Who(p, d, l.who);
    if (!c || !c->IsAlive()) return;
    Unit* to = l.to == ThePlayer ? static_cast<Unit*>(p) : Who(p, d, l.to);
    if (to && to != c)
    {
        if (Idle(c)) c->SetFacingToObject(to);
        if (Creature* he = to->ToCreature()) if (Idle(he)) he->SetFacingToObject(c);
    }
    uint32 const emote = Channels(c) ? 0 : l.emote;      // whoever holds the barrier keeps her hands up
    if (l.yell) Yell(p, c, emote, l.text); else Tell(p, c, emote, false, l.text);
}
template <std::size_t N> bool Begin(Dream& d, Line const (&l)[N], void (*after)(Player*, Dream&) = nullptr)
{
    if (d.scene) return false;
    d.scene = l; d.lines = N; d.at = 0; d.wait = l[0].wait; d.after = after;
    return true;
}
void RunScene(Player* p, Dream& d)
{
    if (!d.scene) return;
    if (d.wait > Tick) { d.wait -= Tick; return; }
    if (d.at < d.lines)
    {
        Line const& l = d.scene[d.at];
        if (l.also) l.also(p, d);
        if (l.text) Speak(p, d, l);
        if (++d.at < d.lines) { uint32 const w = d.scene[d.at].wait; d.wait = w ? w : l.text ? 1300 + 42 * uint32(std::strlen(l.text)) : 1500; return; }
        if (d.after) { d.wait = 2500; return; }
    }
    d.scene = nullptr;
    if (auto then = d.after) { d.after = nullptr; then(p, d); }
}
void Quiet(Dream& d) { d.scene = nullptr; d.after = nullptr; }

void Fall(Player* p, Dream& d); void HeraldComes(Player* p, Dream& d); void ShowComes(Player* p, Dream& d); void ShowFight(Player* p, Dream& d); void ShowSalute(Player* p, Dream& d); void CallCaptain(Player* p, Dream& d);
void LetGo(Player* p, Dream& d); void Draws(Player* p, Dream& d); void KillsThem(Player* p, Dream& d); void HeraldStrikes(Player* p, Dream& d); void CaptainReturns(Player* p, Dream& d);
void Enter(Player* p, Dream& d); void OpenPortal(Player* p, Dream& d); void ClosePortal(Player* p, Dream& d); void NowRun(Player* p, Dream& d); void LastStand(Player* p, Dream& d);
void PrinceComes(Player* p, Dream& d); void HisName(Player* p, Dream& d); void PrinceGoes(Player* p, Dream& d); void WakeUp(Player* p, Dream& d); void Aim(Player* p, Dream& d); void Loose(Player* p, Dream& d); void Collapse(Player* p, Dream& d);
constexpr bool Loud = true, Soft = false;
constexpr uint32 Ask = EMOTE_ONESHOT_QUESTION, Talks_ = EMOTE_ONESHOT_TALK, Shouts = EMOTE_ONESHOT_SHOUT, Exclaims = EMOTE_ONESHOT_EXCLAMATION, Points = EMOTE_ONESHOT_POINT, Bows = EMOTE_ONESHOT_BOW, Nods = EMOTE_ONESHOT_YES, ShakesHead = EMOTE_ONESHOT_NO, Laughs = EMOTE_ONESHOT_LAUGH, Pleads = EMOTE_ONESHOT_BEG, Salutes = EMOTE_ONESHOT_SALUTE;
constexpr Line TheWords[] = {
    { OldVoice + 0, Nobody, 2500, 0, Soft, "...the blame belongs to one of us four." },
    { OldVoice + 1, Nobody, 5000, 0, Soft, "...somebody opened it from inside." },
    { OldVoice + 2, Nobody, 5000, 0, Soft, "...I never meant to use it for myself." },
    { OldVoice + 3, Nobody, 5000, 0, Soft, "...I shall open the barrier to him with my own hands!" },
    { Nobody, Nobody, 4500, 0, Soft, nullptr } };
constexpr char const* OfTheFour[] = { "Nine more days, soldier. Beyond that, my mages have nothing left to give. Now let me work.", "Let them hammer away out there! They could do that for a year. My side will hold.", "If this light goes out, run to the temple. Do not ask me why.", "The queen is coming for us! I can feel it. It will not be long now!" };
// what the messenger of the garrison says
constexpr char const* NewsFour = "Soldier! The captain demands to know how long the barrier will hold. Ask the four wizards, for they cannot leave their runes.";
constexpr char const* NewsRider = "Come quickly! A rider stands outside, by Sael'hai's rune. He carries the queen's banner!";
constexpr char const* NewsHurry = "Hurry! She is already talking to him!";
constexpr char const* NewsTemple = "This way! Up the steps, quickly!";
constexpr char const* NewsDoor = "Stay at the door with us! They need time!";
constexpr char const* NewsUp = "Up, soldier! On your feet!";
constexpr Line TheBetrayal[] = {
    { Nobody, Nobody, 500, 0, Soft, nullptr, HeraldComes },
    { TheHerald, SaelHai, 7500, Bows, Loud, "Lady Sael'hai! I bring you the greetings of Queen Azshara." },
    { SaelHai, TheIlyssa, 0, 0, Soft, "Her banner! Ilyssa, look! She has come for us!" },
    { TheIlyssa, SaelHai, 0, ShakesHead, Soft, "I see a banner, my lady. Anyone can carry one." },
    { TheHerald, SaelHai, 0, Points, Loud, "Her army stands behind that hill. Open the barrier, and your people will be safe by dawn." },
    { TheVeredra, TheHerald, 0, Points, Soft, "There are fel reavers on that field. How did you get past them?" },
    { TheHerald, TheVeredra, 0, Talks_, Loud, "At a gallop, soldier. It cost me forty riders." },
    { SaelHai, TheVeredra, 0, 0, Soft, "Forty of the queen's own riders! And you question him like a thief?" },
    { TheVeredra, SaelHai, 0, Talks_, Soft, "So would the captain. Nobody opens this barrier without her word." },
    { Nobody, Nobody, 0, 0, Soft, nullptr, ShowComes },
    { TheIlyssa, TheHerald, 1000, Points, Loud, "Behind you! Demons!" },
    { TheHerald, TheRider, 1500, Shouts, Loud, "For the queen! Cut them down!", ShowFight },
    { Nobody, Nobody, 9500, 0, Soft, nullptr, ShowSalute },
    { TheRider, SaelHai, 2500, Salutes, Loud, "For Azshara! For Eldarath!" },
    { SaelHai, TheIlyssa, 0, 0, Soft, "They have slain demons at our very gate! What further proof do you require?" },
    { TheIlyssa, TheVeredra, 0, Talks_, Soft, "They did fight for us, Veredra." },
    { TheVeredra, TheIlyssa, 0, ShakesHead, Soft, "You call that a fight? Those demons never struck back!" },
    { TheVeredra, TheCaptain, 0, Shouts, Loud, "Captain! Captain Ysendra! To the southern rune!" },
    { TheHerald, SaelHai, 0, Exclaims, Loud, "More of them are coming, my lady. Will you let the queen's riders die at your door?" },
    { SaelHai, TheHerald, 0, 0, Soft, "The captain will be here in a moment. I beg you, wait for her!" },
    { TheHerald, SaelHai, 0, Talks_, Soft, "Your captain has given up on the queen. You never did. She asked for you, Sael'hai. By name." },
    { SaelHai, TheHerald, 0, 0, Soft, "By name...", LetGo },
    { TheIlyssa, SaelHai, 3000, Pleads, Soft, "My lady, please! Put your hands back on the rune!" },
    { TheVeredra, SaelHai, 0, 0, Soft, "One more step and I'll cut you down!", Draws },
    { SaelHai, TheVeredra, 0, Ask, Soft, "You would draw a sword on me, with the queen at our gates?" },
    { TheVeredra, SaelHai, 0, Nods, Soft, "For Eldarath? Yes!" },
    { SaelHai, TheVeredra, 0, Points, Soft, "Then you have betrayed her. Both of you!" },
    { Nobody, Nobody, 3000, 0, Soft, nullptr, KillsThem },
    { SaelHai, TheIlyssa, 3500, 0, Soft, "The queen will forgive me. She has to." },
    { TheCaptain, SaelHai, 0, Shouts, Loud, "Sael'hai! Don't!" },
    { SaelHai, TheHerald, 2500, Bows, Loud, "Come in, my lord. Eldarath is yours." },
    { Nobody, Nobody, 3500, 0, Soft, nullptr, Fall },
    { TheHerald, SaelHai, 3500, Laughs, Loud, "Yes. It is." },
    { SaelHai, TheHerald, 3000, Ask, Soft, "Where is the queen? Where is..." },
    { Nobody, Nobody, 2000, 0, Soft, nullptr, HeraldStrikes },
    { TheCaptain, ThePlayer, 1000, Shouts, Loud, "To the square! All of you, to me! Hold the streets!", CaptainReturns } };
constexpr Line AtTheSquare[] = { { TheCaptain, ThePlayer, 500, Shouts, Loud, "Damn her! The barrier has taken the other three with it. Nobody can raise it again!" }, { TheCaptain, ThePlayer, 0, Points, Loud, "See to the civilians! There is no time!" }, { TheCaptain, Nobody, 9000, Shouts, Loud, "Hold the line! Let the people get through!" } };
constexpr Line FallBack[] = { { TheCaptain, ThePlayer, 500, Shouts, Loud, "The streets are lost! To the temple! Run!" } };
constexpr Line ThePillar[] = { { TheCaptain, Nobody, 500, Points, Loud, "Archers, the pillar! Bring it down!", Aim }, { Nobody, Nobody, 1500, 0, Soft, nullptr, Loose }, { Nobody, Nobody, 1000, 0, Soft, nullptr, Collapse } };
constexpr Line ThePortal[] = {
    { Nobody, Nobody, 2500, 0, Soft, nullptr, OpenPortal },
    { TheCaptain, TheApprentice, 2500, Ask, Loud, "A portal? Who made this?" },
    { TheApprentice, TheCaptain, 0, Bows, Loud, "Magister Markri, Captain. He kept it secret, even from you." },
    { TheCaptain, TheApprentice, 0, Ask, Loud, "How long can you hold it?" },
    { TheApprentice, TheCaptain, 0, Nods, Loud, "As long as I can stand." },
    { TheCaptain, Nobody, 0, Points, Loud, "Then go! All of you, go!", NowRun } };
constexpr Line CloseIt[] = {
    { TheCaptain, Nobody, 1500, Shouts, Loud, "We can't hold much longer!" },
    { TheCaptain, Nobody, 0, Shouts, Loud, "Close the gate now!" },
    { Nobody, Nobody, 2000, 0, Soft, nullptr, ClosePortal } };
constexpr Line TheMessage[] = {
    { Nobody, Nobody, 8000, 0, Soft, nullptr, PrinceComes },
    { ThePrince, Nobody, 4000, EMOTE_ONESHOT_NONE, Soft, "Eldarath! Can anyone hear me?" },
    { ThePrince, Nobody, 5000, Talks_, Soft, "The Well is gone, but my city still stands. Nobody here is hungry, and nobody dies." },
    { ThePrince, Nobody, 7500, Talks_, Soft, "Come to Eldre'Thalas, in the southern forests. There is enough for everyone. You have the word of Prince Tortheldrin.", HisName },
    { ThePrince, Nobody, 14000, Ask, Soft, "Is nobody left?" },
    { Nobody, Nobody, 7000, 0, Soft, nullptr, PrinceGoes },
    { Nobody, Nobody, 3500, 0, Soft, nullptr } };

// ---- somebody of the garrison runs up to him with news, and runs ahead to where he is needed
void Dismissed(Player* p, Dream& d) { Remove(p, d.guide); d.news = nullptr; d.guideStep = 0; }
void Send(Player* p, Dream& d, char const* text, uint32 emote, Place const& to, bool here = false)
{
    Dismissed(p, d);
    float x = 0, y = 0, z = 0; bool found = false; float const o = std::atan2(to.y - p->GetPositionY(), to.x - p->GetPositionX());
    // from where he is needed, if there is a clear way; otherwise from wherever there is one
    for (float far : { here ? 2.2f : 20.0f, 12.0f, 6.0f, 3.0f })
    {
        for (float turn : { 0.0f, 0.5f, -0.5f, 1.1f, -1.1f, 2.0f, -2.0f, 3.1f })
        {
            x = p->GetPositionX() + far * std::cos(o + turn); y = p->GetPositionY() + far * std::sin(o + turn); z = Ground(p, x, y, p->GetPositionZ(), 3.0f);
            if (std::abs(z - p->GetPositionZ()) < 1.5f + far * 0.35f && p->GetMap()->isInLineOfSight(p->GetPositionX(), p->GetPositionY(), p->GetPositionZ() + 1.6f, x, y, z + 1.6f, p->GetPhaseMask(), LINEOFSIGHT_ALL_CHECKS, VMAP::ModelIgnoreFlags::Nothing)) { found = true; break; }
        }
        if (found) break;
    }
    if (!found) { x = p->GetPositionX(); y = p->GetPositionY(); z = p->GetPositionZ(); }
    Creature* c = Raise(p, EldarathMessenger, x, y, z, std::atan2(p->GetPositionY() - y, p->GetPositionX() - x));
    if (!c) return;
    c->SetImmuneToAll(true); c->SetReactState(REACT_PASSIVE); c->SetSheath(SHEATH_STATE_UNARMED);
    d.guide = c->GetGUID(); d.news = text; d.newsEmote = emote; d.guideStep = 1; d.guideWait = 0; d.guideTo.Relocate(to.x, to.y, to.z, to.o);
}
void Guide(Player* p, Dream& d)
{
    if (!d.guideStep) return;
    Creature* c = Find(p, d.guide);
    if (!c) { Dismissed(p, d); return; }
    d.guideWait += Tick;
    if (d.guideStep == 1)
    {
        if (p->GetDistance(c) > 3.5f && d.guideWait < 9000)
        {
            c->SetWalk(false); c->GetMotionMaster()->Clear(); float x, y, z; p->GetContactPoint(c, x, y, z, 1.8f); c->GetMotionMaster()->MovePoint(0, x, y, z, FORCED_MOVEMENT_RUN, 0.0f, 0.0f, true, true);
            return;
        }
        c->GetMotionMaster()->Clear(); c->StopMoving(); c->SetFacingToObject(p);
        if (d.newsEmote == EMOTE_ONESHOT_SHOUT) Yell(p, c, d.newsEmote, d.news); else Tell(p, c, d.newsEmote, false, d.news);
        d.guideStep = 2; d.guideWait = 0; return;
    }
    if (d.guideStep == 2)
    {
        if (d.guideWait < 1500 + 40 * uint32(std::strlen(d.news))) return;
        float const o = std::atan2(d.guideTo.GetPositionY() - c->GetPositionY(), d.guideTo.GetPositionX() - c->GetPositionX()), far = std::min(30.0f, c->GetExactDist2d(&d.guideTo));
        float const x = c->GetPositionX() + far * std::cos(o), y = c->GetPositionY() + far * std::sin(o);
        c->SetWalk(false); c->GetMotionMaster()->Clear(); c->GetMotionMaster()->MovePoint(0, x, y, Ground(p, x, y, c->GetPositionZ()), FORCED_MOVEMENT_RUN, 0.0f, 0.0f, true, true);
        d.guideStep = 3; d.guideWait = 0; return;
    }
    if (d.guideWait >= 5000) Dismissed(p, d);
}

// ---- the words are spoken
void SpeakWords(Player* p, Dream& d)
{
    static constexpr uint32 tablets[] = { TabletBethamara, TabletJinyael, TabletMarkri, TabletSaelhai };
    for (uint32 i = 0; i < 4; ++i)
    {
        float const a = 0.4f + float(M_PI) / 2 * float(i), x = TheRuins.x + 5.5f * std::cos(a), y = TheRuins.y + 5.5f * std::sin(a), z = Ground(p, x, y, TheRuins.z);
        Put(p, d, tablets[i], x, y, z, a + float(M_PI));
        if (Creature* c = Call(p, VoiceBethamara + i, x, y, z + 0.5f, a + float(M_PI))) { d.voices[i] = c->GetGUID(); c->CastSpell(c, TeleportFlash, true); }
    }
    Shake(p); Show(p, "The four tablets rise from the ground. This time each voice finishes what it began.");
    Go(d, Words); Begin(d, TheWords, Enter);
}
void Sweep(Player* p, Dream& d, bool things)
{
    for (Soul& s : d.souls) Dismiss(p, s);
    d.souls.clear();
    for (ObjectGuid& g : d.voices) Remove(p, g);
    for (ObjectGuid& g : d.wizards) g.Clear();
    for (ObjectGuid& g : d.marks) Remove(p, g);
    d.marks.clear(); d.riders.clear(); d.attackers.clear(); Dismissed(p, d); d.ilyssa.Clear(); d.veredra.Clear(); d.apprentice.Clear();
    Remove(p, d.prince); Remove(p, d.pillar); d.ysendra.Clear();
    if (things) { for (ObjectGuid& g : d.things) Take(p, g); d.things.clear(); d.dome.Clear(); d.rocks.Clear(); d.portal.Clear(); d.light.Clear(); }
}
// the end of it, whatever way it came
void End(Player* p, Dream& d)
{
    if (d.stage == Nothing) return;
    Quiet(d); Sweep(p, d, true);
    for (uint32 a : { GhostVisual, FeignDeath, Breathing }) p->RemoveAurasDueToSpell(a);
    p->SetControlled(false, UNIT_STATE_ROOT);
    Black(p, false); Sky(p, 0, 1000);
    if (d.stage > Words) { p->CombatStop(true); p->SetPhaseMask(d.outside, true); }
    d.stage = Nothing; d.struck = false; d.down = 0;
    Remember(p, KeptDream, 0);
}
void Move(Player* p, Dream& d, Place const& a) { d.mine = true; p->TeleportTo(a.map, a.x, a.y, a.z, a.o); d.mine = false; }

// ---- 1: the barrier
void Wizards(Player* p, Dream& d)
{
    // three of them stand in the middle of their gazebos, each with a rune at the feet; Sael'hai is out on the road
    static constexpr Place at[] = { { 1, 3544.29f, -5152.19f, 82.64f, 1.57f }, { 1, 3634.74f, -5290.69f, 90.28f, 5.85f }, { 1, 3464.75f, -5289.59f, 90.5f, 3.6f }, SaelhaiAt };
    for (uint32 i = 0; i < 4; ++i)
        if (Soul* s = Add(p, d, Wizard, i == 3 ? uint32(Saelhai) : Bethamara + i, at[i].x, at[i].y, at[i].z, at[i].o, Stands))
            if (Creature* c = Find(p, s->guid))
            {
                d.wizards[i] = c->GetGUID(); c->SetImmuneToNPC(true); if (Aura* a = c->AddAura(Circle, c)) { a->SetMaxDuration(-1); a->SetDuration(-1); }
                // her light goes up to where the barrier arches over her
                float const up = 0.62f, dx = std::cos(at[i].o) * std::cos(up), dy = std::sin(at[i].o) * std::cos(up), dz = std::sin(up), rx = c->GetPositionX() - DomeX, ry = c->GetPositionY() - DomeY, rz = c->GetPositionZ() + 2.0f - DomeZ;
                float const b = rx * dx + ry * dy + rz * dz, q = rx * rx + ry * ry + rz * rz - 144.0f * 144.0f, far = std::clamp(-b + std::sqrt(std::max(0.0f, b * b - q)), 9.0f, 60.0f);
                if (Creature* m = Mark(p, d, c->GetPositionX() + far * dx, c->GetPositionY() + far * dy, c->GetPositionZ() + 2.0f + far * dz)) { Channel(c, m->GetGUID()); if (Aura* a = m->AddAura(Beam, m)) { a->SetMaxDuration(-1); a->SetDuration(-1); } }
                Put(p, d, RuneGround, c->GetPositionX(), c->GetPositionY(), c->GetPositionZ() + 0.12f, at[i].o); Put(p, d, RuneAbove, c->GetPositionX() + 2.2f * std::cos(at[i].o), c->GetPositionY() + 2.2f * std::sin(at[i].o), c->GetPositionZ() + 0.2f, at[i].o);
            }
    for (uint32 i = 0; i < 2; ++i)
        if (Soul* s = Add(p, d, Soldier, i ? Veredra : Ilyssa, 3414.5f, i ? -5248.0f : -5242.0f, 85.3f, 3.3f, Acts)) { (i ? d.veredra : d.ilyssa) = s->guid; if (Creature* c = Find(p, s->guid)) { c->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0); c->SetSheath(SHEATH_STATE_UNARMED); } }
}
void Dome(Player* p, Dream& d) { if (GameObject* g = Put(p, d, TheDome, DomeX, DomeY, DomeZ, 4.712389f, true)) { d.dome = g->GetGUID(); g->EnableCollision(false); } }
bool Defended(uint32 n) { return n != 3 && n != 5; }      // elsewhere the demons have the field to themselves
void Outside(Player* p, Dream& d, uint32 n, bool first)
{
    // one knot of the fight before the barrier: an infernal of the author's, two felguards beside it, and two soldiers who were caught on the wrong side
    Place const& i = Infernals[n]; float const in = ToDome(i.x, i.y), ox = -std::cos(in), oy = -std::sin(in), tx = -oy, ty = ox;
    if (first)
    {
        Add(p, d, Demon, DreamInfernal, i.x, i.y, i.z, in, Beats, InfernalRoad[n], 0, true);
        for (int8 k : { -1, 1 }) Add(p, d, Demon, DreamFelguard, i.x + 4.5f * k * tx + 1.5f * ox, i.y + 4.5f * k * ty + 1.5f * oy, i.z, in, Beats, InfernalRoad[n], k, true);
    }
    float const far = first ? 6.5f : 26.0f;
    if (!Defended(n)) return;
    for (int8 k : { -1, 1 })
        if (Soul* s = Add(p, d, k < 0 ? Soldier : Archer, k < 0 ? EldarathSoldier : EldarathArcher, i.x + far * ox + 3.0f * k * tx, i.y + far * oy + 3.0f * k * ty, i.z, in, Stands, InfernalRoad[n], k, true))
            s->post.Relocate(i.x + 5.0f * ox + 3.0f * k * tx, i.y + 5.0f * oy + 3.0f * k * ty, i.z, in);
}
void Flee(Player* p, Dream& d, uint8 road, float along)
{
    // along: how far down his road he is already, 0 to 1
    Way const& w = Road[road]; float const f = along * float(w.size() - 1); std::size_t const i = std::min<std::size_t>(std::size_t(f), w.size() - 2); float const t = f - float(i);
    float const x = w[i].GetPositionX() + (w[i + 1].GetPositionX() - w[i].GetPositionX()) * t, y = w[i].GetPositionY() + (w[i + 1].GetPositionY() - w[i].GetPositionY()) * t;
    int8 const lane = int8(irand(-1, 1));
    Add(p, d, Folk, Citizen(), x + frand(-1.0f, 1.0f), y + frand(-1.0f, 1.0f), w[i].GetPositionZ(), std::atan2(w[i + 1].GetPositionY() - y, w[i + 1].GetPositionX() - x), Marches, road, lane);
}
// the city as it was: the author's towers, halls, lamps and gazebos. They stand for as long as the memory lasts, and go with everything else
void City(Player* p, Dream& d)
{
    for (Piece const& a : TheCity)
        if (GameObject* g = p->SummonGameObject(a.entry, a.x, a.y, a.z, a.o, a.q[0], a.q[1], a.q[2], a.q[3], 3600, false)) { g->SetVisibilityDistanceOverride(VisibilityDistanceType::Gigantic); d.things.push_back(g->GetGUID()); }
}
void Settle(Player* p, Dream& d)
{
    d.spoken = 0; d.people = 0; d.wave = 0; d.next = 0; d.told = 0; d.saved = 0; d.called = 0; d.relief = 0; d.fury = 1.0f; d.struck = d.closed = d.burst = d.opened = d.square = false; d.down = 0; d.flicker = d.show = 0; d.lit.fill(false);
    d.good = p->GetPosition();
}
void StartBarrier(Player* p, Dream& d)
{
    Settle(p, d); Go(d, Barrier);
    Dome(p, d);
    if (Soul* s = Add(p, d, Captain, Ysendra, YsendraSquare.x, YsendraSquare.y, YsendraSquare.z, YsendraSquare.o, Stands)) d.ysendra = s->guid;
    uint32 n = 0; for (Spot const& a : Garrison) { bool const bow = n++ % 3 == 1; Add(p, d, bow ? Archer : Soldier, bow ? EldarathArcher : EldarathSoldier, a.x, a.y, a.y < -5260.0f ? 89.5f : 82.0f, a.o, Stands); }
    Wizards(p, d);
    for (uint32 i = 0; i < std::size(Infernals); ++i) Outside(p, d, i, true);
    for (uint32 i = 0; i < std::size(Reavers); ++i) Add(p, d, Reaver, DreamReaver, Reavers[i].x, Reavers[i].y, Reavers[i].z, ToDome(Reavers[i].x, Reavers[i].y), Beats, ReaverRoad[i], 0, true);
    for (uint32 i = 0; i < 30; ++i) Flee(p, d, i % 2 ? North : South, float(i) / 31.0f);      // they are running already when he opens his eyes
}
void Enter(Player* p, Dream& d)
{
    for (ObjectGuid& g : d.voices) Remove(p, g);
    for (ObjectGuid& g : d.things) Take(p, g);
    d.things.clear();
    p->Dismount(); p->CombatStop(true);
    d.outside = p->GetPhaseMask(); Remember(p, KeptDream, 1);
    p->CastSpell(p, TeleportFlash, true); Shake(p);
    p->SetPhaseMask(DreamPhase, true); HideThree(p);
    p->AddAura(GhostVisual, p); Sky(p, GhostSky, 1500); City(p, d);
    if (!Count(p, CreditStreets)) { StartBarrier(p, d); return; }
    // he has fought in these streets before: from the temple on
    Settle(p, d); Move(p, d, Threshold); Go(d, Retreat); d.step = 1;
}
// where somebody stands who came with the herald: so far before him, so far to his side
Position ByHerald(float ahead, float side) { float const c = std::cos(HeraldAt.o), s = std::sin(HeraldAt.o); return { HeraldAt.x + ahead * c - side * s, HeraldAt.y + ahead * s + side * c, HeraldAt.z, HeraldAt.o }; }
void HeraldComes(Player* p, Dream& d)
{
    for (int8 k : { -1, 1 })
    {
        Position const from = ByHerald(-27.0f, 3.6f * k), to = ByHerald(-1.0f, 3.6f * k);
        if (Soul* s = Add(p, d, Demon, QueensRider, from.GetPositionX(), from.GetPositionY(), from.GetPositionZ(), from.GetOrientation(), Acts, South, k, true))
            if (Creature* c = Find(p, s->guid)) { d.riders.push_back(c->GetGUID()); c->SetFaction(1604); c->SetImmuneToAll(true); c->SetSheath(SHEATH_STATE_MELEE); Walk(c, to.GetPositionX(), to.GetPositionY(), Ground(p, to.GetPositionX(), to.GetPositionY(), to.GetPositionZ()), to.GetOrientation(), true); }
    }
    Position const from = ByHerald(-26.0f, 0.0f);
    Soul* s = Add(p, d, Herald, DreamHerald, from.GetPositionX(), from.GetPositionY(), HeraldAt.z, HeraldAt.o, Stands, South, 0, true);
    Creature* c = s ? Find(p, s->guid) : nullptr;
    if (!c) return;
    s->post.Relocate(HeraldAt.x, HeraldAt.y, HeraldAt.z, HeraldAt.o);
    c->Mount(9991); c->SetFaction(1604); c->SetImmuneToAll(true); Walk(c, HeraldAt.x, HeraldAt.y, HeraldAt.z, HeraldAt.o, true);
}
// four demons fall upon the herald, and his two strike them down at once: a play for Sael'hai
void ShowComes(Player* p, Dream& d)
{
    Sound(p, SoundTremor); Shake(p);
    for (uint32 i = 0; i < 4; ++i)
    {
        float const side = i < 2 ? -1.0f : 1.0f; Position const from = ByHerald(-25.0f, side * (i % 2 ? 6.0f : 2.5f)), to = ByHerald(-6.5f - 2.5f * float(i % 2), side * (i % 2 ? 5.5f : 2.6f));
        if (Soul* s = Add(p, d, Demon, DreamFelguard, from.GetPositionX(), from.GetPositionY(), from.GetPositionZ(), from.GetOrientation(), Acts, South, int8(i % 3) - 1, true))
            if (Creature* c = Find(p, s->guid)) { d.attackers.push_back(c->GetGUID()); c->SetImmuneToAll(true); c->CastSpell(c, LegionFlash, true); Walk(c, to.GetPositionX(), to.GetPositionY(), Ground(p, to.GetPositionX(), to.GetPositionY(), to.GetPositionZ()), to.GetOrientation(), true); }
    }
}
void ShowFight(Player*, Dream& d) { d.show = 1; }
void UpdateShow(Player* p, Dream& d)
{
    if (!d.show || d.riders.size() < 2 || d.attackers.size() < 4) return;
    uint32 const now = d.show += Tick;
    for (uint32 k = 0; k < 2; ++k)
    {
        Creature* r = Find(p, d.riders[k]); if (!r) continue;
        uint32 const which = now < 4300 + 500 * k ? 0 : 1; Creature* v = Find(p, d.attackers[2 * k + which]); if (!v) continue;
        if (v->getStandState() == UNIT_STAND_STATE_DEAD) continue;
        if (r->GetExactDist2d(v) > 3.0f)
        {
            if (r->movespline->Finalized()) { float const o = std::atan2(r->GetPositionY() - v->GetPositionY(), r->GetPositionX() - v->GetPositionX()), x = v->GetPositionX() + 2.0f * std::cos(o), y = v->GetPositionY() + 2.0f * std::sin(o); Walk(r, x, y, Ground(p, x, y, v->GetPositionZ()), o + float(M_PI), true); }
            continue;
        }
        r->SetFacingToObject(v);
        uint32 const end = which ? 7300 + 500 * k : 3800 + 500 * k;
        if (now >= end) { v->HandleEmoteCommand(EMOTE_ONESHOT_WOUND_CRITICAL); v->SetStandState(UNIT_STAND_STATE_DEAD); }
        else if (now % 1000 < Tick) r->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK1H);
    }
}
void ShowSalute(Player* p, Dream& d)
{
    d.show = 0;
    for (ObjectGuid& g : d.attackers) if (Creature* c = Find(p, g)) c->SetStandState(UNIT_STAND_STATE_DEAD);
    for (uint32 k = 0; k < d.riders.size(); ++k) if (Creature* c = Find(p, d.riders[k])) { Position const to = ByHerald(-1.0f, k ? 3.6f : -3.6f); Walk(c, to.GetPositionX(), to.GetPositionY(), Ground(p, to.GetPositionX(), to.GetPositionY(), to.GetPositionZ()), to.GetOrientation(), true); if (k) c->HandleEmoteCommand(EMOTE_ONESHOT_SALUTE); }
}
Soul* SoulOf(Dream& d, ObjectGuid const& g) { for (Soul& s : d.souls) if (s.guid == g) return &s; return nullptr; }
void CallCaptain(Player* p, Dream& d)
{
    Creature* c = Find(p, d.ysendra); Soul* s = SoulOf(d, d.ysendra);
    if (!c || !s) return;
    s->mode = Acts; c->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
    Way back(Road[South].rbegin(), Road[South].rend() - 1);      // up the southern road, and she is too late
    Cots::Route::Go(c, back, true, [](Creature*) { }, 6.3f);
}
void Flicker(Player* p, Dream& d) { Take(p, d.dome); d.flicker = 1; Sound(p, SoundTremor); Shake(p); }
void LetGo(Player* p, Dream& d)
{
    Creature* c = Find(p, d.wizards[3]);
    if (!c) return;
    Lower(c); c->SetFacingTo(c->GetAngle(HeraldAt.x, HeraldAt.y)); Flicker(p, d); CallCaptain(p, d);
    // the two step between her and the herald
    float const o = c->GetAngle(HeraldAt.x, HeraldAt.y);
    for (int8 k : { -1, 1 }) if (Creature* g = Find(p, k < 0 ? d.ilyssa : d.veredra)) { float const x = c->GetPositionX() + 2.6f * std::cos(o) + 1.3f * k * std::sin(o), y = c->GetPositionY() + 2.6f * std::sin(o) - 1.3f * k * std::cos(o); Walk(g, x, y, Ground(p, x, y, c->GetPositionZ()), o + float(M_PI), true); }
}
void Draws(Player* p, Dream& d) { if (Creature* c = Find(p, d.veredra)) { c->SetSheath(SHEATH_STATE_MELEE); c->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY1H); } }
void KillsThem(Player* p, Dream& d)
{
    Creature* s = Find(p, d.wizards[3]); if (!s) return;
    s->HandleEmoteCommand(EMOTE_ONESHOT_SPELL_CAST_OMNI); s->CastSpell(s, Outburst, true);
    for (ObjectGuid const& g : { d.ilyssa, d.veredra }) if (Creature* c = Find(p, g)) if (c->IsAlive()) { c->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0); Unit::Kill(s, c); }
    Flicker(p, d);
}
// ---- 2: the streets
void Fall(Player* p, Dream& d)
{
    d.flicker = 0; Take(p, d.dome); Sound(p, SoundGlass); Sound(p, SoundTremor); Shake(p);
    if (Creature* c = Find(p, d.wizards[3])) c->CastSpell(c, GreatOutburst, true);
    // the blow runs back along the light into the other three
    for (uint32 i = 0; i < 3; ++i) if (Creature* c = Find(p, d.wizards[i])) { Lower(c); c->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP); c->CastSpell(c, GreatOutburst, true); if (c->IsAlive()) Unit::Kill(c, c); }
    for (ObjectGuid& g : d.marks) Remove(p, g);
    d.marks.clear();
    for (uint32 e : { uint32(RuneGround), uint32(RuneAbove) }) for (ObjectGuid& g : d.things) if (GameObject* o = Thing(p, g)) if (o->GetEntry() == e) Take(p, g);
    if (Creature* c = Find(p, d.ysendra)) { c->StopMoving(); c->GetMotionMaster()->Clear(); c->HandleEmoteCommand(EMOTE_ONESHOT_WOUND_CRITICAL); }
    // the banner falls, and none of them is an elf. The dead get up again
    if (Creature* c = HeraldOf(p, d)) { c->Dismount(); c->CastSpell(c, LegionFlash, true); c->SetDisplayId(10543); c->SetFaction(14); }
    for (ObjectGuid& g : d.riders) if (Creature* c = Find(p, g)) { c->CastSpell(c, LegionFlash, true); c->SetDisplayId(14255); c->SetFaction(14); }
    for (ObjectGuid& g : d.attackers) if (Creature* c = Find(p, g)) { c->SetStandState(UNIT_STAND_STATE_STAND); c->HandleEmoteCommand(EMOTE_ONESHOT_ROAR); }
    if (Soul* s = Add(p, d, Reaver, DreamReaver, LateReaver.x, LateReaver.y, LateReaver.z, LateReaver.o, Halts, South, 0)) { s->wait = 9000; if (Creature* c = Find(p, s->guid)) c->CastSpell(c, Burst, true); }
    Go(d, Streets);
    for (Soul& s : d.souls)
    {
        s.outside = false;
        if (s.mode == Beats) { s.mode = Marches; if (Creature* c = Find(p, s.guid)) c->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0); }
    }
}
void HeraldStrikes(Player* p, Dream& d)
{
    Creature* h = HeraldOf(p, d); Creature* c = Find(p, d.wizards[3]);
    if (h && c && c->IsAlive()) { h->SetFacingToObject(c); h->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK1H); h->CastSpell(h, LegionFlash, true); Unit::Kill(h, c); }
    for (Soul& s : d.souls)
    {
        if (s.kind != Herald && !(s.mode == Acts && s.kind == Demon)) continue;
        s.mode = Marches; s.post = Road[South].back(); if (Creature* x = Find(p, s.guid)) x->SetImmuneToAll(false);
    }
}
void CaptainReturns(Player* p, Dream& d)
{
    Creature* c = Find(p, d.ysendra); Soul* s = SoulOf(d, d.ysendra);
    if (c && s && s->mode == Acts) { s->mode = Returns; s->wait = 1500; c->SetReactState(REACT_PASSIVE); }
}
Position Room(uint32 n) { static constexpr float x[] = { 3541.0f, 3551.5f, 3537.8f, 3554.8f, 3544.2f, 3548.6f }; return { x[n % 6], -5335.0f - 3.2f * float(n / 6), 105.75f, 1.57f }; }      // the hall behind the captain
void StartRetreat(Player* p, Dream& d)
{
    Go(d, Retreat); d.step = 1; d.fury = std::max(d.fury, 1.6f);
    Credit(p, CreditStreets, 1); Quiet(d); Begin(d, FallBack);
    Send(p, d, NewsTemple, EMOTE_ONESHOT_POINT, Threshold);
    uint32 n = 0;
    for (Soul& s : d.souls)
    {
        Creature* c = Find(p, s.guid);
        if (!c || !c->IsAlive() || (s.kind != Soldier && s.kind != Archer && s.kind != Captain) || c->GetExactDist2d(Square.x, Square.y) > 75.0f) continue;
        if (Fighter* f = dynamic_cast<Fighter*>(c->AI())) f->Leave();
        c->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0); c->GetMotionMaster()->Clear(); c->StopMoving(); if (s.kind == Captain) c->SetReactState(REACT_DEFENSIVE);
        s.mode = Climbs; s.lane = int8(n % 3) - 1; s.wait = (n / 3) * 500;
        s.post = s.kind == Captain ? Position(YsendraTemple.x, YsendraTemple.y, YsendraTemple.z, YsendraTemple.o) : Room(n); ++n;
    }
    for (uint32 i = 0; i < 14; ++i)
    {
        float const a = 0.45f * float(i), x = Square.x + 8.0f * std::cos(a), y = Square.y + 8.0f * std::sin(a);
        if (Soul* s = Add(p, d, Folk, Citizen(), x, y, Square.z, 4.7f, Climbs, North, int8(i % 3) - 1)) s->wait = (i / 3) * 600;
    }
}
// those who have reached the temple before him
void FillTemple(Player* p, Dream& d)
{
    for (Place const& a : Archers) Add(p, d, Archer, EldarathArcher, a.x, a.y, a.z, a.o, Stands);
    for (uint32 i = 0; i < 6; ++i) { Position const q = Room(12 + i); Add(p, d, i % 3 == 1 ? Archer : Soldier, i % 3 == 1 ? EldarathArcher : EldarathSoldier, q.GetPositionX(), q.GetPositionY(), q.GetPositionZ(), q.GetOrientation(), Stands); }
    if (Soul* s = Add(p, d, Wizard, MarkrisApprentice, MarkriTemple.x, MarkriTemple.y, MarkriTemple.z, MarkriTemple.o, Stands)) if (Creature* c = Find(p, s->guid)) { d.apprentice = c->GetGUID(); c->SetImmuneToNPC(true); }
    for (Place const& a : Corners) Add(p, d, Folk, Citizen(), a.x, a.y, a.z, a.o, Cowers);
    if (Creature* c = Call(p, PillarMark, Rocks.x, Rocks.y, Rocks.z + 4.0f, 0.0f)) d.pillar = c->GetGUID();
    if (GameObject* g = Put(p, d, FallenRocks, Rocks.x, Rocks.y, Rocks.z, Rocks.o)) { d.rocks = g->GetGUID(); g->SetGoState(GO_STATE_ACTIVE); }      // open: nothing to be seen of them yet
}
// ---- 3: the temple
bool InTemple(WorldObject const* c) { return c->GetPositionY() < -5303.0f && c->GetPositionY() > -5410.0f && std::abs(c->GetPositionX() - 3547.0f) < 45.0f && c->GetPositionZ() > 98.0f; }
void StartTemple(Player* p, Dream& d)
{
    Go(d, Temple); d.fury = 1.0f;
    Creature* y = Find(p, d.ysendra);
    if (!y || !y->IsAlive()) { if (Soul* s = Add(p, d, Captain, Ysendra, YsendraTemple.x, YsendraTemple.y, YsendraTemple.z, YsendraTemple.o, Stands)) d.ysendra = s->guid; }
    else if (y->GetExactDist2d(YsendraTemple.x, YsendraTemple.y) > 12.0f)
    {
        y->GetMotionMaster()->Clear(); y->StopMoving();
        if (Fighter* f = dynamic_cast<Fighter*>(y->AI())) f->Leave();
        y->NearTeleportTo(Threshold.x, Threshold.y, Threshold.z, Threshold.o);
    }
    if (Creature* c = Find(p, d.ysendra)) c->SetReactState(REACT_DEFENSIVE);
    for (Soul& s : d.souls) if (s.guid == d.ysendra) { s.mode = Stands; s.post.Relocate(YsendraTemple.x, YsendraTemple.y, YsendraTemple.z, YsendraTemple.o); }
}
void Aim(Player* p, Dream& d) { for (Soul& s : d.souls) if (s.kind == Archer) if (Creature* c = Find(p, s.guid)) if (c->IsAlive() && c->GetPositionY() > -5328.0f && InTemple(c)) { c->SetFacingTo(1.57f); c->SetSheath(SHEATH_STATE_RANGED); c->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY_BOW); } }
void Loose(Player* p, Dream& d)
{
    Creature* mark = Find(p, d.pillar);
    for (Soul& s : d.souls) if (s.kind == Archer) if (Creature* c = Find(p, s.guid)) if (c->IsAlive() && c->GetPositionY() > -5328.0f && InTemple(c)) { c->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK_BOW); if (mark) c->CastSpell(mark, Shoot, true); }
}
void Collapse(Player* p, Dream& d)
{
    if (GameObject* g = Thing(p, d.rocks)) g->SetGoState(GO_STATE_READY);
    Shake(p); Sound(p, 4634); d.closed = true; d.since = d.in;
    Show(p, "The pillar breaks, and the entrance disappears behind a slide of rock.");
    for (Soul& s : d.souls) if (Creature* c = Find(p, s.guid)) if (!InTemple(c)) Dismiss(p, s);      // whoever has not come in by now is on the other side
}
void OpenPortal(Player* p, Dream& d)
{
    if (GameObject* g = Put(p, d, SnowPortal, PortalAt.x, PortalAt.y, PortalAt.z, PortalAt.o)) d.portal = g->GetGUID();
    if (Creature* c = Find(p, d.apprentice)) if (Creature* m = Mark(p, d, PortalAt.x, PortalAt.y, PortalAt.z + 2.2f)) { c->HandleEmoteCommand(EMOTE_ONESHOT_SPELL_CAST); (void)m; }
}
void NowRun(Player* p, Dream& d)
{
    d.opened = true; d.people = 500; Send(p, d, NewsDoor, EMOTE_ONESHOT_SHOUT, Threshold);
    if (Creature* c = Find(p, d.apprentice); c && !d.marks.empty()) { c->SetFacingTo(c->GetAngle(PortalAt.x, PortalAt.y)); Channel(c, d.marks.back()); }      // she turns to it again and holds it
}
void ClosePortal(Player* p, Dream& d) { Take(p, d.portal); if (Creature* c = Find(p, d.apprentice)) { Lower(c); c->SetFacingTo(1.57f); c->SetImmuneToNPC(false); c->SetReactState(REACT_DEFENSIVE); } }
void LastStand(Player* p, Dream& d) { Go(d, Last); d.fury = 2.2f; d.wave = 0; if (!d.burst) d.since = 0; (void)p; }
void OpenRocks(Player* p, Dream& d)
{
    d.burst = true; d.wave = 0;
    if (GameObject* g = Thing(p, d.rocks)) g->SetGoState(GO_STATE_ACTIVE);
    Shake(p); Sound(p, 4635); Show(p, "The rocks burst. They are in the temple!");
}
void Struck(Player* p, Dream& d)
{
    d.struck = false;
    if (d.down) return;
    if (d.stage == Last) { d.in = std::max<uint32>(d.in, 60000); return; }
    d.down = 3500; p->CombatStop(true); Black(p, true);
    for (Soul& s : d.souls) if (Creature* c = Find(p, s.guid)) if (c->GetVictim() == p) if (Fighter* f = dynamic_cast<Fighter*>(c->AI())) f->Leave();
}
void GetUp(Player* p, Dream& d)
{
    p->SetHealth(p->CountPctFromMaxHealth(70)); if (p->GetMaxPower(POWER_MANA)) p->SetPower(POWER_MANA, std::max(p->GetPower(POWER_MANA), p->GetMaxPower(POWER_MANA) / 2));
    Black(p, false);
    Place const& to = d.stage == Retreat ? Threshold : d.stage >= Temple ? HallMiddle : Square;
    d.mine = true; p->NearTeleportTo(to.x, to.y, to.z, to.o); d.mine = false;
    d.pulled = 1500;      // she who dragged him out of it kneels beside him
}
void StartFallen(Player* p, Dream& d)
{
    Quiet(d); Go(d, Fallen); d.down = 0; Black(p, false);
    p->CombatStop(true); p->AddAura(FeignDeath, p);
    for (Soul& s : d.souls)
    {
        Creature* c = Find(p, s.guid);
        if (!c || !c->IsAlive() || (s.kind != Demon && s.kind != Reaver && s.kind != Herald)) continue;
        if (Fighter* f = dynamic_cast<Fighter*>(c->AI())) f->Leave();
        s.mode = Halts; s.wait = 600000; c->GetMotionMaster()->Clear(); c->StopMoving(); c->SetFacingTo(1.57f);
    }
    Show(p, "You fall, and cannot rise again. The demons halt. All of them turn toward the shore.");
}
// ---- 4: the deep
void Sink(Player* p, Dream& d)
{
    Quiet(d); Sweep(p, d, true); Go(d, Sinking); Sky(p, 0, 0);
    p->AddAura(Breathing, p); p->SetHealth(p->GetMaxHealth()); p->RemoveAurasDueToSpell(FeignDeath);
    Move(p, d, Deep);
}
void Drown(Player* p, Dream& d, uint32 entry, float x, float y, float z, float o)
{
    Creature* c = p->SummonCreature(entry, x, y, z, o, TEMPSUMMON_MANUAL_DESPAWN, 0, nullptr, true);
    if (!c) return;
    Cots::Helper::Look(c); c->SetDisableGravity(true); c->SetReactState(REACT_PASSIVE); c->SetImmuneToAll(true); c->SetSheath(SHEATH_STATE_UNARMED); c->AddAura(GhostVisual, c); c->AddAura(Drowned, c);
    c->SetVisibilityDistanceOverride(VisibilityDistanceType::Large);
    d.souls.push_back({ c->GetGUID(), Folk, Halts, 0, 0, false, false, c->GetPosition(), 600000, d.turn++ });
}
void TheDead(Player* p, Dream& d)
{
    Drown(p, d, DrownedCaptain, 3607.6f, -6316.0f, -33.4f, 4.1f);
    float const px = PrinceAt.x - Deep.x, py = PrinceAt.y - Deep.y, l = std::hypot(px, py);
    for (uint32 i = 0; i < 64; ++i)
    {
        float const a = float(i) * 2.39996f, r = 5.0f + 0.52f * float(i), x = Deep.x + r * std::cos(a), y = Deep.y + r * std::sin(a);
        float const across = std::abs((x - Deep.x) * py - (y - Deep.y) * px) / l, forward = ((x - Deep.x) * px + (y - Deep.y) * py) / l;
        if (forward > 0 && forward < l + 6.0f && across < 3.2f) continue;            // nobody floats between him and the prince
        float z = Deep.z + 8.0f * std::sin(float(i) * 1.7f) - 2.0f; float const g = p->GetMap()->GetHeight(p->GetPhaseMask(), x, y, z + 12.0f, true, 60.0f);
        if (std::isfinite(g) && g > -100.0f) { if (g > z + 11.0f) continue; z = std::max(z, g + 1.5f); }
        z = std::min(z, -7.0f);
        if (!p->GetMap()->isInLineOfSight(Deep.x, Deep.y, Deep.z + 1.5f, x, y, z + 1.0f, p->GetPhaseMask(), LINEOFSIGHT_ALL_CHECKS, VMAP::ModelIgnoreFlags::Nothing)) continue;
        Drown(p, d, i % 9 == 4 ? uint32(DreamFelguard) : i % 3 == 1 ? uint32(DrownedCitizen) : uint32(DrownedSoldier), x, y, z, frand(0.0f, 6.2f));
    }
}
void PrinceComes(Player* p, Dream& d)
{
    if (Creature* c = Call(p, Stranger, PrinceAt.x, PrinceAt.y, PrinceAt.z, PrinceAt.o))
    {
        d.prince = c->GetGUID(); c->SetDisableGravity(true); c->NearTeleportTo(PrinceAt.x, PrinceAt.y, PrinceAt.z, PrinceAt.o);
        c->SetVisibilityDistanceOverride(VisibilityDistanceType::Large); c->AddAura(GhostVisual, c); c->CastSpell(c, TeleportFlash, true);
    }
    if (GameObject* g = Put(p, d, WhiteLight, PrinceAt.x, PrinceAt.y, PrinceAt.z, 0.0f)) d.light = g->GetGUID();
}
void HisName(Player* p, Dream& d) { if (Creature* c = Find(p, d.prince)) c->SetName("Tortheldrin"); }
void PrinceGoes(Player* p, Dream& d) { Take(p, d.light); if (Creature* c = Find(p, d.prince)) c->CastSpell(c, TeleportFlash, true); Remove(p, d.prince); Black(p, true); }
void WakeUp(Player* p, Dream& d)
{
    for (uint32 i = Count(p, CreditFour); i < 4; ++i) Credit(p, CreditFour, 4);
    Credit(p, CreditStreets, 1); for (uint32 i = Count(p, CreditSaved); i < Nineteen; ++i) Credit(p, CreditSaved, Nineteen);
    Credit(p, CreditMessage, 1);
    Quiet(d); Sweep(p, d, true); Go(d, Rising);
    p->SetControlled(false, UNIT_STATE_ROOT); p->RemoveAurasDueToSpell(Breathing); p->RemoveAurasDueToSpell(GhostVisual);
    p->SetPhaseMask(d.outside, true);
    Move(p, d, TheRuins);
}

// ---- everybody's next step, twice a second
bool Elf(Soul const& s) { return s.kind == Soldier || s.kind == Archer || s.kind == Captain || s.kind == Wizard; }
bool Foe(Soul const& s) { return s.kind == Demon || s.kind == Reaver || s.kind == Herald; }
struct Live { Soul* s; Creature* c; uint32 on; };      // on: how many are after him
void Everybody(Player* p, Dream& d)
{
    std::vector<Live> elves, folk, foes; uint32 onPlayer = 0; std::set<ObjectGuid> gone;
    for (Soul& s : d.souls)
    {
        Creature* c = Find(p, s.guid);
        if (!c) { gone.insert(s.guid); s.guid.Clear(); continue; }
        if (!c->IsAlive()) { if (!s.counted) { s.counted = true; c->DespawnOrUnsummon(s.kind == Wizard ? 150s : s.outside ? 25s : 45s); } continue; }
        (Foe(s) ? foes : s.kind == Folk ? folk : elves).push_back({ &s, c, 0 });
    }
    auto after = [&](std::vector<Live>& l, Unit* v) { for (Live& x : l) if (x.c == v) { ++x.on; return; } };
    for (Live& f : foes) if (Unit* v = f.c->GetVictim()) { if (v == p) ++onPlayer; else { after(elves, v); after(folk, v); } }
    for (Live& e : elves) if (Unit* v = e.c->GetVictim()) after(foes, v);
    uint32 climbing = 0; for (Live& f : foes) if (f.s->mode == Climbs) ++climbing;
    uint32 const mayClimb = d.stage == Retreat || (d.stage == Temple && !d.closed) ? 6 : 1000;
    bool const early = Early(d.stage); uint32 const mostOnPlayer = d.stage == Last ? 5 : d.stage == Retreat && d.in > 60000 ? 4 : 2;
    auto choose = [&](Live& me, float range, bool sight) -> Unit*
    {
        struct Pick { float score; Unit* u; }; std::vector<Pick> l;
        auto look = [&](std::vector<Live>& from, float extra, float each)
        {
            for (Live& x : from)
            {
                if (x.c->IsImmuneToNPC() || x.s->mode == Acts || (early && (!me.s->outside || !x.s->outside))) continue;
                if (!early && Foe(*me.s) && me.s->mode == Marches && x.c->GetPositionY() < -5222.0f && x.c->GetPositionX() > 3520.0f && x.c->GetPositionX() < 3575.0f) continue;      // up the slope only for those whose way it is
                float const far = me.c->GetDistance(x.c); if (far <= range) l.push_back({ far + extra + each * float(x.on), x.c });
            }
        };
        if (Foe(*me.s))
        {
            look(elves, 0.0f, 6.0f); look(folk, d.stage >= Temple ? 30.0f : 5.0f, 9.0f);
            if (!early && !d.down && p->IsAlive() && onPlayer < mostOnPlayer && (me.s->mode != Marches || p->GetPositionY() > -5222.0f || p->GetExactDist2d(3546.0f, p->GetPositionY()) > 25.0f)) { float const far = me.c->GetDistance(p); if (far <= range) l.push_back({ far + 5.0f + 8.0f * float(onPlayer), p }); }
        }
        else look(foes, 0.0f, 4.0f);
        std::sort(l.begin(), l.end(), [](Pick const& a, Pick const& b) { return a.score < b.score; });
        for (std::size_t i = 0; i < l.size() && i < 4; ++i) if (!sight || me.c->IsWithinLOSInMap(l[i].u)) return l[i].u;
        return nullptr;
    };
    auto set = [&](Live& me, Unit* u) { if (u == p) ++onPlayer; else { after(elves, u); after(folk, u); after(foes, u); } me.c->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0); Cots::Helper::Engage(me.c, u); };

    for (Live& f : foes)
    {
        Soul& s = *f.s; Creature* c = f.c;
        if (s.mode == Acts || (s.kind == Herald && c->IsImmuneToNPC())) continue;
        if (s.mode == Halts) { if (s.wait > Tick) { s.wait -= Tick; continue; } s.mode = Marches; }
        if (Unit* v = c->GetVictim())
        {
            bool const strays = s.mode == Marches && !early && c->GetPositionY() < -5226.0f && std::abs(c->GetPositionX() - 3546.0f) < 25.0f;      // he has run too far up behind somebody
            if ((v == p && d.down) || strays) { if (Fighter* a = dynamic_cast<Fighter*>(c->AI())) a->Leave(); if (strays) { c->GetMotionMaster()->Clear(); c->GetMotionMaster()->MovePoint(0, Square.x, Square.y, Square.z, FORCED_MOVEMENT_RUN, 0.0f, 0.0f, true, true); } }
            continue;
        }
        bool const arrived = s.mode == Marches && Along(c, Road[s.road], s.lane) && !early;
        if (Unit* u = choose(f, s.mode == Beats ? 16.0f : arrived ? 60.0f : 20.0f, !arrived)) { set(f, u); continue; }
        if (s.mode == Beats)
        {
            if (s.wait > Tick) { s.wait -= Tick; continue; }
            float const o = ToDome(c->GetPositionX(), c->GetPositionY());
            if (!c->movespline->Finalized()) continue;
            if (c->GetExactDist2d(&s.post) > 3.0f) { Home(c, s.post); continue; }
            c->SetFacingTo(o); c->HandleEmoteCommand(s.kind == Reaver ? EMOTE_ONESHOT_ATTACK_UNARMED : c->GetEntry() == DreamInfernal ? EMOTE_ONESHOT_ATTACK_UNARMED : EMOTE_ONESHOT_ATTACK1H); s.wait = s.kind == Reaver ? 2600 : urand(1700, 2600);
        }
        else if (s.mode == Climbs && s.kind != Reaver) Along(c, Up, s.lane);
        else if (arrived && s.kind != Reaver && (d.stage == Retreat || d.stage >= Temple) && climbing < mayClimb) { s.mode = Climbs; ++climbing; }      // up the slope. The fel reavers stay below: the way is too narrow for them
    }
    for (Live& e : elves)
    {
        Soul& s = *e.s; Creature* c = e.c;
        if (s.mode == Acts || s.kind == Wizard) { if (s.kind != Wizard || c->IsImmuneToNPC()) continue; }
        if (s.mode == Returns)
        {
            if (s.wait > Tick) { s.wait -= Tick; continue; }
            if (c->GetVictim()) if (Fighter* a = dynamic_cast<Fighter*>(c->AI())) a->Leave();
            if (Along(c, Road[South], 0, 7.6f)) { s.mode = Stands; c->SetReactState(REACT_DEFENSIVE); c->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY1H); }
            continue;
        }
        if (s.mode == Climbs)
        {
            if (s.wait > Tick) { s.wait -= Tick; continue; }
            if (Along(c, Up, s.lane, s.kind == Captain ? 7.6f : 0.0f) || (c->GetPositionY() < -5322.0f && InTemple(c))) { s.mode = Stands; c->SetUInt32Value(UNIT_NPC_EMOTESTATE, s.kind == Archer ? EMOTE_STATE_READY_BOW : EMOTE_STATE_READY1H); }
            continue;
        }
        if (c->GetVictim()) { if (c->GetExactDist2d(&s.post) < 45.0f) continue; if (Fighter* a = dynamic_cast<Fighter*>(c->AI())) a->Leave(); }
        if (Unit* u = choose(e, s.outside ? 30.0f : s.kind == Archer ? 30.0f : 22.0f, true)) { set(e, u); continue; }
        Home(c, s.post);
    }
    for (Live& f : folk)
    {
        Soul& s = *f.s; Creature* c = f.c;
        if (s.wait > Tick && s.mode == Climbs) { s.wait -= Tick; continue; }
        if (s.mode == Marches) { if (Along(c, Road[s.road], s.lane)) s.mode = Climbs; }
        else if (s.mode == Climbs) { if (Along(c, Up, s.lane)) Dismiss(p, s); }
        else if (s.mode == Escapes)
        {
            Way const& w = s.post.GetPositionX() < 3549.0f ? LeftWay : RightWay;
            if (!Along(c, w, 0)) continue;
            c->CastSpell(c, TeleportFlash, true); c->DespawnOrUnsummon(300ms); s.guid.Clear(); ++d.saved; Credit(p, CreditSaved, Nineteen);
        }
    }
    d.souls.erase(std::remove_if(d.souls.begin(), d.souls.end(), [](Soul const& s) { return s.guid.IsEmpty(); }), d.souls.end());
    // how many are left standing
    uint32 n = 0; for (Live& e : elves) if (e.s->kind != Wizard && !e.s->outside) ++n;
    d.soldiers = n;
}
uint32 Demons(Player* p, Dream& d) { uint32 n = 0; for (Soul& s : d.souls) if (Foe(s)) if (Creature* c = Find(p, s.guid)) if (c->IsAlive()) ++n; return n; }
void Wave(Player* p, Dream& d, uint32 count, bool strong)
{
    for (uint32 i = 0; i < count; ++i)
    {
        uint8 const r = uint8(d.next++ % RoadCount); Place const& b = Breach[r];
        Add(p, d, Demon, AnyDemon(strong), b.x + frand(-4.0f, 4.0f), b.y + frand(-4.0f, 4.0f), b.z, b.o, Marches, r, int8(irand(-1, 1)));
    }
}
void Still(Player* p, Dream& d) { if (d.told != d.soldiers && d.in % 4000 < Tick) { d.told = d.soldiers; Show(p, ("Soldiers of Eldarath still standing: " + std::to_string(d.soldiers)).c_str()); } }

void Update(Player* p, Dream& d)
{
    d.in += Tick;
    if (d.stage == Words) { RunScene(p, d); if (d.stage == Words && (!Near(p, TheRuins, 25.0f, 15.0f) || p->IsInCombat())) { End(p, d); Show(p, "The voices fall silent."); } return; }
    if (d.stage < Sinking) if (p->GetPhaseMask() != DreamPhase) p->SetPhaseMask(DreamPhase, true);
    if (!p->HasAura(GhostVisual) && d.stage != Rising) p->AddAura(GhostVisual, p);
    if (d.struck) Struck(p, d);
    if (d.down) { d.down = d.down > Tick ? d.down - Tick : 0; if (!d.down && d.stage < Last) GetUp(p, d); }
    if (d.pulled && (d.pulled = d.pulled > Tick ? d.pulled - Tick : 0) == 0 && d.stage < Last) Send(p, d, NewsUp, EMOTE_ONESHOT_KNEEL, d.stage == Streets ? Square : d.stage == Retreat ? HallMiddle : Threshold, true);
    if (d.stage < Fallen) Everybody(p, d);
    if (d.stage < Fallen) Guide(p, d); else if (d.guideStep) Dismissed(p, d);
    UpdateShow(p, d);
    if (d.flicker && ++d.flicker > 2) { d.flicker = 0; Dome(p, d); }
    RunScene(p, d);
    switch (d.stage)
    {
        case Barrier: case Horn: case Betrayal:
        {
            // nobody goes through the barrier, from either side
            if (std::hypot(p->GetPositionX() - DomeX, p->GetPositionY() - DomeY) > Inside + 2.0f) { d.mine = true; p->NearTeleportTo(d.good.GetPositionX(), d.good.GetPositionY(), d.good.GetPositionZ(), d.good.GetOrientation()); d.mine = false; Show(p, "Nothing passes the barrier."); }
            else if (std::hypot(p->GetPositionX() - DomeX, p->GetPositionY() - DomeY) < Inside) d.good = p->GetPosition();
            if (d.stage == Barrier && d.in == 4000) Send(p, d, NewsFour, EMOTE_ONESHOT_SALUTE, Square);
            // the light is lit once more when he comes near, in case his client missed the beginning of it
            for (uint32 i = 0; i < 4; ++i) if (Creature* c = Find(p, d.wizards[i])) if (!d.lit[i] && Channels(c) && p->GetDistance(c) < 60.0f) { ObjectGuid const to = c->GetGuidValue(UNIT_FIELD_CHANNEL_OBJECT); d.lit[i] = true; c->SetUInt32Value(UNIT_CHANNEL_SPELL, 0); c->m_Events.AddEventAtOffset([c, to] { if (c->IsAlive()) Channel(c, to); }, 300ms); }
            if ((d.people += Tick) >= 1500) { d.people = 0; uint32 n = 0; for (Soul& s : d.souls) if (s.kind == Folk) ++n; if (n < 44) for (uint8 r : { North, South }) if (urand(0, 9) < 7) Flee(p, d, r, 0.0f); }
            if ((d.relief += Tick) >= 9000)      // others are still trying to reach the city, and they fare no better
            {
                d.relief = 0; std::array<uint32, std::size(Infernals)> n{};
                for (Soul& s : d.souls) if (s.outside && Elf(s)) if (Creature* c = Find(p, s.guid)) if (c->IsAlive()) for (uint32 i = 0; i < n.size(); ++i) if (c->GetExactDist2d(Infernals[i].x, Infernals[i].y) < 40.0f) ++n[i];
                for (uint32 i = 0; i < n.size(); ++i) if (!n[i] && Defended(i)) Outside(p, d, i, false);
            }
            if (d.stage == Barrier && d.spoken == 15 && !d.scene) { Go(d, Horn); d.told = 0; }
            if (d.stage == Horn)
            {
                bool const near = Near(p, SaelhaiAt, 32.0f, 15.0f);
                if (d.in == 3500) Sound(p, SoundHorn);
                if (!near && d.in == 5000) Send(p, d, NewsRider, EMOTE_ONESHOT_POINT, SaelhaiAt);
                if (!near && d.in > 30000 && (d.in - 5000) % 30000 < Tick) { Sound(p, SoundHorn); Send(p, d, NewsHurry, EMOTE_ONESHOT_SHOUT, SaelhaiAt); }
                if (near && d.in >= 5500 && Begin(d, TheBetrayal)) Go(d, Betrayal);
            }
            break;
        }
        case Streets:
        {
            uint32 const cap = std::min<uint32>(24, 18 + d.in / 12000);
            if ((d.wave += Tick) >= 7000 && d.in > 8000) { d.wave = 0; uint32 const n = Demons(p, d); if (n < cap) Wave(p, d, std::min<uint32>(3, cap - n), d.in > 40000); }
            if (d.in < 60000 && (d.people += Tick) >= 1500) { d.people = 0; Flee(p, d, urand(0, 1) ? North : South, 0.25f); }      // they run straight into it
            if (d.scene) break;
            Still(p, d);
            if (!d.square && Near(p, Square, 45.0f, 25.0f)) if (Creature* c = Find(p, d.ysendra)) if (p->GetDistance(c) < 45.0f && c->GetExactDist2d(Square.x, Square.y) < 40.0f) d.square = Begin(d, AtTheSquare);
            if (d.in > 45000 && d.in % 5000 < Tick) d.fury += 0.12f;
            bool const here = Near(p, Square, 60.0f, 25.0f) || d.in > 100000;
            if (here && !d.down && ((d.in > 80000 && d.soldiers <= 9) || d.in > 120000)) StartRetreat(p, d);
            break;
        }
        case Retreat:
            if (d.step == 1 && !d.scene) { d.step = 2; FillTemple(p, d); }
            if ((d.wave += Tick) >= 5000 && d.step == 2) { d.wave = 0; if (Demons(p, d) < 26 && !InTemple(p)) Wave(p, d, 3, true); }
            if (d.in % 25000 < Tick && d.in > Tick && !d.down && !InTemple(p)) Send(p, d, NewsTemple, EMOTE_ONESHOT_POINT, Threshold);
            if (d.step == 2 && !d.down && InTemple(p) && p->GetPositionY() < -5310.0f) StartTemple(p, d);
            break;
        case Temple:
        {
            if (d.closed && !d.burst && !InTemple(p)) { d.mine = true; p->NearTeleportTo(HallMiddle.x, HallMiddle.y, HallMiddle.z, HallMiddle.o); d.mine = false; }
            if (d.step == 0)
            {
                bool all = true; for (Soul& s : d.souls) if (s.mode == Climbs && !Foe(s)) if (Creature* c = Find(p, s.guid)) if (c->IsAlive() && !InTemple(c) && c->GetPositionY() < -5230.0f) all = false;
                if (d.in >= 9000 || (all && d.in >= 2500)) { d.step = 1; Begin(d, ThePillar, [](Player*, Dream& e) { Begin(e, ThePortal); }); }
            }
            if (d.closed && !d.burst && d.in - d.since > 30000) OpenRocks(p, d);
            else if (d.closed && !d.burst && (d.in - d.since) % 6000 < Tick && d.in - d.since > 5000) Shake(p);
            if (d.burst && (d.wave += Tick) >= 6000)
            {
                d.wave = 0; uint32 const cap = 7 + d.saved / 3, n = Demons(p, d);
                for (uint32 i = 0; i < 3 && n + i < cap; ++i) Add(p, d, Demon, AnyDemon(true), 3546.5f + 1.7f * (float(i) - 1.0f), -5292.0f, 109.9f, 4.7f, Climbs, North, int8(i) - 1);
            }
            if (d.opened && d.called < Nineteen && (d.people += Tick) >= 4000)
            {
                d.people = 0;
                for (Soul& s : d.souls) if (s.kind == Folk && s.mode == Cowers) if (Creature* c = Find(p, s.guid)) if (c->IsAlive()) { s.mode = Escapes; c->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0); ++d.called; break; }
            }
            // whoever is killed on the way is not counted, and somebody else takes his place
            if (d.opened && d.saved < Nineteen && d.saved + 0 <= d.called)
            {
                uint32 left = 0; for (Soul& s : d.souls) if (s.kind == Folk && (s.mode == Cowers || s.mode == Escapes)) if (Creature* c = Find(p, s.guid)) if (c->IsAlive()) ++left;
                if (left + d.saved < Nineteen) { Place const& a = Corners[urand(0, 6)]; Add(p, d, Folk, Citizen(), a.x, a.y, a.z, a.o, Cowers); d.called = std::min(d.called, Nineteen - 1); }
            }
            if (d.saved >= Nineteen && !d.scene && d.step < 5) { d.step = 5; Begin(d, CloseIt, LastStand); }
            break;
        }
        case Last:
        {
            if (!d.burst) OpenRocks(p, d);
            if ((d.wave += Tick) >= 2500) { d.wave = 0; if (Demons(p, d) < 16) for (uint32 i = 0; i < 3; ++i) Add(p, d, Demon, AnyDemon(true), 3546.5f + 1.7f * (float(i) - 1.0f), -5300.0f, 109.6f, 4.7f, Climbs, North, int8(i) - 1); }
            bool any = false;
            if (d.in > 7000 && d.in % 1000 < Tick)      // one after the other they go down
            {
                Creature* killer = nullptr; for (Soul& s : d.souls) if (Foe(s)) if (Creature* c = Find(p, s.guid)) if (c->IsAlive() && InTemple(c)) { killer = c; break; }
                Creature* next = nullptr; for (Soul& s : d.souls) if (Elf(s) && s.kind != Captain) if (Creature* c = Find(p, s.guid)) if (c->IsAlive()) { next = c; break; }
                if (!next) next = Find(p, d.ysendra);
                if (next && next->IsAlive()) { any = true; next->SetImmuneToNPC(false); Unit::Kill(killer ? killer : next, next); }
            }
            else any = true;
            if ((!any && d.in > 9000) || d.in > 45000) StartFallen(p, d);
            break;
        }
        case Fallen:
            if (d.in == 2500 || d.in == 4500 || d.in == 6000 || d.in == 7000) { Shake(p); Sound(p, SoundTremor); }
            if (d.in == 3000) { Sound(p, SoundRoar); Show(p, "A roar grows louder and louder. Through the doors comes the sea."); }
            if (d.in == 5500) Sound(p, SoundTide);
            if (d.in == 7500) Black(p, true);
            if (d.in >= 9500) Sink(p, d);
            break;
        case Sinking:
            if (!Near(p, Deep, 25.0f, 25.0f)) { if (d.in > 15000) { d.in = 0; Move(p, d, Deep); } break; }
            p->SetControlled(true, UNIT_STATE_ROOT); TheDead(p, d); Go(d, InTheDeep);
            break;
        case InTheDeep:
            if (p->GetPhaseMask() != DreamPhase) p->SetPhaseMask(DreamPhase, true);
            if (d.in == 2000) { Black(p, false); Begin(d, TheMessage, WakeUp); }
            break;
        case Rising:
            if (!Near(p, TheRuins, 30.0f, 20.0f)) { if (d.in > 15000) { d.in = 0; Move(p, d, TheRuins); } break; }
            End(p, d); AfterTheDream(p);
            break;
        default: break;
    }
}

class cots_memory_player : public PlayerScript
{
public:
    cots_memory_player() : PlayerScript("cots_memory_player", { PLAYERHOOK_ON_UPDATE, PLAYERHOOK_ON_BEFORE_LOGOUT, PLAYERHOOK_ON_BEFORE_TELEPORT }) { }
    void OnPlayerUpdate(Player* p, uint32 diff) override
    {
        if (!p->IsInWorld() || p->IsBeingTeleported()) return;
        Dream* found = p->CustomData.Get<Dream>("children_dream");
        if (!found || found->stage == Nothing) return;
        Dream& d = *found;
        if ((d.timer += diff) < Tick) return;
        d.timer = std::min<uint32>(d.timer - Tick, Tick);
        if (!Taken(p, FallOfEldarath) || !p->IsAlive() || p->GetMapId() != 1) { End(p, d); return; }      // given up, or gone
        Update(p, d);
    }
    void OnPlayerBeforeLogout(Player* p) override { Dream& d = Of(p); if (d.stage == Nothing) return; bool const deep = d.stage > Words; End(p, d); if (deep) Remember(p, KeptDream, 1); }
    bool OnPlayerBeforeTeleport(Player* p, uint32 map, float x, float y, float, float, uint32, Unit*) override
    {
        Dream& d = Of(p);
        if (d.stage != Nothing && !d.mine && (map != 1 || p->GetDistance2d(x, y) > 120.0f)) End(p, d);
        return true;
    }
};
// Nobody dies in a memory of his own: he is struck down.
class cots_memory_unit : public UnitScript
{
public:
    cots_memory_unit() : UnitScript("cots_memory_unit", true, { UNITHOOK_ON_DAMAGE }) { }
    void OnDamage(Unit*, Unit* victim, uint32& damage) override
    {
        Player* p = victim ? victim->ToPlayer() : nullptr;
        if (!p || !damage) return;
        Dream* d = p->CustomData.Get<Dream>("children_dream");
        if (!d || d->stage <= Words) return;
        if (d->down || d->stage >= Fallen) { damage = 0; return; }
        if (damage >= p->GetHealth()) { damage = p->GetHealth() > 1 ? p->GetHealth() - 1 : 0; d->struck = true; }
    }
};
}

bool Cots::Dreaming(Player* p) { Dream* d = p->CustomData.Get<Dream>("children_dream"); return d && d->stage != Nothing; }
bool Cots::DreamBegins(Player* p)
{
    Dream& d = Of(p);
    if (d.stage != Nothing || !Open(p, FallOfEldarath) || p->IsInCombat() || !p->IsAlive() || !Near(p, TheRuins, 20.0f, 10.0f)) return false;
    SpeakWords(p, d);
    return true;
}
bool Cots::ClickDream(Player* p, Creature* c)
{
    Dream& d = Of(p);
    for (uint32 i = 0; i < 4; ++i)
    {
        if (d.wizards[i] != c->GetGUID() || !Early(d.stage)) continue;
        if (d.stage == Barrier) Tell(p, c, EMOTE_ONESHOT_NONE, false, OfTheFour[i]);      // the hands stay up
        if (!(d.spoken & (1u << i))) { d.spoken |= 1u << i; c->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP); Credit(p, CreditFour, 4); }
        return true;
    }
    return true;
}
void AddSC_cots_memory() { new cots_dream(); new cots_memory_player(); new cots_memory_unit(); }
