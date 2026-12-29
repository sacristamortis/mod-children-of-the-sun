// Children of the Sun, quest 169: the Firemane attack Brackenwall from the west, from the north and through the main gate. Everything
// here exists for one player, in a phase of his own. The gates, the roads and Balandar's place are the author's (27 December 2026).
// Six ogres stand with him, each as strong as two. The Firemane come as they always did.
// Balandar cannot die, two ogres always stay on their feet, and the player is struck down instead of killed.
#include "cots_azshara.h"
#include "cots_common.h"
#include "AllCreatureScript.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include <map>

namespace
{
using namespace Cots;
enum Numbers : uint32
{
    MiddleOfTheLine = 121169, BalandarStock = 17095, Ogre = 9700238, Balandar = 9700239, FiremaneScout = 9700243, FiremaneAshTail, FiremaneScalebane, SearingWhelp, FiremaneCaptain, CreditHeld = 9700248, TextReady = 9700004,
    Tick = 500, Horn = 7054
};
using Way = std::vector<Position>;
Way const West = { { -3109.0024f, -2760.4285f, 34.864f }, { -3104.751f, -2799.621f, 33.99f }, { -3094.4805f, -2817.6812f, 34.494f } };
Way const North = { { -3029.2004f, -2827.9011f, 33.552f }, { -3050.6748f, -2818.8706f, 33.143f }, { -3074.2297f, -2826.5154f, 33.552f }, { -3092.3665f, -2817.968f, 34.378f } };
Way const Inward = { { -3092.6f, -2838.0f, 34.6f }, { -3092.2f, -2857.0f, 34.7f }, { -3097.0f, -2868.5f, 34.7f } };       // from the outer gate through the inner one
Way const East = { { -3148.1025f, -2979.969f, 31.011f }, { -3144.7888f, -2963.428f, 34.397f }, { -3140.4363f, -2940.6135f, 34.039f }, { -3136.3f, -2908.0f, 34.4f } };
constexpr Place Main{ 1, -3134.7498f, -2895.9773f, 34.504406f, 4.6080484f }, Village{ 1, -3120.0f, -2870.0f, 34.5f, 0.0f };
// their places: at the outer gate, inside the inner one, and before the main gate
Position const AtTheGate[] = { { -3094.3f, -2826.5f, 34.6f, 1.3f }, { -3090.4f, -2823.0f, 34.6f, 1.2f }, { -3097.8f, -2822.0f, 34.6f, 1.3f }, { -3094.0f, -2831.5f, 34.6f, 1.3f } };
Position const Inner[] = { { -3098.5f, -2874.5f, 34.7f, 1.3f }, { -3093.8f, -2871.0f, 34.7f, 1.4f }, { -3102.5f, -2870.5f, 34.7f, 1.0f }, { -3090.0f, -2875.0f, 34.6f, 1.6f }, { -3098.0f, -2879.5f, 34.7f, 1.3f } };
Position Before(float ahead, float side) { float const c = std::cos(Main.o), s = std::sin(Main.o); return { Main.x + ahead * c - side * s, Main.y + ahead * s + side * c, Main.z, Main.o }; }

enum Stage : uint8 { Nothing, Rally, TheWest, TheNorth, Inside, ToTheMain, TheMain, Won, Leaving };
struct Soul { ObjectGuid guid; bool foe; Way const* way; bool inward; int8 lane; Position post; bool counted; bool runs; };
struct Battle;
enum Who : uint32 { Bal, AnOgre, Another, TheCaptain, He = 100, NoOne = 101 };
struct Line { uint32 who, to, wait, emote; bool yell; char const* text; void (*also)(Player*, Battle&) = nullptr; };
struct Battle : DataMap::Base
{
    uint32 timer = 0; Stage stage = Nothing; uint32 in = 0, wave = 0, outside = 1, ogres = 0, foes = 0, down = 0; float fury = 1.0f; uint32 keep = 2; bool struck = false, met = false; uint32 began = 0;
    ObjectGuid balandar, captain; std::vector<Soul> souls;
    Line const* scene = nullptr; std::size_t lines = 0, at = 0; uint32 wait = 0;
};
Battle& Of(Player* p) { return *p->CustomData.GetDefault<Battle>("children_brackenwall"); }
void Go(Battle& b, Stage s) { b.stage = s; b.in = 0; b.wave = 0; b.began = 0; b.keep = 2; }
// How hard the Firemane strike the ogres: one of them falls every so often, until as many are left as there should be.
void Toll(Battle& b, uint32 every, uint32 least)
{
    if (!b.began) b.began = b.ogres;
    uint32 const fallen = b.in / every, left = std::max(least, b.began > fallen ? b.began - fallen : 0u);
    b.fury = b.ogres > left ? 14.0f : 1.2f; b.keep = std::max(2u, left);
}

struct Fighter : public Cots::Helper::Brawler
{
    Fighter(Creature* c) : Brawler(c) { Cots::Helper::Look(me); }
    uint32 look = 1000;
    void DamageTaken(Unit* by, uint32& damage, DamageEffectType, SpellSchoolMask) override
    {
        Player* p = Cots::Helper::Master(me);
        if (!p || (me->GetEntry() != Ogre && me->GetEntry() != Balandar)) return;
        Battle& b = Of(p);
        if (by && by->IsCreature()) damage = uint32(float(damage) * (me->GetEntry() == Balandar ? std::min(b.fury, 2.0f) : b.fury));
        uint32 const least = me->GetEntry() == Balandar ? me->CountPctFromMaxHealth(20) : b.ogres <= b.keep ? me->CountPctFromMaxHealth(10) : 0;
        if (least) damage = me->GetHealth() <= least ? 0 : std::min(damage, me->GetHealth() - least);
        else if (damage >= me->GetHealth() && b.ogres) --b.ogres;      // one at a time: the next one is safe until it is his turn
    }
    void UpdateAI(uint32 diff) override
    {
        if (me->IsInCombat() || me->GetVictim()) Cots::Helper::Home(me);
        if (!Keep()) return;
        if (look > diff) look -= diff; else { look = 1000; if (me->GetEntry() >= FiremaneScout) Choose(); }
        Strike(diff);
    }
};
class cots_brackenwall : public CreatureScript { public: cots_brackenwall() : CreatureScript("cots_brackenwall") { } CreatureAI* GetAI(Creature* c) const override { return new Fighter(c); } };
void Drop(Creature* c) { if (Fighter* f = dynamic_cast<Fighter*>(c->AI())) f->Leave(); c->GetMotionMaster()->Clear(); c->StopMoving(); }

float Ground(Player* p, float x, float y, float z) { float const g = p->GetMap()->GetHeight(p->GetPhaseMask(), x, y, z + 4.0f, true, 14.0f); return std::isfinite(g) && std::abs(g - z) < 5.0f ? g : z; }
Creature* Add(Player* p, Battle& b, uint32 entry, Position const& at, Way const* way = nullptr, int8 lane = 0, bool inward = false)
{
    Creature* c = p->SummonCreature(entry, at.GetPositionX(), at.GetPositionY(), Ground(p, at.GetPositionX(), at.GetPositionY(), at.GetPositionZ()), at.GetOrientation(), TEMPSUMMON_MANUAL_DESPAWN, 0, nullptr, true);
    if (!c) return nullptr;
    c->setActive(true); c->SetVisibilityDistanceOverride(VisibilityDistanceType::Large); c->SetSheath(SHEATH_STATE_MELEE);
    if (!way) { Against(c, 14); c->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY1H); }
    b.souls.push_back({ c->GetGUID(), way != nullptr, way, inward, lane, at, false, false });
    return c;
}
void Three(Player* p, Battle& b, Way const& way, bool inward, uint32 first, uint32 middle, uint32 last)
{
    uint32 const e[] = { first, middle, last }; float const o = std::atan2(way[1].GetPositionY() - way[0].GetPositionY(), way[1].GetPositionX() - way[0].GetPositionX());
    for (int8 k = -1; k <= 1; ++k) Add(p, b, e[k + 1], { way[0].GetPositionX() - 2.0f * k * std::sin(o), way[0].GetPositionY() + 2.0f * k * std::cos(o), way[0].GetPositionZ(), o }, &way, k, inward);
}

// ---- walking the ways, at most three side by side
Position Beside(Way const& w, std::size_t i, int8 lane)
{
    Position const& a = w[i ? i - 1 : 0]; Position const& c = w[i ? i : 1];
    float const o = std::atan2(c.GetPositionY() - a.GetPositionY(), c.GetPositionX() - a.GetPositionX());
    return { w[i].GetPositionX() - 2.0f * lane * std::sin(o), w[i].GetPositionY() + 2.0f * lane * std::cos(o), w[i].GetPositionZ(), o };
}
bool Along(Creature* c, Way const& w, int8 lane)      // true once he is at the end of it
{
    std::size_t best = 0; float near = 1e9f;
    for (std::size_t i = 0; i < w.size(); ++i) if (float const f = c->GetExactDist2d(w[i].GetPositionX(), w[i].GetPositionY()); f < near) { near = f; best = i; }
    if (best + 1 == w.size() && near < 5.0f) return true;
    if (!c->movespline->Finalized()) return false;
    if (best + 1 < w.size())
    {
        float const leg = std::hypot(w[best + 1].GetPositionX() - w[best].GetPositionX(), w[best + 1].GetPositionY() - w[best].GetPositionY());
        if (near < 3.0f || c->GetExactDist2d(w[best + 1].GetPositionX(), w[best + 1].GetPositionY()) < leg) ++best;
    }
    Way rest; for (std::size_t i = best; i < w.size(); ++i) rest.push_back(Beside(w, i, lane));
    if (near > 16.0f)
    {
        c->SetWalk(false); c->GetMotionMaster()->Clear(); c->GetMotionMaster()->MovePoint(0, rest[0].GetPositionX(), rest[0].GetPositionY(), rest[0].GetPositionZ(), FORCED_MOVEMENT_RUN, 0.0f, 0.0f, true, true);
        return false;
    }
    Cots::Route::Go(c, rest, true, [](Creature*) { });
    return false;
}
void Post(Creature* c, Position const& a)
{
    if (!c->movespline->Finalized() || c->GetExactDist2d(&a) < 2.0f) return;
    c->SetWalk(false); c->GetMotionMaster()->Clear(); c->GetMotionMaster()->MovePoint(0, a.GetPositionX(), a.GetPositionY(), a.GetPositionZ(), FORCED_MOVEMENT_RUN, 0.0f, a.GetOrientation(), true, true);
}

// ---- what is said
constexpr bool Loud = true, Soft = false;
constexpr uint32 Ask = EMOTE_ONESHOT_QUESTION, Talks_ = EMOTE_ONESHOT_TALK, Shouts = EMOTE_ONESHOT_SHOUT, Points = EMOTE_ONESHOT_POINT, Cries = EMOTE_ONESHOT_EXCLAMATION;
constexpr Line ToTheGate[] = {
    { Bal, He, 1500, Cries, Loud, "The Enforcers are out on the roads. The village stands or falls with us!" }, { Bal, AnOgre, 0, Points, Loud, "To the back gate, all of you! Come, $N!" },
    { AnOgre, Bal, 6500, Talks_, Soft, "Little cousin stand behind us!" }, { Bal, AnOgre, 0, EMOTE_ONESHOT_NO, Soft, "Little cousin stands in the center!" } };
constexpr Line FromTheWest[] = { { Bal, NoOne, 500, Points, Loud, "Here they come! Hold the gate!" } };
constexpr Line FromTheNorth[] = { { AnOgre, Bal, 500, Points, Loud, "More! That way! Many more!" }, { Bal, NoOne, 0, Shouts, Loud, "Hold together! Let none of them pass!" } };
constexpr Line FallBack[] = { { Bal, NoOne, 300, Shouts, Loud, "Too many! Fall back! Through the inner gate!" }, { Another, Bal, 5000, Points, Loud, "Here! Between huts! Smash here!" } };
constexpr Line NowTheMain[] = {
    { AnOgre, Bal, 500, EMOTE_ONESHOT_LAUGH, Soft, "Ha! No more lizards!" }, { Another, Bal, 2800, Points, Loud, "Main gate! Big ones! Come quick!" }, { Bal, He, 2600, Points, Loud, "The main gate! With me, $N!" } };
constexpr Line BeforeTheEnd[] = {
    { Bal, He, 5500, Talks_, Soft, "Stay at my side, $N. Their captain is mine." }, { AnOgre, Bal, 0, Talks_, Soft, "Little brother stay in middle. We watch sides." }, { Bal, NoOne, 4500, Points, Loud, "Here they are! For Quel'Thalas! For Brackenwall!" } };
constexpr Line HeIsHere[] = { { TheCaptain, Bal, 6500, Talks_, Loud, "An elf in the mud with ogres! Did nobody else want you?" }, { Bal, TheCaptain, 0, Cries, Loud, "I stand where I have chosen to stand, worm! Come and move me!" } };
constexpr Line AllDead[] = {
    { Bal, He, 2500, Ask, Soft, "Report! Is anything still moving out there?" }, { AnOgre, Bal, 0, EMOTE_ONESHOT_YES, Soft, "All dead. Little brother hit one on nose!" }, { Bal, AnOgre, 0, Cries, Soft, "So I did. I trust that everybody saw it." },
    { AnOgre, Bal, 0, EMOTE_ONESHOT_ROAR, Loud, "All see!" }, { Bal, NoOne, 3500, 0, Soft, "See to the wounded. And bring me the names of the fallen." } };
constexpr Line GetUpNow[] = { { AnOgre, He, 300, EMOTE_ONESHOT_KNEEL, Soft, "Small one get up! Sleep later!" } };
template <std::size_t N> bool Begin(Battle& b, Line const (&l)[N], bool now = false) { if (b.scene && !now) return false; b.scene = l; b.lines = N; b.at = 0; b.wait = l[0].wait; return true; }
Creature* Person(Player* p, Battle& b, uint32 who)
{
    if (who == Bal) return Find(p, b.balandar);
    if (who == TheCaptain) return Find(p, b.captain);
    if (who != AnOgre && who != Another) return nullptr;
    std::vector<Creature*> l; for (Soul const& s : b.souls) if (!s.foe && s.guid != b.balandar) if (Creature* c = Find(p, s.guid)) if (c->IsAlive()) l.push_back(c);
    std::sort(l.begin(), l.end(), [p](Creature* x, Creature* y) { return p->GetDistance(x) < p->GetDistance(y); });
    return l.empty() ? nullptr : l[who == Another && l.size() > 1 ? 1 : 0];
}
void Speak(Player* p, Battle& b, Line const& l)
{
    Creature* c = Person(p, b, l.who);
    if (!c || !c->IsAlive()) return;
    Creature* to = Person(p, b, l.to);
    if (l.to == He) TurnTo(c, p, 4000); else if (to) { TurnTo(c, to, 4000); TurnTo(to, c, 4000); }
    WorldPacket data; ChatHandler::BuildChatPacket(data, l.yell ? CHAT_MSG_MONSTER_YELL : CHAT_MSG_MONSTER_SAY, LANG_UNIVERSAL, c, p, ForPlayer(p, l.text)); p->SendDirectMessage(&data);
    if (l.emote && !c->GetVictim()) c->HandleEmoteCommand(l.emote);
}
void RunScene(Player* p, Battle& b)
{
    if (!b.scene) return;
    if (b.wait > Tick) { b.wait -= Tick; return; }
    Line const& l = b.scene[b.at];
    Speak(p, b, l);
    if (++b.at >= b.lines) { b.scene = nullptr; return; }
    b.wait = b.scene[b.at].wait ? b.scene[b.at].wait : 1300 + 42 * uint32(std::strlen(l.text));
}

// ---- the end of it, whatever way it came
void End(Player* p, Battle& b)
{
    if (b.stage == Nothing) return;
    for (Soul& s : b.souls) Remove(p, s.guid);
    b.souls.clear(); b.balandar.Clear(); b.captain.Clear(); b.scene = nullptr; b.stage = Nothing; b.struck = false; b.down = 0;
    p->CombatStop(true); Black(p, false); p->SetPhaseMask(b.outside, true);
}
void Start(Player* p, Battle& b)
{
    b.outside = std::max<uint32>(1, p->GetPhaseMask() & ~DreamPhase); b.struck = false; b.down = 0; b.fury = 1.0f; b.scene = nullptr; b.ogres = 4; b.met = false;
    Creature* was = p->FindNearestCreature(BalandarStock, 30.0f, true); Position at = was ? was->GetPosition() : p->GetPosition();
    p->Dismount(); p->CombatStop(true); p->SetPhaseMask(DreamPhase, true); p->PlayDirectSound(Horn, p);
    Go(b, Rally);
    if (Creature* c = Add(p, b, Balandar, at)) b.balandar = c->GetGUID();
    b.souls.back().post = AtTheGate[0];
    for (uint32 i = 1; i < std::size(AtTheGate); ++i)      // some of them are at the gate already, the others come running with him
        if (Add(p, b, Ogre, i < 3 ? AtTheGate[i] : Position(at.GetPositionX() + 5.0f * std::cos(1.3f * i), at.GetPositionY() + 5.0f * std::sin(1.3f * i), at.GetPositionZ(), at.GetOrientation()))) b.souls.back().post = AtTheGate[i];
    Add(p, b, Ogre, Inner[std::size(Inner) - 1]);
    Begin(b, ToTheGate);
}
void Send(Player* p, Battle& b, Position const* posts, std::size_t n)
{
    std::size_t k = 1;
    for (Soul& s : b.souls)
    {
        Creature* c = Find(p, s.guid);
        if (s.foe || !c || !c->IsAlive()) continue;
        Drop(c); c->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
        s.post = s.guid == b.balandar ? posts[0] : posts[k < n ? k++ : n - 1]; s.runs = true;
    }
}
struct Live { Soul* s; Creature* c; uint32 on; };
void Everybody(Player* p, Battle& b)
{
    std::vector<Live> ours, theirs; uint32 onPlayer = 0;
    for (Soul& s : b.souls)
    {
        Creature* c = Find(p, s.guid);
        if (!c) { s.guid.Clear(); continue; }
        if (!c->IsAlive()) { if (!s.counted) { s.counted = true; c->DespawnOrUnsummon(s.foe ? 40s : 200s); } continue; }
        (s.foe ? theirs : ours).push_back({ &s, c, 0 });
    }
    b.ogres = uint32(ours.size()) - (b.balandar ? 1 : 0); b.foes = uint32(theirs.size());
    auto after = [](std::vector<Live>& l, Unit* v) { for (Live& x : l) if (x.c == v) { ++x.on; return; } };
    for (Live& f : theirs) if (Unit* v = f.c->GetVictim()) { if (v == p) ++onPlayer; else after(ours, v); }
    for (Live& e : ours) if (Unit* v = e.c->GetVictim()) after(theirs, v);
    auto choose = [&](Live& me, std::vector<Live>& from, float range, float each) -> Unit*
    {
        Unit* best = nullptr; float score = 1e9f;
        for (Live& x : from) { if (x.s->runs) continue; float const far = me.c->GetDistance(x.c), v = far + each * float(x.on); if (far <= range && v < score && me.c->IsWithinLOSInMap(x.c)) { score = v; best = x.c; } }
        if (me.s->foe && !b.down && p->IsAlive() && onPlayer < (b.stage >= TheMain ? 3u : 2u)) if (float const far = me.c->GetDistance(p); far <= range && far + 4.0f + 7.0f * float(onPlayer) < score && me.c->IsWithinLOSInMap(p)) best = p;
        if (best == p) ++onPlayer; else if (best) after(from, best);
        return best;
    };
    for (Live& f : theirs)
    {
        Creature* c = f.c;
        if (Unit* v = c->GetVictim()) { if (v == p && b.down) Drop(c); continue; }
        Way w = *f.s->way; if (f.s->inward) w.insert(w.end(), Inward.begin(), Inward.end());
        bool const there = Along(c, w, f.s->lane);
        if (Unit* u = c->GetEntry() == FiremaneCaptain && Find(p, b.balandar) && c->GetDistance(Find(p, b.balandar)) < 16.0f ? Find(p, b.balandar) : choose(f, ours, there ? 70.0f : 13.0f, 6.0f)) { c->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0); Cots::Helper::Engage(c, u); }
        else if (there && !f.s->inward && b.stage >= Inside && f.s->way != &East) f.s->inward = true;      // the gate is open
    }
    for (Live& e : ours)
    {
        Creature* c = e.c; Soul& s = *e.s;
        if (s.runs) { if (c->GetExactDist2d(&s.post) < 3.0f) { s.runs = false; c->SetFacingTo(s.post.GetOrientation()); c->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY1H); } else { if (c->GetVictim()) Drop(c); Post(c, s.post); } continue; }
        if (c->GetVictim()) { if (c->GetExactDist2d(&s.post) > 22.0f) Drop(c); else continue; }
        if (Unit* u = choose(e, theirs, 17.0f, 4.0f)) { c->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0); Cots::Helper::Engage(c, u); continue; }
        if (c->GetExactDist2d(&s.post) > 2.5f) Post(c, s.post);
        else if (b.stage < Won && !c->isMoving() && c->GetUInt32Value(UNIT_NPC_EMOTESTATE) != EMOTE_STATE_READY1H) c->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY1H);
        if (!c->IsInCombat() && c->GetHealth() < c->GetMaxHealth()) c->ModifyHealth(int32(c->CountPctFromMaxHealth(2)));
    }
    b.souls.erase(std::remove_if(b.souls.begin(), b.souls.end(), [](Soul const& s) { return s.guid.IsEmpty(); }), b.souls.end());
}
void PickUp(Player* p, Battle& b)
{
    if (b.struck && !b.down)
    {
        b.struck = false; b.down = 3500; p->CombatStop(true); Black(p, true);
        for (Soul& s : b.souls) if (Creature* c = Find(p, s.guid)) if (c->GetVictim() == p) Drop(c);
    }
    if (!b.down || (b.down -= std::min<uint32>(b.down, Tick))) return;
    p->SetHealth(p->CountPctFromMaxHealth(75)); if (p->GetMaxPower(POWER_MANA)) p->SetPower(POWER_MANA, std::max(p->GetPower(POWER_MANA), p->GetMaxPower(POWER_MANA) / 2));
    Black(p, false);
    if (Creature* c = Find(p, b.balandar)) p->NearTeleportTo(c->GetPositionX() - 3.0f * std::cos(c->GetOrientation()), c->GetPositionY() - 3.0f * std::sin(c->GetOrientation()), c->GetPositionZ() + 0.3f, c->GetOrientation());
    Begin(b, GetUpNow);
}
struct Wave { uint32 at; Way const* way; uint32 a, b, c; };
constexpr uint32 S = FiremaneScout, A = FiremaneAshTail, B = FiremaneScalebane, W = SearingWhelp;
Wave const InTheWest[] = { { 1000, &West, S, S, S }, { 10000, &West, S, W, S }, { 19000, &West, A, S, A } };
Wave const InTheNorth[] = { { 500, &North, S, A, S }, { 7000, &North, W, B, W }, { 13000, &West, S, S, S }, { 17000, &North, A, B, A } };
Wave const WithinTheWalls[] = { { 500, &North, S, A, S }, { 5000, &West, W, A, W }, { 11000, &North, A, B, A } };
Wave const AtTheMain[] = { { 5000, &East, S, S, S }, { 11000, &East, S, A, S }, { 17000, &East, W, A, W }, { 22000, &East, A, B, A }, { 27000, &East, S, A, S }, { 33000, &East, B, FiremaneCaptain, B } };
template <std::size_t N> bool Waves(Player* p, Battle& b, Wave const (&l)[N], bool inward = false)
{
    if (b.wave < N && b.in >= l[b.wave].at)
    {
        Wave const& w = l[b.wave++]; Three(p, b, *w.way, inward, w.a, w.b, w.c);
        for (Soul const& s : b.souls) if (Creature* c = Find(p, s.guid)) if (c->GetEntry() == FiremaneCaptain) b.captain = s.guid;
    }
    return b.wave >= N;
}
void Update(Player* p, Battle& b)
{
    b.in += Tick;
    if (p->GetPhaseMask() != DreamPhase) p->SetPhaseMask(DreamPhase, true);
    PickUp(p, b); Everybody(p, b); RunScene(p, b);
    Creature* bal = Find(p, b.balandar);
    if (!bal) { End(p, b); return; }
    switch (b.stage)
    {
        case Rally:
            if (b.in == 5000) for (Soul& s : b.souls) s.runs = s.runs || s.post.GetExactDist2d(bal) > 20.0f;
            if (b.in > 9000 && !b.scene && bal->GetExactDist2d(&AtTheGate[0]) < 4.0f && (p->GetDistance(bal) < 40.0f || b.in > 40000)) { Go(b, TheWest); b.fury = 1.2f; Begin(b, FromTheWest); }
            break;
        case TheWest: if (Waves(p, b, InTheWest) && b.in > 25000 && (b.foes <= 2 || b.in > 60000)) { Go(b, TheNorth); Begin(b, FromTheNorth); } break;
        case TheNorth:
            Toll(b, 18000, 3);
            if (Waves(p, b, InTheNorth) && b.in > 27000 && (b.foes <= 4 || b.in > 55000))
            {
                Go(b, Inside); Begin(b, FallBack, true); Send(p, b, Inner, std::size(Inner));
                // the last reserve stands at the main gate already
                for (float side : { -3.0f, 3.0f }) Add(p, b, Ogre, Before(6.0f, side));
            }
            break;
        case Inside:
            Toll(b, 22000, b.began > 4 ? b.began - 1 : 4);
            if (Waves(p, b, WithinTheWalls, true) && b.in > 25000 && (!b.foes || b.in > 110000))
            {
                Go(b, ToTheMain); Begin(b, NowTheMain);
                Position posts[7] = { { Main.x, Main.y, Main.z, Main.o } }; uint32 n = 1;
                for (float side : { -3.0f, 3.0f }) posts[n++] = Before(6.0f, side);
                for (float side : { -5.0f, 5.0f }) posts[n++] = Before(2.0f, side);
                for (float side : { -2.5f, 2.5f }) posts[n++] = Before(-3.5f, side);
                // those of the reserve stay where they are, and the others fill the line behind them
                std::vector<Position> free; for (uint32 i = 1; i < std::size(posts); ++i) { bool used = false; for (Soul& s : b.souls) if (!s.foe && s.guid != b.balandar) if (Creature* c = Find(p, s.guid)) used |= c->IsAlive() && c->GetExactDist2d(&posts[i]) < 1.5f; if (!used) free.push_back(posts[i]); }
                std::size_t k = 0;
                for (Soul& s : b.souls)
                {
                    Creature* c = Find(p, s.guid);
                    if (s.foe || !c || !c->IsAlive() || (s.guid != b.balandar && c->GetExactDist2d(Main.x, Main.y) < 13.0f)) continue;
                    s.post = s.guid == b.balandar ? posts[0] : free[std::min(k++, free.size() - 1)];
                }
            }
            break;
        case ToTheMain:
            if (b.in == 6000) for (Soul& s : b.souls) if (!s.foe) if (Creature* c = Find(p, s.guid)) if (c->IsAlive() && c->GetExactDist2d(&s.post) > 4.0f) { Drop(c); c->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0); s.runs = true; }
            if (b.in > 9000 && bal->GetExactDist2d(Main.x, Main.y) < 4.0f && (p->GetDistance(bal) < 40.0f || b.in > 45000)) { Go(b, TheMain); p->PlayDirectSound(Horn, p); Begin(b, BeforeTheEnd, true); }
            break;
        case TheMain:
            Toll(b, 11000, 2);
            if (Waves(p, b, AtTheMain))
            {
                if (b.captain && !b.down) { Creature* c = Find(p, b.captain); if (c && c->IsAlive() && !b.met && c->GetDistance(bal) < 45.0f) { b.met = true; Begin(b, HeIsHere, true); b.wait = 500; } }
                if (b.in > 36000 && !b.foes) { Go(b, Won); Begin(b, AllDead, true); }
            }
            break;
        case Won:
            if (b.in == 1000) for (Soul& s : b.souls) if (!s.foe) if (Creature* c = Find(p, s.guid)) if (c->IsAlive()) { c->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0); if (s.guid != b.balandar) c->HandleEmoteCommand(EMOTE_ONESHOT_CHEER); }
            if (!b.scene && b.in > 5000) { Go(b, Leaving); bal->SetStandState(UNIT_STAND_STATE_SIT); }
            break;
        case Leaving:
            if (b.in == 2500) Black(p, true);
            if (b.in >= 5000) { if (Open(p, MiddleOfTheLine)) p->KilledMonsterCredit(CreditHeld); End(p, b); }
            break;
        default: break;
    }
}

class cots_brackenwall_player : public PlayerScript
{
public:
    cots_brackenwall_player() : PlayerScript("cots_brackenwall_player", { PLAYERHOOK_ON_UPDATE, PLAYERHOOK_ON_BEFORE_LOGOUT, PLAYERHOOK_ON_BEFORE_TELEPORT }) { }
    void OnPlayerUpdate(Player* p, uint32 diff) override
    {
        if (!p->IsInWorld() || p->IsBeingTeleported()) return;
        Battle* b = p->CustomData.Get<Battle>("children_brackenwall");
        if (!b || b->stage == Nothing || (b->timer += diff) < Tick) return;
        b->timer = std::min<uint32>(b->timer - Tick, Tick);
        if (!Taken(p, MiddleOfTheLine) || !p->IsAlive() || !Near(p, Village, 190.0f, 80.0f)) { End(p, *b); return; }      // given up, or gone: he can begin again
        Update(p, *b);
    }
    void OnPlayerBeforeLogout(Player* p) override { End(p, Of(p)); }
    bool OnPlayerBeforeTeleport(Player* p, uint32 map, float x, float y, float, float, uint32, Unit*) override { if (map != 1 || p->GetDistance2d(x, y) > 120.0f) End(p, Of(p)); return true; }
};
class cots_brackenwall_unit : public UnitScript
{
public:
    cots_brackenwall_unit() : UnitScript("cots_brackenwall_unit", true, { UNITHOOK_ON_DAMAGE }) { }
    void OnDamage(Unit*, Unit* victim, uint32& damage) override
    {
        Player* p = victim ? victim->ToPlayer() : nullptr; Battle* b = p && damage ? p->CustomData.Get<Battle>("children_brackenwall") : nullptr;
        if (!b || b->stage == Nothing) return;
        if (b->down) { damage = 0; return; }
        if (damage >= p->GetHealth()) { damage = p->GetHealth() > 1 ? p->GetHealth() - 1 : 0; b->struck = true; }
    }
};
class cots_brackenwall_all : public AllCreatureScript
{
public:
    cots_brackenwall_all() : AllCreatureScript("cots_brackenwall_all") { }
    static bool Waits(Player* p) { return Open(p, MiddleOfTheLine) && Of(p).stage == Nothing && p->GetReqKillOrCastCurrentCount(MiddleOfTheLine, int32(CreditHeld)) == 0; }
    bool CanCreatureGossipHello(Player* p, Creature* c) override
    {
        if (c->GetEntry() != BalandarStock || !Waits(p)) return false;
        ClearGossipMenuFor(p); AddGossipItemFor(p, GOSSIP_ICON_BATTLE, "I am ready.", GOSSIP_SENDER_MAIN, 9700169);
        if (c->IsQuestGiver()) p->PrepareQuestMenu(c->GetGUID());
        SendGossipMenuFor(p, TextReady, c);
        return true;
    }
    bool CanCreatureGossipSelect(Player* p, Creature* c, uint32, uint32 action) override
    {
        if (c->GetEntry() != BalandarStock || action != 9700169) return false;
        CloseGossipMenuFor(p);
        if (Waits(p) && !p->IsInCombat() && p->IsAlive()) Start(p, Of(p));
        return true;
    }
};
}
void AddSC_cots_brackenwall() { new cots_brackenwall(); new cots_brackenwall_player(); new cots_brackenwall_unit(); new cots_brackenwall_all(); }
