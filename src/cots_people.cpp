// The people of Children of the Sun: those who stand and wait, and those who fight beside the player.
#include "cots_act_two.h"
#include "cots_dire_maul.h"
#include "cots_azshara.h"
#include "cots_scythe.h"
#include "cots_eldrethalas.h"
#include "cots_helper.h"
#include "GameObjectAI.h"
#include "GameTime.h"
#include "GossipDef.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"

namespace
{
// Stands where he has been placed. He takes no part in fights around him.
struct Standing : public ScriptedAI
{
    Standing(Creature* c) : ScriptedAI(c) { me->SetReactState(REACT_PASSIVE); Cots::Helper::Look(me); }
    void AttackStart(Unit*) override { }
    void MoveInLineOfSight(Unit*) override { }
    void DamageTaken(Unit*, uint32& damage, DamageEffectType, SpellSchoolMask) override { damage = 0; }
    void UpdateAI(uint32) override { }
    bool CanBeSeen(Player const* p) override { return Cots::SeenTwo(p, me->GetEntry()) && Cots::SeenDireMaul(p, me->GetEntry()) && Cots::SeenAzshara(p, me->GetEntry()) && Cots::SeenScythe(p, me->GetEntry()); }      // some of them are elsewhere while a quest is under way
};
class cots_person : public CreatureScript
{
public:
    cots_person() : CreatureScript("cots_person") { }
    bool OnGossipHello(Player* p, Creature* c) override { return Cots::Click(p, c) || Cots::ClickTwo(p, c) || Cots::ClickAzshara(p, c) || Cots::ClickScythe(p, c) || Cots::ClickEvening(p, c); }
    bool OnGossipSelect(Player* p, Creature* c, uint32, uint32 action) override
    {
        if (Cots::SelectScythe(p, c, action) || Cots::SelectEvening(p, c, action)) return true;
        if (c->GetEntry() != Cots::MirvedaRuins || action != 9700069) return false;
        p->PlayerTalkClass->SendCloseGossip(); Cots::DreamBegins(p);
        return true;
    }
    CreatureAI* GetAI(Creature* c) const override { return new Standing(c); }
};

// Valanna with her bow, Mirveda with her fire. They keep their distance, and they strike with what they hold when somebody
// comes too close. What they do to an enemy counts as the player's own work: he keeps his experience, his loot and Blizzard's quest items.
struct Companion : public Cots::Helper::AI
{
    Companion(Creature* c) : Cots::Helper::AI(c), archer(c->GetEntry() == Cots::ValannaBeside || c->GetEntry() == Cots::ValannaCanyon || c->GetEntry() == Cots::ValannaWaits || c->GetEntry() == Cots::ValannaRidge), blade(c->GetEntry() == Cots::ZentariBeside || c->GetEntry() == Cots::SarophasLedge || c->GetEntry() == Cots::CyssaGate) { reach = 0.0f; }      // they never pick a fight of their own
    bool const archer, blade;      // with a bow, or at close quarters; otherwise with fire
    uint32 shot = 500;
    static constexpr float Far = 22.0f;
    static constexpr uint32 Shoot = 6660, Fireball = 20793;
    void AttackStart(Unit* who) override
    {
        Cots::Helper::Home(me);
        if (who && me->Attack(who, true)) me->GetMotionMaster()->MoveChase(who, blade ? 0.0f : Far);
    }
    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType, SpellSchoolMask) override
    {
        Creature* c = victim ? victim->ToCreature() : nullptr; Player* p = Cots::Helper::Master(me);
        if (!c || !p || !damage || !p->IsInMap(c)) return;
        if (!c->hasLootRecipient()) c->SetLootRecipient(p);
        if (c->isTappedBy(p)) c->LowerPlayerDamageReq(std::min(damage, c->GetHealth()));
    }
    void Idle(uint32 diff) override
    {
        // whoever is at their own throat comes first
        if (!me->IsImmuneToNPC()) for (Unit* u : me->getAttackers()) if (Creature* c = u->ToCreature()) if (me->GetDistance(c) < 40.0f) { Cots::Helper::Engage(me, c); if (me->GetVictim()) return; }
        Cots::Helper::AI::Idle(diff);
        if (me->GetVictim() || look != 1000) return;       // looked this very moment and found nobody: the player's own enemy, then
        Player* p = Cots::Helper::Master(me);
        Unit* foe = p && p->IsInCombat() ? p->GetVictim() : nullptr;
        if (foe && foe->ToCreature() && foe->IsInCombat() && me->GetDistance(foe) < 40.0f) Cots::Helper::Engage(me, foe);
    }
    void UpdateAI(uint32 diff) override
    {
        if (me->IsInCombat() || me->GetVictim()) Cots::Helper::Home(me);
        if (!Keep())
        {
            if ((rest += diff) >= 2000) { rest = 0; if (!me->IsInCombat() && me->GetHealth() < me->GetMaxHealth()) me->ModifyHealth(int32(me->CountPctFromMaxHealth(8))); }
            Idle(diff);
            return;
        }
        Unit* v = me->GetVictim();
        shot = shot > diff ? shot - diff : 0;
        if (blade || me->IsWithinMeleeRange(v)) { Strike(diff); return; }
        if (me->HasUnitState(UNIT_STATE_CASTING | UNIT_STATE_LOST_CONTROL)) return;
        if (me->GetDistance(v) > Far + 6.0f || !me->IsWithinLOSInMap(v))
        {
            if (!me->isMoving() && (away += diff) >= 1500) { away = 0; me->GetMotionMaster()->Clear(); me->GetMotionMaster()->MoveChase(v, me->IsWithinLOSInMap(v) ? Far : 3.0f); }
            return;
        }
        away = 0;
        if (shot) return;
        if (me->isMoving()) me->StopMoving();
        me->SetFacingToObject(v);
        if (archer) { me->SetSheath(SHEATH_STATE_RANGED); me->CastSpell(v, Shoot, false); shot = 2300; }
        else { me->CastSpell(v, Fireball, false); shot = 3800; }
    }
};
// A soldier in the war for Deatholme. He fights whatever stands near his place, and he can fall. He wears an enemy down but
// leaves the last blows to the player, so that no kill for a quest is lost to him.
struct Soldier : public Cots::Helper::Brawler
{
    Soldier(Creature* c) : Brawler(c), place(c->GetPosition()) { }
    Position const place; uint32 look = 1500;
    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType, SpellSchoolMask) override
    {
        Creature* c = victim ? victim->ToCreature() : nullptr; Player* p = Cots::Helper::Master(me);
        if (!c) return;
        uint32 const floor = c->CountPctFromMaxHealth(40);
        damage = c->GetHealth() <= floor ? 0 : std::min(damage, c->GetHealth() - floor);
        if (p && damage) c->LowerPlayerDamageReq(damage);
    }
    void UpdateAI(uint32 diff) override
    {
        if (Keep()) { if (me->GetDistance2d(place.GetPositionX(), place.GetPositionY()) > 40.0f) { Leave(); return; } Strike(diff); return; }
        if (look > diff) { look -= diff; return; }
        look = 2000;
        if (Creature* c = Cots::Helper::NearestFoe(me, 22.0f)) { Cots::Helper::Engage(me, c); if (me->GetVictim()) return; }
        if (!me->IsInCombat() && me->GetHealth() < me->GetMaxHealth()) me->ModifyHealth(int32(me->CountPctFromMaxHealth(10)));
        if (!me->isMoving() && me->GetExactDist2d(&place) > 3.0f) { me->SetWalk(false); me->GetMotionMaster()->MovePoint(0, place); }
    }
};
class cots_soldier : public CreatureScript { public: cots_soldier() : CreatureScript("cots_soldier") { } CreatureAI* GetAI(Creature* c) const override { return new Soldier(c); } };

// Those who step into the way. They wait until they are set on somebody, and they call nobody to their side.
struct Foe : public ScriptedAI
{
    Foe(Creature* c) : ScriptedAI(c) { me->SetReactState(REACT_DEFENSIVE); }
    void Reset() override { me->SetNoCallAssistance(true); }
    void JustEngagedWith(Unit*) override { me->SetNoCallAssistance(true); }
    void UpdateAI(uint32) override { if (UpdateVictim()) DoMeleeAttackIfReady(); }
};
class cots_foe : public CreatureScript { public: cots_foe() : CreatureScript("cots_foe") { } CreatureAI* GetAI(Creature* c) const override { return new Foe(c); } };

// Magister Vaelorin between his two patients: a few seconds of work at each bed.
struct Healer : public Standing
{
    Healer(Creature* c) : Standing(c) { }
    uint32 wait = 3000, bed = 0; bool walking = false;
    void UpdateAI(uint32 diff) override
    {
        static Position const beds[] = { { 2340.1038f, -2579.8599f, 102.77398f, 4.5097046f }, { 2335.4497f, -2577.7017f, 102.77398f, 3.5711536f } };
        if (wait > diff) { wait -= diff; return; }
        if (walking)
        {
            if (me->isMoving()) { wait = 300; return; }
            walking = false; me->SetFacingTo(beds[bed].GetOrientation());
            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, urand(0, 1) ? EMOTE_STATE_USE_STANDING : EMOTE_STATE_WORK_SHEATHED); wait = urand(8000, 14000);
            return;
        }
        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0); bed ^= 1; walking = true; wait = 1200; me->SetWalk(true);
        me->GetMotionMaster()->MovePoint(0, beds[bed], FORCED_MOVEMENT_WALK, 0.0f, false);
    }
};
class cots_healer : public CreatureScript
{
public:
    cots_healer() : CreatureScript("cots_healer") { }
    bool OnGossipHello(Player*, Creature* c) override { if (Healer* h = dynamic_cast<Healer*>(c->AI())) if (!h->walking) h->wait = std::max<uint32>(h->wait, 20000); return false; }      // he stays while somebody talks to him
    CreatureAI* GetAI(Creature* c) const override { return new Healer(c); }
};

// Six draenei who walk the road west of the Harborage in single file, there and back, whether anybody is watching or not. All six go
// by the same clock, so the line holds even if one of them has been in a fight or has only just come back.
struct Walker : public ScriptedAI
{
    Walker(Creature* c) : ScriptedAI(c), number(c->GetSpawnId() >= Cots::SpawnPathfinder ? c->GetSpawnId() - Cots::SpawnPathfinder : 0) { me->SetReactState(REACT_DEFENSIVE); }
    uint32 const number; uint32 look = 500; uint32 leg = 0xffffffff;
    static constexpr float Pace = 2.5f, Gap = 3.2f, Pause = 4.0f;
    struct Point { float x, y, z; };
    static std::vector<Point> const& Way()
    {
        static std::vector<Point> const w = { { -10113.285f, -2824.5864f, 22.0f }, { -10123.744f, -2838.2754f, 22.24f }, { -10141.322f, -2840.0552f, 22.13f }, { -10152.294f, -2844.7554f, 21.59f }, { -10164.217f, -2842.2517f, 19.72f }, { -10180.519f, -2841.7642f, 18.44f },
            { -10196.043f, -2842.9612f, 19.07f }, { -10209.636f, -2843.142f, 22.2f }, { -10248.229f, -2836.293f, 22.02f }, { -10251.678f, -2881.3906f, 21.87f }, { -10253.066f, -2931.7598f, 20.96f }, { -10254.31f, -2979.9724f, 21.35f } };
        return w;
    }
    static float Length() { static float const l = [] { float t = 0; auto const& w = Way(); for (std::size_t i = 1; i < w.size(); ++i) t += std::hypot(w[i].x - w[i - 1].x, w[i].y - w[i - 1].y); return t; }(); return l; }
    static Point At(float d)
    {
        auto const& w = Way();
        for (std::size_t i = 1; i < w.size(); ++i)
        {
            float const l = std::hypot(w[i].x - w[i - 1].x, w[i].y - w[i - 1].y);
            if (d <= l || i + 1 == w.size()) { float const t = std::clamp(d / l, 0.0f, 1.0f); return { w[i - 1].x + (w[i].x - w[i - 1].x) * t, w[i - 1].y + (w[i].y - w[i - 1].y) * t, w[i - 1].z + (w[i].z - w[i - 1].z) * t }; }
            d -= l;
        }
        return w.back();
    }
    void Reset() override { leg = 0xffffffff; look = 1000; me->SetNoCallAssistance(true); }
    void JustEngagedWith(Unit*) override { me->SetNoCallAssistance(true); leg = 0xffffffff; }
    void EnterEvadeMode(EvadeReason why) override { Cots::Helper::Home(me); ScriptedAI::EnterEvadeMode(why); }      // where he is now, not where he set out
    void UpdateAI(uint32 diff) override
    {
        if (me->IsInCombat() || me->GetVictim()) { if (UpdateVictim()) DoMeleeAttackIfReady(); return; }
        if (look > diff) { look -= diff; return; }
        look = 700;
        if (me->IsInEvadeMode()) return;
        float const back = Gap * 5.0f, first = back - Gap * float(number), run = Length() - back;      // everybody walks the same stretch, each from his own place in the line
        double const lap = run / Pace + Pause, t = double(GameTime::GetGameTimeMS().count() % 86400000000LL) / 1000.0;
        uint64 const n = uint64(t / lap); float const in = float(t - double(n) * lap); bool const there = n % 2 == 0;
        if (uint32(n) == leg) return;
        float const gone = std::min(in * Pace, run), from = first + (there ? gone : run - gone), to = first + (there ? run : 0.0f), left = float(lap) - Pause - in;
        if (left < 2.0f) return;        // the others are turning round
        leg = uint32(n);
        // far from where he belongs (his part of the world has been asleep, or he has only just come back): he is put there
        if (Point const q = At(from); me->GetExactDist2d(q.x, q.y) > 60.0f)
        {
            float const z = me->GetMap()->GetHeight(me->GetPhaseMask(), q.x, q.y, q.z + 3.0f, true, 8.0f);
            me->NearTeleportTo(q.x, q.y, std::isfinite(z) && std::abs(z - q.z) < 6.0f ? z : q.z, me->GetOrientation());
        }
        std::vector<Position> way; float const step = there ? 4.0f : -4.0f; float length = 0.0f; Point last{ me->GetPositionX(), me->GetPositionY(), 0.0f };
        auto add = [&](float d) { Point const q = At(d); length += std::hypot(q.x - last.x, q.y - last.y); last = q; way.push_back({ q.x, q.y, q.z, 0.0f }); };
        for (float d = from + step; there ? d < to : d > to; d += step) add(d);
        add(to);
        Point const a = At(to), b = At(there ? to - 2.0f : to + 2.0f);
        way.back().SetOrientation(std::atan2(b.y - a.y, b.x - a.x) < 0 ? std::atan2(b.y - a.y, b.x - a.x) + 2 * float(M_PI) : std::atan2(b.y - a.y, b.x - a.x));       // he has already turned round
        float const pace = std::clamp(length / left, 1.5f, 6.5f);
        Cots::Route::Go(me, way, pace > 3.5f, [](Creature*) { }, pace);
    }
};
class cots_pathfinder : public CreatureScript { public: cots_pathfinder() : CreatureScript("cots_pathfinder") { } CreatureAI* GetAI(Creature* c) const override { return new Walker(c); } };

class cots_companion : public CreatureScript
{
public:
    cots_companion() : CreatureScript("cots_companion") { }
    bool OnGossipHello(Player* p, Creature* c) override { return Cots::ClickScythe(p, c); }
    bool OnGossipSelect(Player* p, Creature* c, uint32, uint32 action) override { return Cots::SelectScythe(p, c, action); }
    CreatureAI* GetAI(Creature* c) const override { return new Companion(c); }
};
}
// The three letters at Forest Song: nothing to be opened by anybody who isn't looking for them.
class cots_letter : public GameObjectScript
{
public:
    cots_letter() : GameObjectScript("cots_letter") { }
    struct Letter : public GameObjectAI { Letter(GameObject* g) : GameObjectAI(g) { g->SetGameObjectFlag(GO_FLAG_INTERACT_COND); } };
    GameObjectAI* GetAI(GameObject* g) const override { return new Letter(g); }
};
void AddSC_cots_people() { new cots_letter(); new cots_person(); new cots_companion(); new cots_soldier(); new cots_foe(); new cots_healer(); new cots_pathfinder(); }
