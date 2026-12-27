// Children of the Sun, Dire Maul: Cyssa at the garden gate and at the king's body, Lorekeeper Lydros, the steel in Onyxia's fire, and the dawn at the pavilion.
#include "cots_dire_maul.h"
#include "cots_common.h"
#include "AllCreatureScript.h"
#include "AllSpellScript.h"
#include "Bag.h"
#include "Config.h"
#include "GameObject.h"
#include "GameTime.h"
#include "ItemScript.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellInfo.h"

namespace
{
using namespace Cots;
constexpr uint32 Tick = 500, TeleportFlash = 41232, LairMap = 249, HallsMap = 429;
constexpr float SeeFar = 110.0f, SeeHigh = 50.0f, AwayFrom = 35.0f;
constexpr bool Does = true, Says = false;
constexpr Place Gate{ 1, -3747.1926f, 932.25555f, 161.01866f, 2.8829887f }, LairDoor{ 1, -4710.191f, -3734.9893f, 54.81677f, 0.82581013f };
constexpr Place Platform{ HallsMap, 790.332f, 484.17572f, 37.318184f, 3.15725f }, HallBelow{ HallsMap, 733.09607f, 482.99582f, 28.182552f, 6.2792077f };
constexpr Place DawnCyssa{ 1, -4123.7725f, 111.21838f, 75.80008f, 5.800772f }, DawnCaelynn{ 1, -4121.495f, 114.75448f, 75.80008f, 5.6358404f }, DawnNemeth{ 1, -4125.9995f, 106.47586f, 75.80008f, 6.118849f };
constexpr float TowardDireMaul = 1.17f;

struct State;
struct Actor { uint32 entry; Place at; uint32 emote; SheathState hands; bool (*wanted)(Player*); };
enum Slots : uint32 { SlotGate, SlotLair, SlotDawnCyssa, SlotDawnCaelynn, SlotDawnNemeth, ActorCount, SlotCourt = ActorCount, SlotOgres, SlotCount = SlotOgres + 3 };
constexpr uint32 SpawnOf = 10000000;
struct Line { uint32 who, wait, emote; bool action; char const* text; void (*also)(Player*, State&) = nullptr; uint32 to = 0; };      // to: whom he speaks to, where it isn't whoever spoke before him
struct State : DataMap::Base
{
    uint32 timer = 0;
    bool fresh = true;
    std::array<ObjectGuid, SlotCount> cast{};
    std::set<uint32> left;                          // quests whose people have gone from the hut
    bool handedWeb = false, kingWasDead = false; uint32 king = 0;      // 1: he has fallen, 2: they are kneeling
    Line const* scene = nullptr; std::size_t lines = 0, next = 0; uint32 wait = 0; void (*after)(Player*, State&) = nullptr;
    ObjectGuid onyxia, steel, glow; bool hot = false, tooLate = false;
    bool dawn = false, sky = false; std::vector<ObjectGuid> lights;
};
State& Of(Player* p) { return *p->CustomData.GetDefault<State>("children_dire_maul"); }
uint32 Count(Player* p, uint32 quest, uint32 credit) { return p->GetReqKillOrCastCurrentCount(quest, int32(credit)); }

// ---- who waits where
Actor const Actors[ActorCount] = {
    { CyssaGate, Gate, EMOTE_STATE_READY1H, SHEATH_STATE_MELEE, [](Player* p) { return Open(p, TheWildshaper); } },
    { CyssaLair, LairDoor, 0, SHEATH_STATE_UNARMED, [](Player* p) { return Taken(p, DragonfireAndSteel); } },
    { CyssaDawn, DawnCyssa, 0, SHEATH_STATE_MELEE, [](Player* p) { return Taken(p, QuelSerrar); } },
    { CaelynnDawn, DawnCaelynn, 0, SHEATH_STATE_MELEE, [](Player* p) { return Taken(p, QuelSerrar); } },
    { NemethDawn, DawnNemeth, 0, SHEATH_STATE_RANGED, [](Player* p) { return Taken(p, QuelSerrar); } } };
void UpdateActors(Player* p, State& s)
{
    for (uint32 i = 0; i < ActorCount; ++i)
    {
        Actor const& a = Actors[i];
        Creature* have = Find(p, s.cast[i]);
        if (!have) s.cast[i].Clear();
        if (a.wanted(p) && p->IsAlive() && Near(p, a.at, SeeFar, SeeHigh))
        {
            if (have) continue;
            Creature* c = Call(p, a.entry, a.at.x, a.at.y, a.at.z, a.at.o);
            if (!c) continue;
            s.cast[i] = c->GetGUID(); c->SetSheath(a.hands);
            if (a.emote) c->SetUInt32Value(UNIT_NPC_EMOTESTATE, a.emote);
        }
        else if (have && !(p->IsAlive() && p->GetMapId() == a.at.map && p->GetDistance2d(have) < AwayFrom + 10.0f)) Remove(p, s.cast[i]);      // not before his eyes
    }
}

// ---- what is said
constexpr Line DaughterOfQuelThalas[] = {
    { SpawnOf + SpawnCyssaHut, 2500, EMOTE_ONESHOT_TALK, Says, "Whatever she became, she was a daughter of Quel'Thalas." },
    { SpawnOf + SpawnCaelynnHut, 5000, EMOTE_ONESHOT_TALK, Says, "Then she shall be buried as one." },
    { SpawnOf + SpawnCyssaHut, 4500, EMOTE_ONESHOT_YES, Says, "I will see to it." } };
void CyssaArrives(Player* p, State& s)
{
    if (Creature* c = Call(p, CyssaCourt, Platform.x, Platform.y, Platform.z, Platform.o)) { s.cast[SlotCourt] = c->GetGUID(); c->SetSheath(SHEATH_STATE_MELEE); c->CastSpell(c, TeleportFlash, true); }
}
constexpr uint32 Nobody = 1000;
constexpr Line TheNextKing[] = {
    { Nobody, 16000, 0, Does, nullptr, CyssaArrives },      // Blizzard's own Mizzle has finished by then
    { SlotOgres, 4000, EMOTE_ONESHOT_NONE, Says, "Old king dead! What new king want?" },
    { SlotCourt, 4500, EMOTE_ONESHOT_POINT, Says, "Remain in your halls. No Gordok sets foot in the western quarter until we have left it." },
    { SlotOgres, 6500, EMOTE_ONESHOT_NONE, Says, "Yes, boss." },
    { SlotCourt, 4000, EMOTE_ONESHOT_NONE, Says, "His body is still warm." } };
constexpr Line AtHisDesk[] = {
    { Lydros, 500, EMOTE_ONESHOT_TALK, Says, "This volume has been missing for ages. You could have sold it for a fortune. You have brought it home." },
    { Lydros, 8000, EMOTE_ONESHOT_TALK, Says, "Three pieces remain, unheated and untreated. No dragon will enchant them willingly for a mortal. You must take by force what used to be granted as a gift. The brood mother of the Black Flight would serve the purpose." } };
// twelve movements, one after the other
void TwelveForms(Player* p, State& s)
{
    Creature* c = Find(p, s.cast[SlotDawnCyssa]);
    if (!c) return;
    static constexpr uint32 forms[] = { EMOTE_ONESHOT_ATTACK1H, EMOTE_ONESHOT_SPECIALATTACK1H, EMOTE_ONESHOT_ATTACK1H, EMOTE_ONESHOT_PARRY_SHIELD, EMOTE_ONESHOT_ATTACK1H, EMOTE_ONESHOT_SPECIALATTACK1H, EMOTE_ONESHOT_ATTACK1H, EMOTE_ONESHOT_ATTACK1H, EMOTE_ONESHOT_PARRY_SHIELD, EMOTE_ONESHOT_SPECIALATTACK1H, EMOTE_ONESHOT_ATTACK1H, EMOTE_ONESHOT_SALUTE };
    c->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY1H);
    for (uint32 i = 0; i < 12; ++i)
        c->m_Events.AddEventAtOffset([c, i] { if (i == 11) c->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0); c->HandleEmoteCommand(forms[i]); }, Milliseconds(800 + 1400 * i));
}
void StonesShine(Player* p, State& s)
{
    static constexpr float round[][2] = { { 9.0f, 0.8f }, { 9.0f, 2.4f }, { 9.0f, 3.9f }, { 9.0f, 5.5f } };
    for (auto const& r : round)
    {
        float const x = DawnCyssa.x + r[0] * std::cos(r[1]), y = DawnCyssa.y + r[0] * std::sin(r[1]);
        if (GameObject* g = p->SummonGameObject(WhiteLight, x, y, Floor(p, x, y, DawnCyssa.z), 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 5, false)) s.lights.push_back(g->GetGUID());
    }
}
void TurnToTheTerraces(Player* p, State& s) { if (Creature* c = Find(p, s.cast[SlotDawnNemeth])) { c->SetFacingTo(TowardDireMaul); c->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY_BOW); } }
void OneArrow(Player* p, State& s) { if (Creature* c = Find(p, s.cast[SlotDawnNemeth])) { c->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0); c->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK_BOW); } }
constexpr Line AtDawn[] = {
    { SlotDawnCyssa, 5000, EMOTE_ONESHOT_NONE, Does, "Cyssa performs the twelve forms of the sword without a single error. The blade rings in the still air.", TwelveForms },
    { SlotDawnCaelynn, 20000, EMOTE_ONESHOT_SPELL_CAST_OMNI, Does, "Caelynn raises the staff. The old stones of the pavilion shine white for the length of a breath.", StonesShine },
    { SlotDawnNemeth, 8000, EMOTE_ONESHOT_NONE, Does, "Nemeth draws the bow, and looses one arrow toward the western terraces.", TurnToTheTerraces },
    { Nobody, 2500, 0, Does, nullptr, OneArrow },
    { SlotDawnNemeth, 3000, EMOTE_ONESHOT_NONE, Says, "For Illyanna Ravenoak. May she rest.", nullptr, Nobody } };

Creature* Who(Player* p, State& s, uint32 who)
{
    if (who >= SpawnOf) return Spawned(p, who - SpawnOf);
    if (who == Lydros) return p->FindNearestCreature(Lydros, 60.0f, true);
    return who < SlotCount ? Find(p, s.cast[who]) : nullptr;
}
template <std::size_t N> bool Begin(State& s, Line const (&l)[N], void (*after)(Player*, State&) = nullptr)
{
    if (s.scene) return false;
    s.scene = l; s.lines = N; s.next = 0; s.wait = l[0].wait; s.after = after;
    return true;
}
void RunScene(Player* p, State& s)
{
    if (!s.scene) return;
    if (s.wait > Tick) { s.wait -= Tick; return; }
    if (s.next < s.lines)
    {
        Line const& l = s.scene[s.next];
        if (l.also) l.also(p, s);
        if (l.text) if (Creature* c = Who(p, s, l.who); c && p->GetDistance(c) < 160.0f)
        {
            if (!l.action && l.to != Nobody)
            {
                int const k = Partner(s.scene, s.lines, s.next, [](Line const& x) { return x.who; });
                Creature* he = l.to ? Who(p, s, l.to) : k >= 0 ? Who(p, s, s.scene[k].who) : nullptr;
                TurnTo(c, he ? static_cast<WorldObject*>(he) : p); if (he) TurnTo(he, c);
            }
            Tell(p, c, Gesture(l.emote, l.action, l.text), l.action, l.text);
        }
        if (++s.next < s.lines) { s.wait = s.scene[s.next].wait; return; }
        if (s.after) { s.wait = 3500; return; }      // the last words are heard before anything follows from them
    }
    s.scene = nullptr;
    if (auto then = s.after) { s.after = nullptr; then(p, s); }
}

// ---- 96: the king is dead
void TheyRise(Player* p, State& s)
{
    if (Creature* c = Find(p, s.cast[SlotCourt])) { c->CastSpell(c, TeleportFlash, true); c->DespawnOrUnsummon(900ms); }
    s.cast[SlotCourt].Clear();
    for (uint32 i = SlotOgres; i < SlotCount; ++i) { if (Creature* c = Find(p, s.cast[i])) { c->SetStandState(UNIT_STAND_STATE_STAND); c->DespawnOrUnsummon(20s); } s.cast[i].Clear(); }
    s.king = 0;
}
void UpdateKing(Player* p, State& s)
{
    if (!Taken(p, KingAmongOgres)) { s.kingWasDead = false; if (s.king == 1) s.king = 0; return; }
    bool const dead = Count(p, KingAmongOgres, KingGordok) > 0 || Ready(p, KingAmongOgres);
    if (dead && !s.kingWasDead && !s.fresh) s.king = 1;
    s.kingWasDead = dead;
    if (s.king != 1 || s.scene || !p->IsAlive() || p->IsInCombat() || !Near(p, Platform, 75.0f, 25.0f)) return;
    s.king = 2;
    static constexpr float row[][2] = { { 0.0f, 0.0f }, { -2.5f, 4.5f }, { -2.5f, -4.5f } };
    for (uint32 i = 0; i < 3; ++i)
        if (Creature* c = Call(p, KneelingOgre, HallBelow.x + row[i][0], HallBelow.y + row[i][1], HallBelow.z, HallBelow.o)) { c->SetStandState(UNIT_STAND_STATE_KNEEL); s.cast[SlotOgres + i] = c->GetGUID(); }
    Begin(s, TheNextKing, TheyRise);
}

// ---- 102: the lorekeeper hands over the steel
void TheSteel(Player* p, State&)
{
    if (!Open(p, TheLorekeeper) || p->HasItemCount(UnfiredSteel, 1) || !p->HasItemCount(FororsCompendium, 1)) return;
    if (!p->FindNearestCreature(Lydros, 40.0f, true)) return;
    p->DestroyItemCount(FororsCompendium, 1, true);      // its place in the bag is free now
    if (!p->AddItem(UnfiredSteel, 1)) p->AddItem(FororsCompendium, 1);
}

// ---- 103: the steel in her fire
void TakeUp(Player* p, State& s)
{
    for (ObjectGuid* g : { &s.steel, &s.glow }) { if (*g && p->IsInWorld()) if (GameObject* o = ObjectAccessor::GetGameObject(*p, *g)) o->Delete(); g->Clear(); }
    s.hot = false;
}
GameObject* Put(Player* p, uint32 entry, float x, float y, float z, float o) { return p->SummonGameObject(entry, x, y, z, o, 0.0f, 0.0f, std::sin(o / 2), std::cos(o / 2), 1800, false); }
Creature* TheBroodMother(Player* p, State& s)
{
    Creature* c = Find(p, s.onyxia);
    if (c) return c;
    c = p->FindNearestCreature(OnyxiaOfOld, 250.0f, true);
    if (!c) c = p->FindNearestCreature(Onyxia, 250.0f, true);
    if (c) s.onyxia = c->GetGUID(); else s.onyxia.Clear();
    return c;
}
void UpdateOnyxia(Player* p, State& s)
{
    if (p->GetMapId() != LairMap || !Open(p, DragonfireAndSteel)) { if (s.steel) TakeUp(p, s); s.onyxia.Clear(); s.tooLate = false; return; }
    Creature* c = TheBroodMother(p, s);
    if (!c) return;
    bool const heated = Count(p, DragonfireAndSteel, CreditHeated) > 0;
    if (!c->IsAlive())
    {
        if (!heated && s.hot) p->KilledMonsterCredit(CreditHeated);      // it stood glowing in the ground when she fell
        if (heated || s.hot) { TakeUp(p, s); Show(p, "You drive the glowing steel into her body. Her blood hisses, and the metal turns dark."); p->KilledMonsterCredit(CreditQuenched); }
        else if (!s.tooLate) { s.tooLate = true; TakeUp(p, s); Show(p, "Onyxia is dead, and the steel has remained cold. Come back when she has returned."); }
        return;
    }
    s.tooLate = false;
    if (s.steel && !c->IsInCombat()) TakeUp(p, s);        // she has gone back to sleep: once more from the beginning
}
void Heat(Player* p, State& s)
{
    GameObject* cold = s.steel ? ObjectAccessor::GetGameObject(*p, s.steel) : nullptr;
    if (!cold || s.hot) return;
    float const x = cold->GetPositionX(), y = cold->GetPositionY(), z = cold->GetPositionZ(), o = cold->GetOrientation();
    TakeUp(p, s);
    if (GameObject* g = Put(p, GlowingSteel, x, y, z, o)) { s.steel = g->GetGUID(); s.hot = true; }
    if (GameObject* g = Put(p, SteelGlow, x, y, z, o)) s.glow = g->GetGUID();
    Show(p, "Her fire has struck the steel, and it glows. Draw it out of the ground!");
}
// The ways across the lair on which she breathes from above. Both games, the present one and Individual Progression's, use the same spells.
struct Lane { uint32 there, back; float ax, ay, bx, by; };
constexpr Lane Lanes[] = { { 17086, 18351, -64.5f, -214.9f, 22.9f, -217.2f }, { 18576, 18609, -31.5f, -250.1f, -29.5f, -180.6f }, { 18564, 18584, -63.5f, -240.1f, 6.9f, -180.2f }, { 18596, 18617, -59.8f, -190.8f, 10.2f, -247.9f } };
constexpr uint32 FlameBreath = 18435;
class cots_dragonfire : public AllSpellScript
{
public:
    cots_dragonfire() : AllSpellScript("cots_dragonfire", { ALLSPELLHOOK_ON_CAST }) { }
    void OnSpellCast(Spell*, Unit* caster, SpellInfo const* spell, bool) override
    {
        if (!caster || !spell || caster->GetMapId() != LairMap || (caster->GetEntry() != Onyxia && caster->GetEntry() != OnyxiaOfOld)) return;
        Lane const* lane = nullptr;
        for (Lane const& l : Lanes) if (spell->Id == l.there || spell->Id == l.back) lane = &l;
        if (!lane && spell->Id != FlameBreath) return;
        for (auto const& ref : caster->GetMap()->GetPlayers())
        {
            Player* p = ref.GetSource();
            if (!p || !Open(p, DragonfireAndSteel)) continue;
            State& s = Of(p); GameObject* g = s.steel && !s.hot ? ObjectAccessor::GetGameObject(*p, s.steel) : nullptr;
            if (!g) continue;
            bool hit;
            if (lane)
            {
                float const dx = lane->bx - lane->ax, dy = lane->by - lane->ay;
                hit = std::abs(dx * (g->GetPositionY() - lane->ay) - dy * (g->GetPositionX() - lane->ax)) / std::hypot(dx, dy) < 15.0f;
            }
            else hit = caster->GetExactDist2d(g) < 50.0f && caster->HasInArc(float(M_PI) / 2.2f, g);
            if (hit) Heat(p, s);
        }
    }
};
class cots_unfired_steel : public ItemScript
{
public:
    cots_unfired_steel() : ItemScript("cots_unfired_steel") { }
    bool OnUse(Player* p, Item* item, SpellCastTargets const& /*targets*/) override
    {
        p->SendEquipError(EQUIP_ERR_NONE, item);      // frees the item button on the client
        if (!Open(p, DragonfireAndSteel) || !p->IsAlive()) return true;
        if (p->GetMapId() != LairMap) { Show(p, "The steel has to be planted before Onyxia, in her lair."); return true; }
        if (Count(p, DragonfireAndSteel, CreditHeated)) { Show(p, "The steel is glowing already. Slay her."); return true; }
        State& s = Of(p); Creature* c = TheBroodMother(p, s);
        if (!c || !c->IsAlive() || !c->IsInCombat() || p->GetDistance2d(c) > 120.0f) { Show(p, "Without her anger there is no fire. Wait until she fights."); return true; }
        if (s.hot) { Show(p, "The steel glows in the ground. Draw it out!"); return true; }
        TakeUp(p, s);
        float const o = p->GetOrientation(), x = p->GetPositionX() + 1.5f * std::cos(o), y = p->GetPositionY() + 1.5f * std::sin(o);
        if (GameObject* g = Put(p, ColdSteel, x, y, Floor(p, x, y, p->GetPositionZ()), o)) { s.steel = g->GetGUID(); p->HandleEmoteCommand(EMOTE_ONESHOT_KNEEL); Show(p, "The steel stands in the ground. Stay clear of it until her fire strikes."); }
        return true;
    }
};
class cots_steel : public GameObjectScript
{
public:
    cots_steel() : GameObjectScript("cots_steel") { }
    bool OnGossipHello(Player* p, GameObject* g) override
    {
        State& s = Of(p);
        if (g->GetGUID() != s.steel || !s.hot || !Open(p, DragonfireAndSteel)) { if (Open(p, DragonfireAndSteel)) Show(p, "This steel belongs to somebody else."); return true; }
        p->HandleEmoteCommand(EMOTE_ONESHOT_KNEEL); TakeUp(p, s);
        p->KilledMonsterCredit(CreditHeated); Show(p, "The metal has taken up her fire. Slay her while the heat holds!");
        return true;
    }
};

// ---- 104: this player's sky, and nobody else's. It goes back to the true hour when he leaves.
// Taken from The Ashes of Lordaeron 5.0.4 (Until Nightfall). A server with TimeIsTime has its own day and tells the client only at login, so its time is worked out here as it does it.
void Clock(Player* p, int32 minute, float pace = 1.0f)
{
    time_t now = time_t(GameTime::GetGameTime().count()); float speed = pace;
    if (minute < 0 && sConfigMgr->GetOption<bool>("TimeIsTime.Enable", false, false))
    {
        speed = sConfigMgr->GetOption<float>("TimeIsTime.SpeedRate", 1.0f, false);
        time_t const up = time_t(GameTime::GetUptime().count()), start = time_t(sConfigMgr->GetOption<int32>("TimeIsTime.TimeStart", 0, false));
        now = start > 0 ? start + time_t(sConfigMgr->GetOption<float>("TimeIsTime.HourOffset", 0.0f, false) * 3600.0f) : now - up + time_t(double(up) * speed);
    }
    if (minute >= 0)
    {
        std::tm t{}; localtime_r(&now, &t);
        t.tm_hour = minute / 60; t.tm_min = minute % 60; t.tm_isdst = -1; now = std::mktime(&t);
    }
    WorldPacket data(SMSG_LOGIN_SETTIMESPEED, 4 + 4 + 4);
    data.AppendPackedTime(now); data << float(0.01666667f * speed); data << uint32(0);
    p->SendDirectMessage(&data);
}
constexpr int32 BeforeSunrise = 5 * 60 + 5, Sunrise = 6 * 60 + 20;
void SunHasRisen(Player* p, State& s)
{
    s.lights.clear(); Clock(p, Sunrise);
    if (Open(p, QuelSerrar)) p->KilledMonsterCredit(CreditDawn);
}
void UpdateDawn(Player* p, State& s)
{
    if (s.sky && !Near(p, DawnCyssa, 90.0f, 60.0f)) { s.sky = false; Clock(p, -1); }
    if (!Taken(p, QuelSerrar)) { s.dawn = false; return; }
    bool const near = p->IsAlive() && Near(p, DawnCyssa, 28.0f, 12.0f);
    if (Ready(p, QuelSerrar)) { if (near && !s.sky) { s.sky = true; Clock(p, Sunrise); } return; }
    if (s.scene == AtDawn && !Near(p, DawnCyssa, 60.0f, 30.0f)) { s.scene = nullptr; s.after = nullptr; s.dawn = false; }      // he has gone: they begin again
    if (s.dawn || !near || p->IsInCombat() || !Find(p, s.cast[SlotDawnCyssa]) || !Find(p, s.cast[SlotDawnCaelynn]) || !Find(p, s.cast[SlotDawnNemeth])) return;
    if (!Begin(s, AtDawn, SunHasRisen)) return;
    s.dawn = s.sky = true; Clock(p, BeforeSunrise, 105.0f);      // an hour and a quarter in the time the scene takes
}

// ---- the hut at Camp Mojache
void UpdateHut(Player* p, State& s)
{
    bool const web = Done(p, InBetterHands);
    if (web && !s.handedWeb && !s.fresh) Begin(s, DaughterOfQuelThalas);
    s.handedWeb = web;
    struct Leaves { uint32 quest; bool now; };
    for (Leaves const& l : { Leaves{ TheWildshaper, Open(p, TheWildshaper) && Done(p, FallenGarden) }, Leaves{ DragonfireAndSteel, Open(p, DragonfireAndSteel) }, Leaves{ QuelSerrar, Taken(p, QuelSerrar) } })
    {
        if (!l.now) { s.left.erase(l.quest); continue; }
        if (s.left.count(l.quest)) continue;
        Creature* c = Spawned(p, SpawnCyssaHut);
        if (s.fresh || !c || p->GetDistance(c) > AwayFrom) s.left.insert(l.quest);      // behind his back, not before his eyes
    }
    for (uint32 g : { uint32(SpawnCaelynnHut), uint32(SpawnCyssaHut), uint32(SpawnNemethHut) })
        if (Creature* c = Spawned(p, g)) if (p->IsWithinDist(c, 120.0f) && p->HaveAtClient(c) != p->CanSeeOrDetect(c, false, true)) p->UpdateVisibilityOf(c);
}

void Clear(Player* p, State& s)
{
    for (ObjectGuid& g : s.cast) Remove(p, g);
    TakeUp(p, s); s.onyxia.Clear();
    if (s.sky) { s.sky = false; Clock(p, -1); }
    s.lights.clear(); s.scene = nullptr; s.after = nullptr; s.dawn = false; s.fresh = true;
    if (s.king == 2) s.king = 0;
}
class cots_dire_maul_player : public PlayerScript
{
public:
    cots_dire_maul_player() : PlayerScript("cots_dire_maul_player", { PLAYERHOOK_ON_UPDATE, PLAYERHOOK_ON_BEFORE_LOGOUT, PLAYERHOOK_ON_BEFORE_TELEPORT }) { }
    void OnPlayerUpdate(Player* p, uint32 diff) override
    {
        if (!p->IsInWorld() || p->GetTeamId(true) != TEAM_HORDE || p->IsBeingTeleported()) return;
        State& s = Of(p);
        if ((s.timer += diff) < Tick) return;
        s.timer = std::min<uint32>(s.timer - Tick, Tick);
        UpdateHut(p, s);
        UpdateActors(p, s);
        UpdateKing(p, s);
        UpdateOnyxia(p, s);
        UpdateDawn(p, s);
        RunScene(p, s);
        s.fresh = false;
    }
    void OnPlayerBeforeLogout(Player* p) override { Clear(p, Of(p)); }
    bool OnPlayerBeforeTeleport(Player* p, uint32 map, float x, float y, float, float, uint32, Unit*) override
    {
        if (p->GetMapId() != map || p->GetDistance2d(x, y) > 120.0f) Clear(p, Of(p));      // a short step (a blink, a door) ends nothing
        return true;
    }
};
// Lorekeeper Lydros is handed the book.
class cots_dire_maul_all : public AllCreatureScript
{
public:
    cots_dire_maul_all() : AllCreatureScript("cots_dire_maul_all") { }
    bool CanCreatureGossipHello(Player* p, Creature* c) override
    {
        if (c->GetEntry() != Lydros || !Open(p, TheLorekeeper) || p->HasItemCount(UnfiredSteel, 1)) return false;
        State& s = Of(p);
        if (s.scene || !p->HasItemCount(FororsCompendium, 1)) return s.scene == AtHisDesk;
        c->SetFacingToObject(p); Begin(s, AtHisDesk, TheSteel);
        return true;
    }
};
}

bool Cots::SeenDireMaul(Player const* seer, uint32 entry)
{
    if (entry < CaelynnHut || entry > NemethHut) return true;
    Player* p = const_cast<Player*>(seer);
    if (p->GetTeamId(true) != TEAM_HORDE) return true;
    State& s = Of(p);
    return !s.left.count(QuelSerrar) && (entry != CyssaHut || (!s.left.count(TheWildshaper) && !s.left.count(DragonfireAndSteel)));
}
void AddSC_cots_dire_maul() { new cots_dire_maul_player(); new cots_dire_maul_all(); new cots_dragonfire(); new cots_unfired_steel(); new cots_steel(); }
