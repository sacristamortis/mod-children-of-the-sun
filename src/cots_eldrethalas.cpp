// Children of the Sun, three scenes of Dire Maul. The places are the author's (GPS table, 29 December 2026).
//
// 94: Cyssa and the player hold the garden gate. Each player has the scene for himself.
// 157: Caelynn comes to the stairs of the Athenaeum. She is there for the whole group, and what happens between her and Kalendris is in her own script.
// 181: the last evening of Eldre'Thalas. The player lives it alone, in a phase of his own (bit 32 of map 429), where nobody else is in the Athenaeum.
#include "cots_eldrethalas.h"
#include "cots_common.h"
#include "cots_dire_maul.h"
#include "cots_azshara.h"
#include "AllCreatureScript.h"
#include "GameObject.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellAuras.h"
#include "TemporarySummon.h"
#include "UnitScript.h"

namespace
{
using namespace Cots;
constexpr uint32 Tick = 500, OwnPhase = 32, Halls = 429;
constexpr uint32 TeleportFlash = 41232, GhostVisual = 22650, ArcaneBurst = 35426, Quake = 33271, BigLight = 9700155;
constexpr uint32 Glass = 13612;
constexpr bool Does = true, Says = false;
constexpr uint32 TextAncient = 9700009, TextSorendil = 9700010, TextArcanist = 9700011;
constexpr uint32 FeastMusic = 9794, DarkMusic = 6075, AfterMusic = 6074;

using Way = std::vector<Position>;
uint32 Count(Player* p, uint32 quest, uint32 credit) { return p->GetReqKillOrCastCurrentCount(quest, int32(credit)); }
void Giver(Player* p, Creature* c, uint32 flags)
{
    if (!c || (c->GetNpcFlags() & (UNIT_NPC_FLAG_QUESTGIVER | UNIT_NPC_FLAG_GOSSIP)) == flags) return;
    c->RemoveNpcFlag(UNIT_NPC_FLAG_QUESTGIVER | UNIT_NPC_FLAG_GOSSIP); if (flags) c->SetNpcFlag(NPCFlags(flags));
    if (flags & UNIT_NPC_FLAG_QUESTGIVER) p->PlayerTalkClass->SendQuestGiverStatus(uint8(p->GetQuestDialogStatus(c)), c->GetGUID());
}

// ======================================================================= 94, the garden gate
constexpr Place GateHers{ 1, -3789.8894f, 935.6409f, 161.02612f, 6.265211f }, GateMouth{ 1, -3743.2817f, 934.4752f, 161.00978f, 3.167874f }, GateDead{ 1, -3776.0754f, 934.8601f, 161.02103f, 3.1482391f };
constexpr float DeadLie[][3] = { { 1.5f, -2.4f, 0.4f }, { -1.2f, 1.9f, 2.6f }, { 4.4f, 1.2f, 5.1f }, { 3.8f, -1.6f, 1.7f }, { 7.0f, 2.7f, 3.4f }, { 8.2f, -2.6f, 0.9f } };
// the short way out of the garden, through the broken wall: there she waits for him, and leads him to the gate (the author's points, 29 December 2026)
constexpr Place MeetsAt{ 1, -3649.3633f, 967.157f, 149.63742f, 4.712377f };
Way const ToTheGate = { { -3665.7515f, 976.98486f, 148.46439f, 0 }, { -3685.5234f, 986.648f, 148.75978f, 0 }, { -3717.1345f, 981.38684f, 150.48854f, 0 }, { -3737.3938f, 978.015f, 149.90419f, 0 }, { -3767.8079f, 984.1362f, 149.38083f, 0 },
    { -3780.0508f, 984.1619f, 149.34415f, 0 }, { -3782.573f, 976.88794f, 151.6832f, 0 }, { -3786.1123f, 957.3255f, 160.98572f, 0 }, { -3789.37f, 940.09076f, 161.02606f, 0 }, { GateHers.x, GateHers.y, GateHers.z, GateHers.o } };
enum GateStage : uint32 { GateQuiet, GateMeets, GateLeads, GateGreets, GateWave, GatePause, GateTurns, GateLast, GateFarewell };
struct Coming { uint32 entry, in; float side; bool his; };      // his: he goes for the player, not for Cyssa
Coming const Waves[][6] = {
    { { GateSatyr, 0, 0.0f, true }, { GateSatyr, 0, 2.2f, false }, { GateSatyr, 0, -2.2f, true }, { GateSatyr, 1500, 0.0f, false } },
    { { GateSatyr, 0, 0.0f, false }, { GateSatyr, 0, 2.2f, true }, { GateSatyr, 0, -2.2f, false }, { GateFelsworn, 2000, 1.6f, true }, { GateFelsworn, 2000, -1.6f, false } },
    { { Warleader, 0, 0.0f, false }, { GateSatyr, 1500, 2.2f, true }, { GateSatyr, 1500, -2.2f, true }, { GateSatyr, 3000, 1.6f, false }, { GateSatyr, 3000, -1.6f, false } } };
struct Gate : DataMap::Base
{
    uint32 timer = 0, now = 0, stage = GateQuiet, since = 0, wave = 0, came = 0, step = 0, leg = 0; bool his[8]{}, led = false, knows = false;      // led: she has brought him here; knows: he has been at the gate, so she waits for him there
    ObjectGuid cyssa, tree; std::array<ObjectGuid, 6> dead{}; std::array<ObjectGuid, 6> foes{};
};
Gate& GateOf(Player* p) { return *p->CustomData.GetDefault<Gate>("children_gate"); }
void Enter(Gate& g, uint32 stage) { g.stage = stage; g.since = g.now; g.step = 0; }
void Say(Player* p, Creature* c, WorldObject* to, uint32 emote, char const* text, bool action = false) { if (!c) return; if (to && !c->isMoving() && !c->GetVictim()) c->SetFacingToObject(to); Tell(p, c, emote, action, ForPlayer(p, text)); }
void GateCalm(Player* p, Gate& g)
{
    Creature* c = Find(p, g.cyssa);
    if (!c) return;
    c->CombatStop(true); c->GetThreatMgr().ClearAllThreat(); c->SetImmuneToNPC(true); c->SetFaction(c->GetCreatureTemplate()->faction); c->SetStandState(UNIT_STAND_STATE_STAND); c->SetReactState(REACT_PASSIVE);
    c->GetMotionMaster()->Clear(); c->GetMotionMaster()->MoveIdle();
    if (c->GetExactDist2d(GateHers.x, GateHers.y) > 1.5f) Walk(c, GateHers.x, GateHers.y, GateHers.z, GateHers.o, true);
}
void GateReset(Player* p, Gate& g) { for (ObjectGuid& f : g.foes) Remove(p, f); Remove(p, g.tree); GateCalm(p, g); g.wave = g.came = 0; Enter(g, GateQuiet); }
void GateClear(Player* p, Gate& g) { for (ObjectGuid& f : g.foes) Remove(p, f); for (ObjectGuid& f : g.dead) Remove(p, f); Remove(p, g.tree); Remove(p, g.cyssa); g.wave = g.came = 0; Enter(g, GateQuiet); }
Creature* FoeComes(Player* p, Gate& g, uint32 i, Coming const& k, bool holds)
{
    Creature* c = Call(p, k.entry, GateMouth.x, GateMouth.y + k.side, GateMouth.z, GateMouth.o);
    if (!c) return nullptr;
    g.foes[i] = c->GetGUID(); g.his[i] = k.his; c->SetVisibilityDistanceOverride(VisibilityDistanceType::Large);
    if (holds) { c->SetReactState(REACT_PASSIVE); c->SetImmuneToAll(true); } else c->SetImmuneToNPC(false);
    return c;
}
// whoever has nobody to fight is sent at somebody again
void GateDrives(Player* p, Gate& g)
{
    Creature* cyssa = Find(p, g.cyssa);
    bool const she = cyssa && cyssa->getStandState() == UNIT_STAND_STATE_STAND && g.stage != GateTurns;
    for (uint32 i = 0; i < g.foes.size(); ++i)
    {
        Creature* c = Find(p, g.foes[i]);
        if (!c || !c->IsAlive() || c->IsImmuneToPC() || c->GetVictim()) continue;
        // first through the hall, and then at them: from too far away they would give up at once
        if (c->IsInEvadeMode()) Helper::Home(c);
        if (float const far = c->GetExactDist2d(GateHers.x, GateHers.y); far > 23.0f)
        {
            if (!c->isMoving()) Walk(c, GateHers.x + (c->GetEntry() == GateFelsworn ? 18.0f : 8.0f), GateHers.y + (i % 3 == 1 ? 2.2f : i % 3 == 2 ? -2.2f : 0.0f), GateHers.z, GateMouth.o, true);
            continue;
        }
        if (g.his[i] || !she) { c->EngageWithTarget(p); c->AI()->AttackStart(p); }
        else { c->EngageWithTarget(cyssa); c->AI()->AttackStart(cyssa); }
    }
    if (!she || cyssa->GetVictim()) return;
    if (cyssa->IsImmuneToNPC()) { cyssa->SetImmuneToNPC(false); cyssa->SetReactState(REACT_DEFENSIVE); Against(cyssa, 90); }
    Creature* next = nullptr; float far = 45.0f;
    for (ObjectGuid const& f : g.foes) if (Creature* c = Find(p, f)) if (c->IsAlive() && !c->IsImmuneToNPC() && c->GetExactDist2d(GateHers.x, GateHers.y) < 17.0f && cyssa->GetDistance(c) < far) { far = cyssa->GetDistance(c); next = c; }
    if (next) Helper::Engage(cyssa, next);
}
bool GateStands(Player* p, Gate& g) { for (ObjectGuid const& f : g.foes) if (Creature* c = Find(p, f)) if (c->IsAlive()) return true; return false; }
void GateTurn(Player* p, Gate& g)
{
    Creature* c = Find(p, g.cyssa); Creature* w = Find(p, g.foes[0]); Creature* t = Find(p, g.tree);
    if (!c || !w) { GateReset(p, g); return; }
    uint32 const in = g.now - g.since;
    auto at = [&](uint32 step, uint32 when) { if (g.step != step || in < when) return false; ++g.step; return true; };
    if (at(0, 0)) { GateCalm(p, g); Tell(p, w, 0, Does, "A huge satyr breaks out of the gate, with four others behind him."); }
    if (at(1, 1200)) { w->SetSpeed(MOVE_RUN, 1.6f, true); Walk(w, GateHers.x + 2.6f, GateHers.y, GateHers.z, float(M_PI), true); }
    if (g.step == 2 && (w->GetExactDist2d(GateHers.x + 2.6f, GateHers.y) < 0.8f || in > 9000)) { ++g.step; g.since = g.now; w->SetFacingToObject(c); c->SetFacingToObject(w); w->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK2HTIGHT); c->m_Events.AddEventAtOffset([c] { c->SetStandState(UNIT_STAND_STATE_KNEEL); }, 700ms); return; }
    if (at(3, 1800)) Say(p, w, c, EMOTE_ONESHOT_NONE, "Alzzin is dead. This forest belongs to me now!");
    if (at(4, 5500)) Tell(p, c, 0, Says, "Then come and take it.");
    if (at(5, 8200))
    {
        p->CastSpell(p, Quake, true);
        Creature* x = Call(p, FreedProtector, GateMouth.x, GateMouth.y, GateMouth.z, GateMouth.o);
        if (x) { g.tree = x->GetGUID(); x->SetReactState(REACT_PASSIVE); x->SetImmuneToAll(true); x->SetVisibilityDistanceOverride(VisibilityDistanceType::Large); Walk(x, GateHers.x + 16.5f, GateMouth.y, GateHers.z, GateMouth.o, true); Tell(p, x, 0, Does, "The ground shakes. An Ironbark Protector steps out of the gate, its bark still scarred by the satyrs' chains."); }
    }
    if (at(6, 13000)) { Say(p, t, w, EMOTE_ONESHOT_NONE, "No more chains."); if (w) w->SetFacingToObject(t ? static_cast<WorldObject*>(t) : c); }
    if (at(7, 16500)) Say(p, w, t, EMOTE_ONESHOT_POINT, "Down, slave! I command you!");
    if (at(8, 20500)) Say(p, t, w, EMOTE_ONESHOT_NONE, "Your commander is dead.");
    if (at(9, 23500))
    {
        // two of them are thrown against the wall
        if (t) { t->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK_UNARMED); Tell(p, t, 0, Does, "The ancient seizes two of the satyrs and throws them against the wall."); }
        for (uint32 i : { 3u, 4u }) if (Creature* s = Find(p, g.foes[i])) if (s->IsAlive()) { s->GetMotionMaster()->Clear(); s->GetMotionMaster()->MoveJump(s->GetPositionX(), GateMouth.y + (i == 3 ? 4.4f : -4.4f), s->GetPositionZ(), 11.0f, 8.0f); s->m_Events.AddEventAtOffset([s] { s->SetImmuneToAll(false); s->KillSelf(); }, 900ms); }
    }
    if (at(10, 25500))
    {
        c->SetStandState(UNIT_STAND_STATE_STAND); w->SetImmuneToAll(false); w->SetReactState(REACT_DEFENSIVE); g.his[0] = false; Enter(g, GateLast);
    }
}
void GateTheDead(Player* p, Gate& g)
{
    if (g.dead[0]) return;
        for (uint32 i = 0; i < 6; ++i) if (Creature* s = Call(p, GateSatyr, GateDead.x + DeadLie[i][0], GateDead.y + DeadLie[i][1], GateDead.z, DeadLie[i][2])) { g.dead[i] = s->GetGUID(); s->SetReactState(REACT_PASSIVE); s->SetImmuneToAll(true); s->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE); s->SetStandState(UNIT_STAND_STATE_DEAD); s->SetSheath(SHEATH_STATE_UNARMED); }
}
// She waits where the short way comes out, and runs ahead to the gate. Whoever attacks him on the way has to deal with her as well.
void GateLead(Player* p, Gate& g, bool fallen)
{
    Creature* c = Find(p, g.cyssa);
    if (!c || !fallen || !p->IsAlive() || p->GetMapId() != MeetsAt.map || p->GetDistance2d(c) > (g.stage == GateMeets ? 230.0f : 100.0f)) { GateClear(p, g); return; }
    if (g.stage == GateMeets)
    {
        if (Near(p, GateHers, 60.0f) && p->GetDistance2d(c) > 60.0f) { g.knows = true; GateClear(p, g); return; }      // he has gone another way
        if (p->GetDistance(c) > 18.0f || p->IsInCombat()) return;
        g.leg = 0; Enter(g, GateLeads); Say(p, c, p, EMOTE_ONESHOT_EXCLAMATION, "You are just in time. The rest of them are right behind you!"); return;
    }
    if (g.now - g.since < 2600) return;
    Unit* foe = nullptr;
    for (Unit* a : p->getAttackers()) if (a->IsAlive() && a->IsCreature() && a->GetDistance(c) < 40.0f) { foe = a; break; }
    if (foe)
    {
        if (!c->GetVictim()) { c->StopMoving(); c->SetImmuneToNPC(false); c->SetReactState(REACT_DEFENSIVE); Against(c, foe->GetFaction()); Helper::Engage(c, foe); }
        return;
    }
    if (c->GetVictim() || c->IsInCombat()) { c->CombatStop(true); c->GetThreatMgr().ClearAllThreat(); c->SetImmuneToNPC(true); c->SetFaction(c->GetCreatureTemplate()->faction); c->SetReactState(REACT_PASSIVE); c->GetMotionMaster()->Clear(); c->GetMotionMaster()->MoveIdle(); return; }
    if (c->GetExactDist2d(GateHers.x, GateHers.y) < 1.5f)
    {
        g.led = g.knows = true;
        if (Near(p, GateHers, 24.0f)) { c->SetFacingTo(GateHers.o); GateTheDead(p, g); Enter(g, GateQuiet); } else if (!c->isMoving() && !c->HasInArc(0.6f, p)) c->SetFacingToObject(p);
        return;
    }
    if (c->GetExactDist2d(GateHers.x, GateHers.y) < 100.0f) GateTheDead(p, g);
    // how far she has come
    auto off = [&](uint32 i) { float const ax = i ? ToTheGate[i - 1].GetPositionX() : MeetsAt.x, ay = i ? ToTheGate[i - 1].GetPositionY() : MeetsAt.y, bx = ToTheGate[i].GetPositionX() - ax, by = ToTheGate[i].GetPositionY() - ay, t = std::clamp(((c->GetPositionX() - ax) * bx + (c->GetPositionY() - ay) * by) / (bx * bx + by * by), 0.0f, 1.0f); return c->GetExactDist2d(ax + t * bx, ay + t * by); };
    for (uint32 i = g.leg + 1; i < ToTheGate.size() && i <= g.leg + 2; ++i) if (off(i) < off(g.leg) - 0.1f) { g.leg = i; break; }
    float const behind = p->GetDistance2d(c); bool const ahead = p->GetExactDist2d(GateHers.x, GateHers.y) < c->GetExactDist2d(GateHers.x, GateHers.y);
    if (c->isMoving()) { if (!ahead && behind > 28.0f) { c->StopMoving(); c->SetFacingToObject(p); } return; }
    if (ahead || behind < 16.0f) Route::Go(c, Way(ToTheGate.begin() + g.leg, ToTheGate.end()), true, [](Creature*) { }, 8.0f);
    else if (!c->HasInArc(0.6f, p)) c->SetFacingToObject(p);
}
void UpdateGate(Player* p, uint32 diff)
{
    Gate& g = GateOf(p); g.now += diff;
    if ((g.timer += diff) < Tick) return;
    g.timer = std::min<uint32>(g.timer - Tick, Tick);
    bool const near = p->GetMapId() == GateHers.map && Taken(p, TheWildshaper) && Near(p, GateHers, 110.0f, 50.0f);
    bool const fallen = Count(p, TheWildshaper, Alzzin) > 0, held = Ready(p, TheWildshaper) || Count(p, TheWildshaper, CreditGate) > 0;
    if (!Taken(p, TheWildshaper) || !fallen) g.knows = g.led = false;
    if (g.stage == GateMeets || g.stage == GateLeads) { GateLead(p, g, fallen && !held); return; }
    Creature* c = Find(p, g.cyssa);
    if (!near && !g.cyssa && !g.knows && fallen && !held && p->IsAlive() && Taken(p, TheWildshaper) && Near(p, MeetsAt, 190.0f, 60.0f))
    {
        c = Call(p, CyssaGate, MeetsAt.x, MeetsAt.y, MeetsAt.z, MeetsAt.o);
        if (c) { g.cyssa = c->GetGUID(); c->SetSheath(SHEATH_STATE_MELEE); c->SetReactState(REACT_PASSIVE); c->SetVisibilityDistanceOverride(VisibilityDistanceType::Large); Giver(p, c, 0); Enter(g, GateMeets); }
        return;
    }
    if (!near)
    {
        if (!g.cyssa && g.stage == GateQuiet) return;
        if (c && p->GetMapId() == GateHers.map && p->IsAlive() && p->GetDistance2d(c) < 45.0f) { if (g.stage != GateQuiet) GateReset(p, g); Giver(p, c, 0); return; }      // not before his eyes
        GateClear(p, g); return;
    }
    if (!c)
    {
        if (!p->IsAlive()) return;
        if (g.stage != GateQuiet) GateReset(p, g);
        c = Call(p, CyssaGate, GateHers.x, GateHers.y, GateHers.z, GateHers.o);
        if (!c) return;
        g.cyssa = c->GetGUID(); c->SetSheath(SHEATH_STATE_MELEE); c->SetReactState(REACT_PASSIVE);
    }
    uint32 const pose = g.stage == GateQuiet && !held ? EMOTE_STATE_READY1H : 0;
    if (c->GetUInt32Value(UNIT_NPC_EMOTESTATE) != pose) c->SetUInt32Value(UNIT_NPC_EMOTESTATE, pose);
    Giver(p, c, g.stage == GateQuiet && Ready(p, TheWildshaper) ? UNIT_NPC_FLAG_QUESTGIVER : 0);
    if (fallen || held) GateTheDead(p, g);
    if (g.stage == GateQuiet)
    {
        if (fallen && !held && p->IsAlive() && !p->IsInCombat() && Near(p, GateHers, 24.0f)) Enter(g, GateGreets);
        return;
    }
    if (!p->IsAlive() || !Near(p, GateHers, 85.0f, 40.0f)) { GateReset(p, g); return; }
    uint32 const in = g.now - g.since;
    switch (g.stage)
    {
        case GateGreets:
            if (g.step == 0 && g.led) { g.step = 1; g.since = g.now - 3500; g.led = false; break; }      // she has said it already
            if (g.step == 0) { ++g.step; g.knows = true; Say(p, c, p, EMOTE_ONESHOT_EXCLAMATION, "You are just in time. The rest of them are right behind you!"); }
            if (g.step == 1 && in > 4000) { ++g.step; Say(p, c, p, EMOTE_ONESHOT_POINT, "Stand on my left. Nobody passes!"); }
            if (in > 7000) { g.wave = g.came = 0; Enter(g, GateWave); }
            break;
        case GateWave:
        {
            bool all = true;
            for (uint32 i = 0; i < 6; ++i)
            {
                Coming const& k = Waves[g.wave][i];
                if (!k.entry || (g.came & (1u << i))) continue;
                if (in < k.in) { all = false; continue; }
                g.came |= 1u << i; Creature* s = FoeComes(p, g, i, k, g.wave == 2 && (i == 0 || i > 2));
                if (s && i == 0 && g.wave == 0) Tell(p, s, 0, Says, "Only two of them! Tear them apart!");
                if (s && g.wave == 2 && i > 2) Walk(s, GateHers.x + 14.0f, GateHers.y + (i == 3 ? 2.4f : -2.4f), GateHers.z, GateMouth.o, true);
                if (k.entry == GateFelsworn && k.his) Say(p, c, nullptr, 0, "Casters at the back! Take them first!");
            }
            GateDrives(p, g);
            if (!all) break;
            if (g.wave == 2) { Enter(g, GateTurns); break; }
            if (!GateStands(p, g)) Enter(g, GatePause);
            break;
        }
        case GatePause:
            if (g.step == 0 && in > 600) { ++g.step; GateCalm(p, g); }
            if (in < 5000) break;
            for (ObjectGuid& f : g.foes) if (Creature* s = Find(p, f)) { s->DespawnOrUnsummon(20s); f.Clear(); }
            ++g.wave; g.came = 0; Enter(g, GateWave);
            break;
        case GateTurns: GateDrives(p, g); GateTurn(p, g); break;
        case GateLast:
            GateDrives(p, g);
            if (!GateStands(p, g)) { GateCalm(p, g); p->CombatStop(true); Enter(g, GateFarewell); }
            break;
        case GateFarewell:
        {
            Creature* t = Find(p, g.tree);
            auto at = [&](uint32 step, uint32 when) { if (g.step != step || in < when) return false; ++g.step; return true; };
            if (at(0, 3000)) { Say(p, c, t, EMOTE_ONESHOT_BOW, "You are free, guardian. You owe this city nothing."); if (t) t->SetFacingToObject(c); }
            if (at(1, 8000)) Say(p, t, c, EMOTE_ONESHOT_NONE, "The city, nothing. The garden, everything.");
            if (at(2, 12500) && t) { Walk(t, GateMouth.x, GateMouth.y, GateMouth.z, 0.0f); t->DespawnOrUnsummon(16s); g.tree.Clear(); }
            if (at(3, 15500)) { for (ObjectGuid& f : g.foes) f.Clear(); g.wave = g.came = 0; Enter(g, GateQuiet); if (Open(p, TheWildshaper)) p->KilledMonsterCredit(CreditGate); }
            break;
        }
    }
}
// satyrs with shadow in their hands: they keep their distance
struct Felsworn : public ScriptedAI
{
    Felsworn(Creature* c) : ScriptedAI(c) { me->SetReactState(REACT_DEFENSIVE); }
    uint32 bolt = 800;
    void JustEngagedWith(Unit*) override { me->SetNoCallAssistance(true); }
    void EnterEvadeMode(EvadeReason) override { me->CombatStop(true); me->GetThreatMgr().ClearAllThreat(); me->GetMotionMaster()->Clear(); if (IsEngaged()) EngagementOver(); }      // the scene sends him at somebody again
    void AttackStart(Unit* who) override { if (who && me->Attack(who, true)) me->GetMotionMaster()->MoveChase(who, 20.0f); }
    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim()) return;
        bolt = bolt > diff ? bolt - diff : 0;
        if (me->HasUnitState(UNIT_STATE_CASTING)) return;
        if (!bolt && me->IsWithinDistInMap(me->GetVictim(), 28.0f) && me->IsWithinLOSInMap(me->GetVictim())) { if (me->isMoving()) me->StopMoving(); DoCastVictim(12471); bolt = 4200; return; }
        DoMeleeAttackIfReady();
    }
};
class cots_felsworn : public CreatureScript { public: cots_felsworn() : CreatureScript("cots_felsworn") { } CreatureAI* GetAI(Creature* c) const override { return new Felsworn(c); } };

// ======================================================================= 157, the scholar at the stairs
constexpr Place StairsPortal{ Halls, 52.69122f, 531.7561f, -4.3952813f, 1.9988403f }, StairsFight{ Halls, 53.58662f, 556.98175f, -4.385781f, 2.4229555f };
constexpr uint32 Fireball = 12466, FrostNova = 15063, OwnFireball = 20823, MindFlay = 22919, Ward = 10901;
struct Held : DataMap::Base { bool before = false, shielded = false; };      // what is known about Kalendris: she has not been taken yet; nothing can wound him
Held& HeldOf(Creature* c) { return *c->CustomData.GetDefault<Held>("children_kalendris"); }
template <class F> void Around(Creature* c, float far, F f) { for (auto const& ref : c->GetMap()->GetPlayers()) if (Player* p = ref.GetSource()) if (p->GetDistance(c) < far && p->InSamePhase(c)) f(p); }
void Aloud(Creature* c, uint32 emote, char const* text, bool action = false) { bool once = true; Around(c, 120.0f, [&](Player* p) { Tell(p, c, once ? emote : 0, action, ForPlayer(p, text)); once = false; }); }
void Endless(Creature* c, uint32 spell) { if (Aura* a = c->AddAura(spell, c)) { a->SetMaxDuration(-1); a->SetDuration(-1); } }
void Beam(Creature* c, Unit* to) { c->SetGuidValue(UNIT_FIELD_CHANNEL_OBJECT, to ? to->GetGUID() : ObjectGuid::Empty); c->SetUInt32Value(UNIT_CHANNEL_SPELL, to ? MindFlay : 0); }
enum StairsStage : uint32 { Arrives, Waits, Beside, Taken_, Kneels, Afterwards };
struct Scholar : public ScriptedAI
{
    Scholar(Creature* c) : ScriptedAI(c) { me->SetReactState(REACT_PASSIVE); Helper::Look(me); me->SetImmuneToAll(true); me->setActive(true); }
    uint32 stage = Arrives, since = 0, now = 0, step = 0, fire = 0, nova = 0, empty = 0; bool called = false;
    void Enter(uint32 s) { stage = s; since = now; step = 0; }
    bool At(uint32 n, uint32 when) { if (step != n || now - since < when) return false; ++step; return true; }
    Creature* He() { return me->FindNearestCreature(Kalendris, 200.0f, true); }
    void EnterEvadeMode(EvadeReason) override { }
    void AttackStart(Unit* who) override { if (stage == Taken_ && who) { me->Attack(who, true); me->GetMotionMaster()->MoveChase(who, 18.0f); } }
    void MoveInLineOfSight(Unit*) override { }
    void DamageTaken(Unit*, uint32& damage, DamageEffectType, SpellSchoolMask) override
    {
        uint32 const floor = me->CountPctFromMaxHealth(25);
        damage = me->GetHealth() <= floor ? 0 : std::min(damage, me->GetHealth() - floor);
    }
    void Free(Creature* k)
    {
        if (!k) return;
        Held& h = HeldOf(k); if (!h.shielded) return;
        h.shielded = false; k->ApplySpellImmune(0, IMMUNITY_DAMAGE, SPELL_SCHOOL_MASK_ALL, false); k->SetControlled(false, UNIT_STATE_STUNNED); k->RemoveAurasDueToSpell(Ward); Beam(k, nullptr);
    }
    void Peace() { me->CombatStop(true); me->GetThreatMgr().ClearAllThreat(); me->InterruptNonMeleeSpells(false); me->SetReactState(REACT_PASSIVE); me->SetFaction(me->GetCreatureTemplate()->faction); me->SetImmuneToAll(true); me->GetMotionMaster()->Clear(); me->GetMotionMaster()->MoveIdle(); }
    void Again(Creature* k) { Free(k); if (k) HeldOf(k).before = true; Peace(); me->SetStandState(UNIT_STAND_STATE_STAND); me->SetFullHealth(); Walk(me, StairsFight.x, StairsFight.y, StairsFight.z, StairsFight.o, true); Enter(Waits); }
    void Leaves() { me->CastSpell(me, TeleportFlash, true); me->DespawnOrUnsummon(900ms); }
    void Credit() { Around(me, 250.0f, [](Player* p) { if (Open(p, ScholarAtTheStairs) && !Count(p, ScholarAtTheStairs, CreditCaelynn)) p->KilledMonsterCredit(CreditCaelynn); }); }
    void UpdateAI(uint32 diff) override
    {
        now += diff;
        Creature* k = He();
        bool someone = false; Around(me, 160.0f, [&](Player* p) { if (Open(p, ScholarAtTheStairs)) someone = true; });
        if (someone) empty = 0; else if ((empty += diff) > 15000) { Free(k); if (k) HeldOf(k).before = false; me->DespawnOrUnsummon(); return; }
        if (stage != Afterwards && !k)
        {
            // he has fallen
            bool const taken = stage >= Taken_;
            if (Creature* body = me->FindNearestCreature(Kalendris, 200.0f, false)) { Free(body); if (taken) Aloud(body, 0, "The names... burn the names..."); }
            Peace(); Enter(Afterwards); if (!taken) step = 10;
        }
        switch (stage)
        {
            case Arrives:
                if (At(0, 0)) { me->CastSpell(me, TeleportFlash, true); HeldOf(k).before = true; }
                if (At(1, 1500)) { Player* first = nullptr; Around(me, 60.0f, [&](Player* p) { if (!first || me->GetDistance(p) < me->GetDistance(first)) first = p; }); if (first) me->SetFacingToObject(first); Aloud(me, EMOTE_ONESHOT_TALK, "There he is. Stay close to me, the ward covers us both."); }
                if (At(2, 5500)) { Walk(me, StairsFight.x, StairsFight.y, StairsFight.z, StairsFight.o, true); Enter(Waits); break; }
                if (k->IsInCombat()) { Walk(me, StairsFight.x, StairsFight.y, StairsFight.z, StairsFight.o, true); Enter(Waits); }
                break;
            case Waits:
            {
                bool close = false; Around(k, 42.0f, [&](Player* p) { if (p->IsAlive() && std::abs(p->GetPositionZ() - k->GetPositionZ()) < 8.0f) close = true; });
                if (!called && (k->IsInCombat() || (close && !me->isMoving())))
                {
                    called = true; me->SetFacingToObject(k); Aloud(me, EMOTE_ONESHOT_POINT, "Magister Kalendris! Your people are dead. For whom are you still guarding this door?");
                    me->m_Events.AddEventAtOffset([this] { if (Creature* h = He()) { if (!h->GetVictim()) h->SetFacingToObject(me); Aloud(h, EMOTE_ONESHOT_NONE, "For them. Nobody shall read what is written in there."); } }, 5000ms);
                }
                if (k->IsInCombat()) { HeldOf(k).before = true; fire = 2500; Enter(Beside); }
                break;
            }
            case Beside:
                if (!k->IsInCombat()) { Again(k); break; }
                fire = fire > diff ? fire - diff : 0;
                if (k->GetHealthPct() <= 66.0f) { me->InterruptNonMeleeSpells(false); Enter(Taken_); break; }
                if (!fire && !me->isMoving() && !me->HasUnitState(UNIT_STATE_CASTING)) { me->SetFacingToObject(k); me->CastSpell(k, OwnFireball, false); fire = 4200; }
                break;
            case Taken_:
                if (!k->IsInCombat()) { Again(k); break; }
                if (At(0, 0))
                {
                    Held& h = HeldOf(k); h.shielded = true; h.before = false; k->InterruptNonMeleeSpells(false); k->ApplySpellImmune(0, IMMUNITY_DAMAGE, SPELL_SCHOOL_MASK_ALL, true); k->SetControlled(true, UNIT_STATE_STUNNED); Endless(k, Ward);
                    k->SetFacingToObject(me); Aloud(k, 0, "Such a disciplined mind. Let us find out whom it obeys.");
                }
                if (At(1, 4000)) { me->CastSpell(me, ArcaneBurst, true); Beam(k, me); me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_STUN); Aloud(me, 0, "Her ward bursts. A dark light closes around Caelynn's head, and nothing can touch Kalendris any more.", true); }
                if (At(2, 7000)) Aloud(me, 0, "$N... get away from me!");
                if (At(3, 9500)) { me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0); me->SetFaction(14); me->SetImmuneToAll(false); me->SetReactState(REACT_AGGRESSIVE); fire = 0; nova = 6000; }
                if (step < 4) break;
                if (me->GetHealthPct() <= 30.0f || now - since > 120000) { Peace(); me->SetFaction(35); me->SetStandState(UNIT_STAND_STATE_KNEEL); Enter(Kneels); break; }
                Fight(diff);
                break;
            case Kneels:
                if (!k->IsInCombat()) { Again(k); break; }
                if (At(0, 800)) Aloud(me, 0, "Lay down your weapon. There is enough for everyone.");
                if (At(1, 5000)) { Aloud(me, 0, "Now! I can hold him. Strike!"); Free(k); }
                break;
            case Afterwards:
                if (At(0, 3500)) { me->SetStandState(UNIT_STAND_STATE_STAND); Player* first = nullptr; Around(me, 60.0f, [&](Player* p) { if (!first || me->GetDistance(p) < me->GetDistance(first)) first = p; }); if (first) me->SetFacingToObject(first); }
                if (At(1, 5000)) Aloud(me, EMOTE_ONESHOT_QUESTION, "Did I wound you?");
                if (At(2, 8500)) Aloud(me, EMOTE_ONESHOT_TALK, "I heard every word that he said with my mouth. Leave me a moment. I will find my own way back.");
                if (At(3, 14500)) { Credit(); step = 12; Leaves(); }
                if (At(10, 1500)) { Credit(); ++step; Leaves(); }
                break;
        }
    }
    void Fight(uint32 diff)
    {
        // whoever has wounded Kalendris most is wounded by her; if he is dead or gone, the nearest one
        Unit* v = me->GetVictim();
        if (!v || !v->IsAlive() || !v->IsInMap(me) || me->GetDistance(v) > 60.0f)
        {
            Player* best = nullptr; Around(me, 60.0f, [&](Player* p) { if (p->IsAlive() && !p->IsGameMaster() && (!best || me->GetDistance(p) < me->GetDistance(best))) best = p; });
            if (!best) return;
            me->EngageWithTarget(best); AttackStart(best); v = best;
        }
        if (Unit* t = me->GetThreatMgr().GetCurrentVictim()) if (t != v && t->IsAlive()) { AttackStart(t); v = t; }
        fire = fire > diff ? fire - diff : 0; nova = nova > diff ? nova - diff : 0;
        if (me->HasUnitState(UNIT_STATE_CASTING)) return;
        if (!nova && me->GetDistance(v) < 8.0f) { nova = 14000; me->CastSpell(me, FrostNova, true); return; }
        if (!fire && me->GetDistance(v) < 30.0f && me->IsWithinLOSInMap(v)) { if (me->isMoving()) me->StopMoving(); me->SetFacingToObject(v); me->CastSpell(v, Fireball, false); fire = 3400; return; }
        DoMeleeAttackIfReady();
    }
};
class cots_scholar : public CreatureScript { public: cots_scholar() : CreatureScript("cots_scholar") { } CreatureAI* GetAI(Creature* c) const override { return new Scholar(c); } };
// He can't be brought down in one rush before he has reached for her, and nothing wounds him while he holds her.
class cots_kalendris : public UnitScript
{
public:
    cots_kalendris() : UnitScript("cots_kalendris", true, { UNITHOOK_ON_DAMAGE }) { }
    void OnDamage(Unit*, Unit* victim, uint32& damage) override
    {
        if (!damage || !victim || victim->GetEntry() != Kalendris || !victim->ToCreature() || victim->GetMapId() != Halls) return;
        Held const* h = victim->CustomData.Get<Held>("children_kalendris");
        if (!h)
        {
            // struck down before she could come: he holds out until she is there
            bool waits = false; Around(victim->ToCreature(), 75.0f, [&](Player* p) { if (p->IsAlive() && Open(p, ScholarAtTheStairs) && !Count(p, ScholarAtTheStairs, CreditCaelynn)) waits = true; });
            uint32 const floor = victim->CountPctFromMaxHealth(55);
            if (waits) damage = victim->GetHealth() <= floor ? 0 : std::min(damage, victim->GetHealth() - floor);
            return;
        }
        if (h->shielded) { damage = 0; return; }
        uint32 const floor = victim->CountPctFromMaxHealth(55);
        if (h->before) damage = victim->GetHealth() <= floor ? 0 : std::min(damage, victim->GetHealth() - floor);
    }
};
void UpdateStairs(Player* p)
{
    if (p->GetMapId() != Halls || !Open(p, ScholarAtTheStairs) || !p->IsAlive()) return;
    Creature* she = p->FindNearestCreature(CaelynnStairs, 250.0f);
    if (Count(p, ScholarAtTheStairs, Kalendris))
    {
        if (!she && !Count(p, ScholarAtTheStairs, CreditCaelynn)) p->KilledMonsterCredit(CreditCaelynn);      // he had fallen before she could come
        return;
    }
    if (she) return;
    // whichever way he has come, and even if the fight has begun already
    Creature* he = p->FindNearestCreature(Kalendris, 90.0f, true);
    if (!he || std::abs(p->GetPositionZ() - he->GetPositionZ()) > 12.0f || !(Near(p, StairsPortal, 26.0f, 8.0f) || p->GetDistance2d(he) < 75.0f)) return;
    he->SummonCreature(CaelynnStairs, StairsPortal.x, StairsPortal.y, StairsPortal.z, StairsPortal.o, TEMPSUMMON_MANUAL_DESPAWN);
}

// ======================================================================= 181, the last evening
constexpr Place PrinceAt{ Halls, 132.99895f, 636.223f, -48.46692f, 4.7005997f }, GuardAt{ Halls, 142.44923f, 637.62164f, -48.46692f, 3.9426873f }, ScrollAt{ Halls, 128.09755f, 635.4664f, -48.46692f, 5.175752f };
constexpr Place BowAt{ Halls, 146.58939f, 588.25793f, -48.46618f, 1.589325f }, BearAt{ Halls, 143.9f, 588.0f, -48.466f, 1.589f }, MusicAt{ Halls, 113.854546f, 628.0295f, -48.46694f, 0.05386591f };
constexpr Place FireAt{ Halls, 160.19493f, 595.92096f, -48.46618f, 2.3472345f }, HeWaits{ Halls, 156.6f, 591.6f, -48.466f, 2.6f }, Corner{ Halls, 170.10922f, 563.23914f, -48.466885f, 4.766259f }, ComesFrom{ Halls, 169.66193f, 564.7738f, -48.46643f, 1.550055f };
constexpr Place BeforeHim{ Halls, 132.0f, 630.6f, -48.4669f, 1.45f }, Middle{ Halls, 145.0f, 602.0f, -48.466f, 0.0f };
constexpr float Deep = -48.4669f;
enum Guests : uint32
{
    APrince, AKalendris, AIllyanna, AFerra, AAzjtordin, ALord, ALady, AMagister, AElder, AYounger, AArcanist, AHusband, ASon, AGuest1, AGuest2, AGuest3, AGuest4, AGuest5, AGuest6, AMusic1, AMusic2, AMusic3, CastCount,
    Nobody = 100, Him, All
};
struct Seat { uint32 entry; Place at; };
// two tables: the western one has people on both sides, so has the eastern one
constexpr Seat Seats[CastCount] = {
    { PrinceThen, PrinceAt }, { KalendrisThen, ScrollAt }, { IllyannaThen, BowAt }, { FerraThen, BearAt }, { AzjtordinThen, { Halls, 121.8f, 624.8f, Deep, 0.0f } },
    { LordMerithal, { Halls, 141.8f, 626.2f, Deep, 3.1f } }, { LadyMerithal, { Halls, 141.8f, 627.9f, Deep, 3.1f } },
    { MagisterSorendil, { Halls, 121.8f, 628.0f, Deep, 0.0f } }, { ElderDaughter, { Halls, 121.7f, 629.6f, Deep, 0.0f } }, { YoungerDaughter, { Halls, 121.8f, 626.4f, Deep, 0.0f } },
    { TheArcanist, { Halls, 127.8f, 626.3f, Deep, 3.12f } }, { HerHusband, { Halls, 127.8f, 627.9f, Deep, 3.12f } }, { HerSon, { Halls, 127.8f, 629.4f, Deep, 3.12f } },
    { HighborneGuest, { Halls, 127.8f, 624.7f, Deep, 3.12f } }, { OtherGuest, { Halls, 141.7f, 624.6f, Deep, 3.1f } }, { HighborneGuest, { Halls, 141.9f, 629.6f, Deep, 3.1f } },
    { OtherGuest, { Halls, 135.8f, 625.2f, Deep, 0.0f } }, { HighborneGuest, { Halls, 135.8f, 627.1f, Deep, 0.0f } }, { OtherGuest, { Halls, 135.8f, 629.0f, Deep, 0.0f } },
    { CourtMusician, MusicAt }, { CourtMusician, { Halls, 113.6f, 630.0f, Deep, 6.1f } }, { CourtMusician, { Halls, 113.6f, 626.0f, Deep, 0.25f } } };
struct House { uint32 first, last; };
constexpr House Houses[] = { { ALord, ALady }, { AMagister, AYounger }, { AArcanist, ASon } };
enum EveningStage : uint32 { NoEvening, Leaving, Moving, Feast, Asked, Going, Vanished, Returning, TheEnd };
struct Evening;
struct Line { uint32 who, to, wait, emote; bool action; char const* text; void (*also)(Player*, Evening&) = nullptr; };
struct Evening : DataMap::Base
{
    uint32 timer = 0, now = 0, stage = NoEvening, since = 0, house = 0, music = 0, warned = 0; bool moving = false, apart = false, said = false, past = false, run = false;
    std::array<ObjectGuid, CastCount> cast{}; std::vector<ObjectGuid> lights; Position back;
    Line const* scene = nullptr; std::size_t lines = 0, next = 0; uint32 wait = 0; void (*after)(Player*, Evening&) = nullptr;
};
Evening& EveningOf(Player* p) { return *p->CustomData.GetDefault<Evening>("children_evening"); }
void Enter(Evening& s, uint32 stage) { s.stage = stage; s.since = s.warned = s.now; }
Creature* Cast(Player* p, Evening& s, uint32 who) { return who < CastCount ? Find(p, s.cast[who]) : nullptr; }
void SetApart(Player* p, Evening& s, bool on)
{
    if (s.apart == on) return;
    s.apart = on; uint32 const have = p->GetPhaseMask(); p->SetPhaseMask(on ? (have & ~1u) | OwnPhase : (have & ~OwnPhase) | 1u, true);
}
void Dress(Player* p, Evening& s, bool on)
{
    if (on)
    {
        p->RemoveAurasByType(SPELL_AURA_MOD_SHAPESHIFT); p->RemoveAurasByType(SPELL_AURA_MOUNTED); p->Dismount(); p->UnsummonPetTemporaryIfAny();
        p->SetDisplayId(p->getGender() == GENDER_FEMALE ? 14410 : 14408); p->AddAura(GhostVisual, p); p->SetImmuneToAll(true); return;
    }
    p->RemoveAurasDueToSpell(GhostVisual); p->RestoreDisplayId(); p->SetImmuneToAll(false); p->ResummonPetTemporaryUnSummonedIfAny();
}
void Shine(Player* p, Evening& s, uint32 kind, float x, float y, float high) { if (GameObject* g = p->SummonGameObject(kind, x, y, Deep + high, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 900, false)) s.lights.push_back(g->GetGUID()); }
void Sweep(Player* p, Evening& s)
{
    for (ObjectGuid& g : s.cast) Remove(p, g);
    for (ObjectGuid const& g : s.lights) if (p->IsInWorld()) if (GameObject* o = ObjectAccessor::GetGameObject(*p, g)) o->Delete();
    s.lights.clear();
}
void Move(Player* p, Evening& s, Position const& to) { s.moving = true; p->CombatStop(true); p->TeleportTo(Halls, to.GetPositionX(), to.GetPositionY(), to.GetPositionZ(), to.GetOrientation()); s.moving = false; }
// it is over, or it has been broken off
void Stop(Player* p, Evening& s, bool back)
{
    if (s.stage == NoEvening) return;
    s.scene = nullptr; s.after = nullptr; s.stage = NoEvening; Sweep(p, s); Dress(p, s, false); SetApart(p, s, false); Black(p, false); Remember(p, KeptDream, 0);
    if (back && p->GetMapId() == Halls && p->IsAlive()) Move(p, s, s.back);
}
template <std::size_t N> void Begin(Evening& s, Line const (&l)[N], void (*after)(Player*, Evening&) = nullptr) { s.scene = l; s.lines = N; s.next = 0; s.wait = l[0].wait; s.after = after; }
bool There(uint32 who, Evening const& s) { return who < AMusic1 && !(who >= ALord && who <= ASon && ((s.house > 0 && who <= ALady) || (s.house > 1 && who <= AYounger) || s.house > 2)); }      // who is still at the tables
template <class F> void AtTables(Player* p, Evening& s, F f) { for (uint32 i = AAzjtordin; i <= AGuest6; ++i) if (There(i, s)) if (Creature* c = Cast(p, s, i)) f(c, i); }
void RunScene(Player* p, Evening& s)
{
    if (!s.scene) return;
    if (s.wait > Tick) { s.wait -= Tick; return; }
    if (s.next < s.lines)
    {
        Line const& l = s.scene[s.next]; Line const* const before = s.scene;
        if (l.also) l.also(p, s);
        if (s.scene != before) return;
        if (l.text && l.who == All) AtTables(p, s, [&](Creature* c, uint32 i) { if (i >= AGuest1 && i % 2) Tell(p, c, l.emote, Says, l.text); else c->HandleEmoteCommand(l.emote); });
        else if (l.text) if (Creature* c = Cast(p, s, l.who))
        {
            Creature* he = Cast(p, s, l.to); WorldObject* to = l.to == Him ? static_cast<WorldObject*>(p) : he;
            if (!l.action && to && l.who != AFerra) TurnTo(c, to, 7000);
            Tell(p, c, Gesture(l.emote, l.action, l.text), l.action, ForPlayer(p, l.text));
        }
        uint32 const read = l.text ? 1500 + 45 * uint32(std::strlen(l.text)) : 1000;
        if (++s.next < s.lines) { uint32 const w = s.scene[s.next].wait; s.wait = w ? w : read; return; }
        s.wait = s.after ? read : Tick; if (s.after) return;
    }
    s.scene = nullptr;
    if (auto then = s.after) { s.after = nullptr; then(p, s); }
}
void Music(Player* p, Evening& s, uint32 id) { s.music = s.now; if (Creature* c = Cast(p, s, APrince)) c->PlayDirectMusic(id, p); }

// ---- how they come and go
float Aisle(uint32 who) { return who == ALord || who == ALady ? 143.9f : who >= AMagister && who <= AYounger ? 119.6f : 130.2f; }      // behind whom he stands there is room to walk
void Come(Player* p, Evening& s)
{
    // the three houses are late: around the corner, to the fire, where they see the prince from afar, and on to their places
    for (uint32 i = ALord; i <= ASon; ++i)
    {
        uint32 const n = i - ALord; Seat const& t = Seats[i]; float const side = (n % 2 ? 0.9f : -0.9f), behind = 1.7f * float(n / 2);
        Creature* c = Cast(p, s, i);
        if (!c) continue;
        float const fx = FireAt.x + 1.6f * float(n % 4) - 2.0f, fy = FireAt.y - 1.6f * float(n / 4) + 0.6f * float(n % 4), lane = Aisle(i);
        Way const in = { { ComesFrom.x + side, 575.0f, Deep, 0 }, { 169.93652f + side * 0.7f, 586.08f, Deep, 0 }, { fx, fy, Deep, FireAt.o } };
        Way out = { { 146.85533f, 618.87366f, Deep, 0 } }; if (lane < 140.0f) out.push_back({ 139.7f, 619.0f, Deep, 0 }); if (lane < 125.0f) out.push_back({ 125.02f, 619.3f, Deep, 0 });
        out.push_back({ lane, 621.0f, Deep, 0 }); out.push_back({ lane, t.at.y, Deep, 0 }); out.push_back({ t.at.x, t.at.y, Deep, t.at.o });
        c->m_Events.AddEventAtOffset([c, in] { Route::Go(c, in, false, [](Creature*) { }, 3.4f); }, Milliseconds(400 + uint32(behind * 420.0f)));
        c->m_Events.AddEventAtOffset([c, out] { Route::Go(c, out, false, [](Creature*) { }, 3.6f); }, Milliseconds(17000 + 700 * n));
    }
}
void ToTheAisle(Player* p, Evening& s, Way& w, uint32 who) { float const lane = Aisle(who); Creature* c = Cast(p, s, who); if (c && c->GetPositionY() > 622.0f && std::abs(c->GetPositionX() - Seats[who].at.x) < 3.0f) { w.push_back({ lane, Seats[who].at.y, Deep, 0 }); w.push_back({ lane, 620.4f, Deep, 0 }); } else if (c && c->GetPositionY() > 622.0f) w.push_back({ 131.6f, 620.2f, Deep, 0 }); if (lane < 125.0f) w.push_back({ 125.02f, 619.3f, Deep, 0 }); if (lane < 140.0f) w.push_back({ 139.7f, 619.0f, Deep, 0 }); }
Way const TheWayOut = { { 146.85533f, 618.87366f, Deep, 0 }, { 168.4659f, 593.71484f, Deep, 0 }, { 169.9f, 578.0f, Deep, 0 }, { Corner.x, Corner.y, Deep, Corner.o } };
void Vanish(Creature* c) { c->SetVisible(false); }
void Lead(Player* p, Evening& s)
{
    House const& h = Houses[s.house]; uint32 n = 0;
    for (uint32 i = h.first; i <= h.last; ++i, ++n)
    {
        Creature* c = Cast(p, s, i);
        if (!c) continue;
        c->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 0); Way w; ToTheAisle(p, s, w, i); w.insert(w.end(), TheWayOut.begin(), TheWayOut.end());
        c->m_Events.AddEventAtOffset([c, w] { Route::Go(c, w, false, Vanish, 4.0f); }, Milliseconds(300 + 900 * n));
    }
    // Kalendris goes behind them: the first time from the prince's side, later from the fire
    if (Creature* k = Cast(p, s, AKalendris))
    {
        if (s.house == 0) { Way w = { { 131.8f, 632.0f, Deep, 0 }, { 131.8f, 620.2f, Deep, 0 }, { 139.7f, 619.0f, Deep, 0 } }; w.insert(w.end(), TheWayOut.begin(), TheWayOut.end()); k->m_Events.AddEventAtOffset([k, w] { Route::Go(k, w, false, Vanish, 4.0f); }, 3500ms); }
    }
    Enter(s, Going);
}
void HeFollowsThem(Player* p, Evening& s) { if (Creature* k = Cast(p, s, AKalendris)) Route::Go(k, { { 167.5f, 591.0f, Deep, 0 }, { 169.9f, 578.0f, Deep, 0 }, { Corner.x, Corner.y, Deep, Corner.o } }, false, Vanish, 3.6f); }
void HeReturns(Player* p, Evening& s) { if (Creature* k = Cast(p, s, AKalendris)) { k->SetVisible(true); Route::Go(k, { { 169.9f, 580.0f, Deep, 0 }, { 166.0f, 590.0f, Deep, 0 }, { HeWaits.x, HeWaits.y, Deep, HeWaits.o } }, false, [](Creature*) { }, 4.2f); } }

// ---- what is said
void TheyCome(Player* p, Evening& s) { Come(p, s); }
void Toast(Player* p, Evening& s) { if (Creature* c = Cast(p, s, APrince)) c->SetFacingTo(PrinceAt.o); }
void ItFails(Player* p, Evening& s)
{
    Black(p, true); Music(p, s, DarkMusic);
    AtTables(p, s, [](Creature* c, uint32) { c->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_COWER); });
    for (uint32 i : { AMusic1, AMusic2, AMusic3 }) if (Creature* c = Cast(p, s, i)) c->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
}
void ItReturns(Player* p, Evening&) { Black(p, false); }
void TheyStand(Player* p, Evening& s) { AtTables(p, s, [](Creature* c, uint32) { c->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0); }); Music(p, s, FeastMusic); }
void Brighter(Player* p, Evening& s)
{
    if (s.house == 1) Shine(p, s, FeastLight, 124.75f, 627.1f, 5.0f);
    if (s.house == 2) Shine(p, s, FeastLight, 138.85f, 627.1f, 5.0f);
    if (s.house == 3) { Shine(p, s, FeastLight, 133.0f, 637.5f, 6.0f); Shine(p, s, FeastLight, 131.8f, 619.0f, 6.0f); Shine(p, s, BigLight, 131.8f, 627.0f, 7.0f); }
    AtTables(p, s, [](Creature* c, uint32 i) { if (i >= AGuest1) c->HandleEmoteCommand(EMOTE_ONESHOT_EAT_NO_SHEATHE); });
}
void Ask(Player* p, Evening& s)
{
    Enter(s, Asked); s.said = false;
    Giver(p, Cast(p, s, s.house == 2 ? uint32(AArcanist) : Houses[s.house].first), UNIT_NPC_FLAG_GOSSIP);
}
constexpr Line TheFeast[] = {
    { AIllyanna, Nobody, 2500, 0, Does, "Every fire in the hall is burning, and music plays. The last guests come in. Beside the fire they stop, and look across the hall at their prince.", TheyCome },
    { APrince, Nobody, 34000, EMOTE_ONESHOT_CHEER_NO_SHEATHE, Says, "My friends! The empire has drowned, and our lamps are still burning. Nobody in this city has ever gone hungry!", Toast },
    { All, Nobody, 0, EMOTE_ONESHOT_CHEER_NO_SHEATHE, Says, "To the prince!" },
    { APrince, Nobody, 4500, 0, Does, "The lamps go dark. The music breaks off. All along the tables people clutch at the wood and gasp for breath.", ItFails },
    { APrince, Nobody, 5000, 0, Does, "After a few moments the light returns, weaker than before.", ItReturns },
    { Nobody, Nobody, 2500, 0, Does, nullptr, TheyStand },
    { AKalendris, APrince, 1500, EMOTE_ONESHOT_TALK, Says, "That was the fourth time this week, Your Highness. The pylons consume more than the prisoner yields." },
    { APrince, AKalendris, 0, EMOTE_ONESHOT_QUESTION, Says, "How many can he sustain?" },
    { AKalendris, APrince, 0, EMOTE_ONESHOT_NO, Says, "Fewer than are standing here." },
    { APrince, AKalendris, 0, EMOTE_ONESHOT_TALK, Says, "Then read me the next names." },
    { AKalendris, APrince, 0, EMOTE_ONESHOT_TALK, Says, "House Merithal. House Sorendil. House Vael'anore." },
    { APrince, Him, 0, EMOTE_ONESHOT_POINT, Says, "Guard! I wish to honor House Merithal tonight. Bring them to the inner hall." } };
constexpr Line Merithal[] = {
    { ALord, Him, 300, EMOTE_ONESHOT_CHEER_NO_SHEATHE, Says, "The inner hall? At last! My wife has waited an age for this." },
    { ALady, ALord, 0, EMOTE_ONESHOT_TALK, Says, "Straighten your collar. We are being honored." } };
constexpr Line AfterMerithal[] = {
    { AGuest1, Nobody, 2000, EMOTE_ONESHOT_EXCLAMATION, Says, "Do you feel that? The light is so strong tonight!", Brighter },
    { AKalendris, Him, 7000, EMOTE_ONESHOT_TALK, Says, "House Sorendil.", nullptr } };
constexpr Line SorendilGoes[] = { { AMagister, Him, 300, EMOTE_ONESHOT_YES, Says, "Then we must not keep him waiting." } };
constexpr Line SorendilWarned[] = { { AMagister, Him, 300, EMOTE_ONESHOT_NO, Says, "Take care, guard. People have been banished for less." } };
constexpr Line AfterSorendil[] = {
    { AKalendris, Nobody, 2000, 0, Does, "Every flame in the hall burns a little brighter.", Brighter },
    { AIllyanna, AKalendris, 8000, EMOTE_ONESHOT_TALK, Says, "House Merithal has not come out, Magister." },
    { AKalendris, AIllyanna, 0, EMOTE_ONESHOT_TALK, Says, "They left by the other door." },
    { AIllyanna, AKalendris, 0, EMOTE_ONESHOT_NO, Says, "I guard the other door as well." },
    { AKalendris, AIllyanna, 0, EMOTE_ONESHOT_NONE, Says, "Then guard it." },
    { AKalendris, Him, 0, EMOTE_ONESHOT_POINT, Says, "One more. House Vael'anore." } };
constexpr Line AtHisWine[] = {
    { AGuest1, AAzjtordin, 300, EMOTE_ONESHOT_QUESTION, Says, "Where is Merithal? You have dined beside him for a thousand years." },
    { AAzjtordin, AGuest1, 0, EMOTE_ONESHOT_EAT_NO_SHEATHE, Says, "Have I? Pass me the wine." } };
// before the prince
void BeforeThePrince(Player* p, Evening& s)
{
    for (uint32 i = AArcanist; i <= ASon; ++i) if (Creature* c = Cast(p, s, i))
    {
        c->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 0); float const side = i == AArcanist ? 0.0f : i == AHusband ? -1.4f : 1.4f, back = i == AArcanist ? 0.0f : 1.5f;
        Route::Go(c, { { 130.2f, Seats[i].at.y, Deep, 0 }, { BeforeHim.x + side, BeforeHim.y - back, Deep, BeforeHim.o } }, false, [](Creature*) { }, 2.6f);
    }
}
void SheLooksAtYou(Player* p, Evening& s) { if (Creature* c = Cast(p, s, AArcanist)) c->SetFacingToObject(p); }
constexpr Line SheIsCalled[] = {
    { AHusband, AArcanist, 300, EMOTE_ONESHOT_QUESTION, Says, "What are you talking about?" },
    { AArcanist, AHusband, 0, EMOTE_ONESHOT_TALK, Says, "The prince wishes to honor us, my love. Take our son's hand." },
    { ASon, AArcanist, 0, EMOTE_ONESHOT_TALK, Says, "Mother, your hand is cold." },
    { Nobody, Nobody, 0, 0, Does, nullptr, BeforeThePrince },
    { AArcanist, APrince, 4500, EMOTE_ONESHOT_TALK, Says, "You told them that there was enough for everyone." },
    { APrince, AArcanist, 0, EMOTE_ONESHOT_TALK, Says, "There is. Look around you." },
    { AArcanist, Nobody, 0, 0, Does, "Half of the places are empty. The music has not stopped. She looks at you once, and goes.", SheLooksAtYou } };
constexpr Line SheIsTold[] = {
    { AHusband, AArcanist, 300, EMOTE_ONESHOT_QUESTION, Says, "What are you talking about?" },
    { AArcanist, Him, 0, EMOTE_ONESHOT_NO, Says, "Where to? Outside these walls we would be dead within a year." },
    { AArcanist, AHusband, 0, EMOTE_ONESHOT_TALK, Says, "The prince wishes to honor us, my love. Take our son's hand." },
    { ASon, AArcanist, 0, EMOTE_ONESHOT_TALK, Says, "Mother, your hand is cold." },
    { Nobody, Nobody, 0, 0, Does, nullptr, BeforeThePrince },
    { AArcanist, APrince, 4500, EMOTE_ONESHOT_TALK, Says, "You told them that there was enough for everyone." },
    { APrince, AArcanist, 0, EMOTE_ONESHOT_TALK, Says, "There is. Look around you." },
    { AArcanist, Nobody, 0, 0, Does, "Half of the places are empty. The music has not stopped. She looks at you once, and goes.", SheLooksAtYou } };
constexpr Line AfterHer[] = { { AKalendris, Him, 7500, EMOTE_ONESHOT_TALK, Says, "The prince is waiting for you." } };
void Darkness(Player* p, Evening&) { Black(p, true); }
constexpr Line ToThePrince[] = {
    { APrince, Nobody, 500, 0, Does, "Every flame in the hall blazes up as bright as day.", Brighter },
    { All, Nobody, 3500, EMOTE_ONESHOT_CHEER_NO_SHEATHE, Says, "To the prince!" },
    { APrince, Him, 5000, EMOTE_ONESHOT_TALK, Says, "You are trembling, guard. That will pass. It passed for all of us." },
    { Nobody, Nobody, 0, 0, Does, nullptr, Darkness },
    { Nobody, Nobody, 2500, 0, Does, nullptr } };
void ItIsOver(Player* p, Evening& s)
{
    Stop(p, s, true); p->PlayDirectMusic(AfterMusic, p);
    if (Open(p, EnoughForEveryone)) p->KilledMonsterCredit(CreditEvening);
}

// ---- the evening goes on
void TheyGather(Player* p, Evening& s)
{
    for (uint32 i = 0; i < CastCount; ++i)
    {
        Seat t = Seats[i]; bool const late = i >= ALord && i <= ASon; uint32 const n = i - ALord;
        if (late) t.at = { Halls, ComesFrom.x + (n % 2 ? 0.9f : -0.9f), ComesFrom.y - 1.6f * float(n / 2), Deep, ComesFrom.o };
        Creature* c = Call(p, t.entry, t.at.x, t.at.y, t.at.z, t.at.o);
        if (!c) continue;
        s.cast[i] = c->GetGUID(); c->SetPhaseMask(p->GetPhaseMask(), true); c->SetReactState(REACT_PASSIVE); c->SetImmuneToAll(true); c->SetVisibilityDistanceOverride(VisibilityDistanceType::Large); c->RemoveNpcFlag(UNIT_NPC_FLAG_QUESTGIVER | UNIT_NPC_FLAG_GOSSIP);
        c->AddAura(GhostVisual, c); c->SetSheath(i == AIllyanna || (i >= AMusic1 && i <= AMusic3) || i == AKalendris ? SHEATH_STATE_UNARMED : SHEATH_STATE_MELEE);
        if (i >= AMusic1) c->SetUInt32Value(UNIT_NPC_EMOTESTATE, i == AMusic2 ? EMOTE_STATE_APPLAUD : 0);
        else if (i != APrince && i != AKalendris && i != AIllyanna && i != AFerra) c->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, Glass);
    }
}
void UpdateEvening(Player* p, uint32 diff)
{
    Evening& s = EveningOf(p); s.now += diff;
    if (s.stage == NoEvening) return;
    if ((s.timer += diff) < Tick) return;
    s.timer = std::min<uint32>(s.timer - Tick, Tick);
    uint32 const in = s.now - s.since;
    if (!Taken(p, EnoughForEveryone) || !p->IsAlive() || p->GetMapId() != Halls) { Stop(p, s, true); return; }
    if (s.stage == Leaving) { if (in >= 1200) { Black(p, true); Enter(s, Moving); Remember(p, KeptDream, 3); s.back = p->GetPosition(); SetApart(p, s, true); Dress(p, s, true); Move(p, s, { GuardAt.x, GuardAt.y, GuardAt.z, GuardAt.o }); } return; }
    if (s.stage == Moving)
    {
        if (!Near(p, GuardAt, 12.0f)) { if (in > 20000) Stop(p, s, true); return; }
        if (in < 1500) return;
        s.house = 0; s.past = false; TheyGather(p, s); Black(p, false); Enter(s, Feast); Music(p, s, FeastMusic); Begin(s, TheFeast, Ask); return;
    }
    if (s.apart && (p->GetPhaseMask() & (OwnPhase | 1u)) != OwnPhase) { p->SetPhaseMask((p->GetPhaseMask() & ~1u) | OwnPhase, true); }
    if (!p->HasAura(GhostVisual)) p->AddAura(GhostVisual, p);
    uint32 const look = p->getGender() == GENDER_FEMALE ? 14410 : 14408; if (p->GetDisplayId() != look && p->GetShapeshiftForm() == FORM_NONE) p->SetDisplayId(look);
    // nobody walks out of his own duty
    if (p->GetExactDist2d(Middle.x, Middle.y) > 62.0f || std::abs(p->GetPositionZ() - Deep) > 14.0f) { s.moving = true; p->NearTeleportTo(FireAt.x, FireAt.y, FireAt.z, FireAt.o); s.moving = false; }
    if (s.now - s.music > 95000) Music(p, s, FeastMusic);
    Creature* k = Cast(p, s, AKalendris);
    if (!k || !Cast(p, s, APrince)) { Stop(p, s, true); return; }
    RunScene(p, s);
    if (s.stage == NoEvening || s.scene) return;
    House const& h = Houses[std::min<uint32>(s.house, 2)];
    switch (s.stage)
    {
        case Asked:
            if (s.house == 2 && !s.past) if (Creature* a = Cast(p, s, AAzjtordin)) if (p->GetDistance(a) < 17.0f) { s.past = true; Begin(s, AtHisWine); return; }
            if (s.now - s.warned > 40000) { s.warned = s.now; Tell(p, k, EMOTE_ONESHOT_TALK, Says, s.house == 0 ? "House Merithal." : s.house == 1 ? "House Sorendil." : "House Vael'anore."); }
            break;
        case Going:
        {
            Creature* last = Cast(p, s, h.last); Creature* first = Cast(p, s, h.first);
            if (s.house && !s.said && last && last->GetExactDist2d(166.0f, 595.0f) < 9.0f) { s.said = true; HeFollowsThem(p, s); }
            bool const gone = (!last || !last->IsVisible()) && (!first || !first->IsVisible()) && !k->IsVisible();
            if (gone || in > 75000) { for (uint32 i = h.first; i <= h.last; ++i) Remove(p, s.cast[i]); Vanish(k); ++s.house; Enter(s, Vanished); }
            break;
        }
        case Vanished:
            if (in < 2500) break;
            HeReturns(p, s); Enter(s, Returning);
            if (s.house == 1) Begin(s, AfterMerithal, Ask); else if (s.house == 2) Begin(s, AfterSorendil, Ask); else Begin(s, AfterHer, [](Player*, Evening& t) { Enter(t, TheEnd); });
            break;
        case TheEnd:
            if (Near(p, PrinceAt, 16.0f)) { if (Creature* c = Cast(p, s, APrince)) TurnTo(c, p, 30000); Begin(s, ToThePrince, ItIsOver); }
            else if (s.now - s.warned > 30000) { s.warned = s.now; Tell(p, k, EMOTE_ONESHOT_POINT, Says, "The prince is waiting for you."); }
            break;
        default: break;
    }
}
void LeadThem(Player* p, Evening& s) { Lead(p, s); }

class cots_eldrethalas_player : public PlayerScript
{
public:
    cots_eldrethalas_player() : PlayerScript("cots_eldrethalas_player", { PLAYERHOOK_ON_UPDATE, PLAYERHOOK_ON_BEFORE_LOGOUT, PLAYERHOOK_ON_BEFORE_TELEPORT, PLAYERHOOK_ON_LOGIN }) { }
    void OnPlayerUpdate(Player* p, uint32 diff) override
    {
        if (!p->IsInWorld() || p->GetTeamId(true) != TEAM_HORDE || p->IsBeingTeleported()) return;
        UpdateGate(p, diff); UpdateEvening(p, diff);
        uint32& t = clock(p); if ((t += diff) >= 1000) { t = 0; UpdateStairs(p); }
    }
    void OnPlayerBeforeLogout(Player* p) override { GateClear(p, GateOf(p)); Evening& s = EveningOf(p); bool const inside = s.stage > Leaving; Stop(p, s, false); if (inside) Remember(p, KeptDream, 3); }
    void OnPlayerLogin(Player* p) override
    {
        // he left the game in the middle of the feast: back to the courtyard, before the prince of today sees him
        if (p->GetTeamId(true) != TEAM_HORDE || Remembered(p, KeptDream) != 3) return;
        Remember(p, KeptDream, 0);
        if (p->GetMapId() == Halls) p->m_Events.AddEventAtOffset([p] { if (p->IsInWorld() && p->GetMapId() == Halls) p->TeleportTo(Courtyard.map, Courtyard.x, Courtyard.y, Courtyard.z, Courtyard.o); }, 200ms);
    }
    bool OnPlayerBeforeTeleport(Player* p, uint32 map, float x, float y, float, float, uint32, Unit*) override
    {
        Evening& s = EveningOf(p);
        if (s.moving) return true;
        if (p->GetMapId() != map || p->GetDistance2d(x, y) > 120.0f) { GateClear(p, GateOf(p)); Stop(p, s, false); }
        return true;
    }
private:
    struct Clock : DataMap::Base { uint32 t = 0; };
    static uint32& clock(Player* p) { return p->CustomData.GetDefault<Clock>("children_stairs")->t; }
};
// The Ancient in the courtyard opens her memory.
class cots_eldrethalas_all : public AllCreatureScript
{
public:
    cots_eldrethalas_all() : AllCreatureScript("cots_eldrethalas_all") { }
    // the core gives every second Ancient the look of a man; she is a woman
    void OnCreatureAddWorld(Creature* c) override { if (c->GetEntry() == TheAncient) Helper::Look(c); }
    static bool Waits_(Player* p) { return Open(p, EnoughForEveryone) && !Count(p, EnoughForEveryone, CreditEvening) && EveningOf(p).stage == NoEvening; }
    bool CanCreatureGossipHello(Player* p, Creature* c) override
    {
        if (c->GetEntry() != TheAncient || p->GetTeamId(true) != TEAM_HORDE || !Waits_(p)) return false;
        ClearGossipMenuFor(p); AddGossipItemFor(p, GOSSIP_ICON_CHAT, "I am ready.", GOSSIP_SENDER_MAIN, 9700181);
        if (c->IsQuestGiver()) p->PrepareQuestMenu(c->GetGUID());
        SendGossipMenuFor(p, TextAncient, c);
        return true;
    }
    bool CanCreatureGossipSelect(Player* p, Creature* c, uint32, uint32 action) override
    {
        if (c->GetEntry() != TheAncient || action != 9700181) return false;
        CloseGossipMenuFor(p);
        if (!Waits_(p) || !p->IsAlive() || p->IsInCombat()) return true;
        c->SetFacingToObject(p); c->HandleEmoteCommand(EMOTE_ONESHOT_SPELL_CAST); p->CastSpell(p, TeleportFlash, true);
        Enter(EveningOf(p), Leaving);
        return true;
    }
};
}

bool Cots::ClickEvening(Player* p, Creature* c)
{
    uint32 const e = c->GetEntry();
    if (e < PrinceThen || e > OtherGuest) return false;
    Evening& s = EveningOf(p);
    if (s.stage != Asked || s.scene || c != Cast(p, s, Houses[s.house].first)) return true;
    if (s.house == 0) { CloseGossipMenuFor(p); c->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP); Begin(s, Merithal, LeadThem); return true; }
    ClearGossipMenuFor(p); AddGossipItemFor(p, GOSSIP_ICON_CHAT, "The prince is waiting for you.", GOSSIP_SENDER_MAIN, 9700182);
    AddGossipItemFor(p, GOSSIP_ICON_CHAT, s.house == 1 ? "Do not go in there." : "Run.", GOSSIP_SENDER_MAIN, 9700183);
    SendGossipMenuFor(p, s.house == 1 ? TextSorendil : TextArcanist, c);
    return true;
}
bool Cots::SelectEvening(Player* p, Creature* c, uint32 action)
{
    if (action != 9700182 && action != 9700183) return false;
    CloseGossipMenuFor(p); Evening& s = EveningOf(p);
    if (s.stage != Asked || s.scene || s.house == 0 || c != Cast(p, s, Houses[s.house].first)) return true;
    c->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP); bool const warned = action == 9700183;
    if (s.house == 1) { if (warned) Begin(s, SorendilWarned, LeadThem); else Begin(s, SorendilGoes, LeadThem); }
    else { if (warned) Begin(s, SheIsTold, LeadThem); else Begin(s, SheIsCalled, LeadThem); }
    return true;
}
void AddSC_cots_eldrethalas() { new cots_eldrethalas_player(); new cots_eldrethalas_all(); new cots_felsworn(); new cots_scholar(); new cots_kalendris(); }
