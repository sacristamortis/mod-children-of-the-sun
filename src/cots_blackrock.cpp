// Children of the Sun, Blackrock: Kariel's last camp, Mathredis on the ledge above the rift, the evening on which the libram is opened, and a
// song in the Undercity. The places are the author's (GPS table, 26 December 2026, rows 11 to 16).
#include "cots_act_one.h"
#include "cots_common.h"
#include "AllCreatureScript.h"
#include "GameObject.h"
#include "ScriptMgr.h"
#include "ScriptedGossip.h"
#include <cstring>

namespace
{
using namespace Cots;
enum Numbers : uint32
{
    LastCamp = 121108, EmperorKeeps = 121111, AudienceWithFire = 121118, UnfinishedLibram = 121121, StillSing = 121123,
    LothosVisitor = 9700249, MathredisVisitor = 9700284, CreditCamp = 9700285, CreditLibram = 9700286, SmallLight = 9700169, TextReady = 9700005,
    MathredisStock = 9836, SpawnMathredis = 4597, SpawnLothos = 3328, SpawnSunsorrow = 32054, SpawnSylvanas = 32039,
    BookInHand = 12860, BreadInHand = 2197
};
constexpr uint32 Tick = 500, TeleportFlash = 41232;
constexpr bool Does = true, Says = false;
constexpr Place Table{ 0, -7491.63f, -2170.43f, 165.394f, 2.53f }, Ledge{ 0, -7508.63f, -1039.84f, 180.99f, 3.86f }, Throne{ 0, 1298.25f, 319.01f, -58.37f, 3.48f };
constexpr Place MathredisSits{ 0, -7491.8984f, -2168.0103f, 164.74594f, 2.4601743f }, LothosSits{ 0, -7494.4575f, -2168.173f, 164.85162f, 2.3502185f };
constexpr Place OutOfTheAir{ 0, -7516.4434f, -1044.1484f, 182.30052f, 0.45268384f }, FromHisWalk{ 0, -7502.7104f, -2183.9705f, 165.85625f, 0.4063571f };
std::vector<Position> const DownTheLedge = { { -7514.756f, -1043.2357f, 182.30115f, 0.49588075f }, { -7512.1963f, -1041.3098f, 180.91171f, 0.64510643f }, { -7510.841f, -1040.6676f, 180.91171f, 0.4094869f } };
std::vector<Position> const BackFromHisWalk = { { -7495.47f, -2180.855f, 165.57802f, 0.4063571f }, { -7493.6304f, -2177.0044f, 165.57205f, 1.1367776f }, { -7492.7505f, -2173.186f, 165.50958f, 1.3723972f } };
std::vector<Position> const ToTheEdge = { { -7491.75f, -2170.9f, 165.42f, 0.0f }, { -7493.1f, -2169.7f, 165.23f, 0.0f }, { LothosSits.x, LothosSits.y, LothosSits.z, LothosSits.o } };

struct State;
enum Who : uint32 { Mathredis, Lothos, Sunsorrow, Sylvanas, LothosHere, MathredisHere, Nobody, Him };      // the first four are Blizzard's own
struct Line { uint32 who, to, wait, emote; bool action; char const* text; void (*also)(Player*, State&) = nullptr; };
struct State : DataMap::Base
{
    uint32 timer = 0; bool fresh = true;
    ObjectGuid lothos, mathredis, light;                                    // for him alone
    Line const* scene = nullptr; std::size_t lines = 0, next = 0; uint32 wait = 0; void (*after)(Player*, State&) = nullptr;
    bool chapter = false, flame = false, song = false; uint32 sits = 0;     // what he had already handed in; how long Lothos goes on sitting
    bool evening = false; uint32 stays = 0;                                 // the real Mathredis is with him; how long he stays at the edge afterwards
};
State& Of(Player* p) { return *p->CustomData.GetDefault<State>("children_blackrock"); }

Creature* Find_(Player* p, State& s, uint32 who)
{
    switch (who)
    {
        case Mathredis: return p->GetMapId() == 0 ? Spawned(p, SpawnMathredis) : nullptr;
        case Lothos: return p->GetMapId() == 0 ? Spawned(p, SpawnLothos) : nullptr;
        case Sunsorrow: return p->GetMapId() == 0 ? Spawned(p, SpawnSunsorrow) : nullptr;
        case Sylvanas: return p->GetMapId() == 0 ? Spawned(p, SpawnSylvanas) : nullptr;
        case LothosHere: return Find(p, s.lothos);
        case MathredisHere: return Find(p, s.mathredis);
        default: return nullptr;
    }
}
void Holds(Creature* c, uint32 item) { if (!c) return; c->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + (item == BreadInHand ? 0 : 1), item); if (item) c->SetSheath(SHEATH_STATE_MELEE); }
void EmptyHands(Creature* c) { if (!c) return; for (uint32 i = 0; i < 2; ++i) c->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + i, 0); c->SetSheath(SHEATH_STATE_UNARMED); c->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0); }
void Vanish(Player* p, ObjectGuid& g) { if (Creature* c = Find(p, g)) { c->CastSpell(c, TeleportFlash, true); c->DespawnOrUnsummon(900ms); } g.Clear(); }

// ---- 111: Lothos has opened the door that Mathredis never used
void HeComes(Player* p, State& s)
{
    Creature* c = Call(p, MathredisVisitor, OutOfTheAir.x, OutOfTheAir.y, OutOfTheAir.z, OutOfTheAir.o);
    if (!c) return;
    s.mathredis = c->GetGUID(); c->SetSheath(SHEATH_STATE_UNARMED); c->CastSpell(c, TeleportFlash, true);
    Cots::Route::Hold(c); c->m_Events.AddEventAtOffset([c] { Cots::Route::Go(c, DownTheLedge, false); }, 1300ms);
}
void HeReads(Player* p, State& s) { Holds(Find(p, s.mathredis), BookInHand); }
void HeGoes(Player* p, State& s) { Vanish(p, s.mathredis); }
constexpr Line TheFirstChapter[] = {
    { Nobody, Nobody, 1500, 0, Does, nullptr, HeComes },
    { MathredisHere, Lothos, 5500, EMOTE_ONESHOT_EXCLAMATION, Says, "You have it? Lothos, you have it!" },
    { Lothos, MathredisHere, 0, EMOTE_ONESHOT_TALK, Says, "$N recovered it. I merely hold it for you." },
    { MathredisHere, Nobody, 0, 0, Does, "Mathredis takes the chapter. His hands are shaking.", HeReads },
    { MathredisHere, Nobody, 5000, EMOTE_ONESHOT_TALK, Says, "His hand, beyond any doubt. He never could draw a straight margin." },
    { Lothos, MathredisHere, 0, EMOTE_ONESHOT_YES, Says, "Read it. We are in no hurry." },
    { MathredisHere, Nobody, 3500, 0, Does, "He reads. For a while nobody speaks." },
    { MathredisHere, Lothos, 8000, EMOTE_ONESHOT_EXCLAMATION, Says, "I had the entire opening wrong! All of it must be written again!" },
    { Lothos, Him, 0, EMOTE_ONESHOT_LAUGH, Says, "He is overjoyed, $N. One learns to recognize it." },
    { MathredisHere, Lothos, 0, EMOTE_ONESHOT_TALK, Says, "I can hear you." },
    { MathredisHere, Him, 3500, EMOTE_ONESHOT_BOW, Says, "Well done, $N. I do not say that often." },
    { Nobody, Nobody, 4500, 0, Does, nullptr, HeGoes } };

// ---- 123: she has heard every word
constexpr Line TheCradleSong[] = {
    { Sylvanas, Nobody, 2500, 0, Does, "Lady Sylvanas is humming, very softly. It's a cradle song." },
    { Sylvanas, Nobody, 8000, 0, Does, "After the second verse she breaks off." },
    { Sunsorrow, Him, 4500, EMOTE_ONESHOT_TALK, Says, "Leave us, $N. At once, if you please." } };

// ---- 121: the libram
void Unlight(Player* p, State& s) { if (s.light && p->IsInWorld()) if (GameObject* g = ObjectAccessor::GetGameObject(*p, s.light)) g->Delete(); s.light.Clear(); }
void HeOpensIt(Player* p, State& s)
{
    Creature* c = Find_(p, s, Mathredis);
    if (!c) return;
    c->SetFacingTo(Table.o); Holds(c, BookInHand);
    if (GameObject* g = p->SummonGameObject(SmallLight, c->GetPositionX(), c->GetPositionY(), c->GetPositionZ() + 0.6f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 120, false)) s.light = g->GetGUID();
}
void HeClosesIt(Player* p, State& s) { Unlight(p, s); }
void HeTiesIt(Player* p, State& s)
{
    if (Creature* c = Find_(p, s, Mathredis)) { EmptyHands(c); c->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_USE_STANDING_NO_SHEATHE); }
    if (Creature* c = Call(p, LothosVisitor, FromHisWalk.x, FromHisWalk.y, FromHisWalk.z, FromHisWalk.o)) { s.lothos = c->GetGUID(); c->SetSheath(SHEATH_STATE_UNARMED); Cots::Route::Go(c, BackFromHisWalk, false); }
}
void HeIsDone(Player* p, State& s) { if (Creature* c = Find_(p, s, Mathredis)) c->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0); }
void HeEats(Player* p, State& s) { Holds(Find_(p, s, Mathredis), BreadInHand); }
void ToTheCliff(Player* p, State& s)
{
    auto sit = [](Creature* c) { c->m_Events.AddEventAtOffset([c] { c->SetStandState(UNIT_STAND_STATE_SIT); }, 700ms); };
    if (Creature* c = Find_(p, s, Mathredis)) { EmptyHands(c); Cots::Route::Go(c, { { MathredisSits.x, MathredisSits.y, MathredisSits.z, MathredisSits.o } }, false, sit); }
    if (Creature* c = Find(p, s.lothos)) { Cots::Route::Hold(c); c->m_Events.AddEventAtOffset([c, sit] { Cots::Route::Go(c, ToTheEdge, false, sit); }, 1200ms); }
}
constexpr Line TheLibram[] = {
    { Mathredis, Him, 1000, EMOTE_ONESHOT_TALK, Says, "Stand where I can see you, $N." },
    { Mathredis, Nobody, 3500, 0, Does, "Mathredis opens the libram. The page begins to shine.", HeOpensIt },
    { Mathredis, Nobody, 5500, 0, Does, "His eyes find the first word. His lips move." },
    { Mathredis, Nobody, 5000, 0, Does, "His hands have stopped shaking." },
    { Mathredis, Nobody, 5000, 0, Says, "So this is what it is like." },
    { Mathredis, Nobody, 6500, 0, Does, "He closes the book.", HeClosesIt },
    { Mathredis, Him, 4000, EMOTE_ONESHOT_YES, Says, "A single word, $N, and it works. My master was right." },
    { Mathredis, Him, 5000, EMOTE_ONESHOT_TALK, Says, "There is a healer in Silvermoon who tends the children. This hunger is cruelest to them. She will know which of them needs it most." },
    { Mathredis, Him, 0, EMOTE_ONESHOT_NO, Says, "She must never learn who sent it. There can only be one of these." },
    { Mathredis, Nobody, 0, 0, Does, "He wraps the libram in what's left of the hide, and ties a string around it.", HeTiesIt },
    { LothosHere, Mathredis, 9500, EMOTE_ONESHOT_QUESTION, Says, "Well? Does it work?", HeIsDone },
    { Mathredis, LothosHere, 0, EMOTE_ONESHOT_YES, Says, "Yes." },
    { LothosHere, Mathredis, 3000, EMOTE_ONESHOT_TALK, Says, "You look exactly the same." },
    { Mathredis, LothosHere, 3500, EMOTE_ONESHOT_TALK, Says, "I closed it." },
    { LothosHere, Nobody, 4000, 0, Does, "Lothos looks at the parcel. He asks no more questions." },
    { LothosHere, Mathredis, 5000, EMOTE_ONESHOT_TALK, Says, "I have brought bread." },
    { Mathredis, Nobody, 3500, EMOTE_ONESHOT_EAT, Does, "Mathredis bites into it, and chews for a long time.", HeEats },
    { Mathredis, LothosHere, 6500, EMOTE_ONESHOT_NO, Says, "That is dreadful." },
    { Mathredis, LothosHere, 3500, EMOTE_ONESHOT_QUESTION, Says, "Is there any more?" },
    { LothosHere, Mathredis, 3500, EMOTE_ONESHOT_POINT, Says, "Plenty. Come and sit with me. You have never once looked at this valley." },
    { Nobody, Nobody, 5000, 0, Does, nullptr, ToTheCliff },
    { Nobody, Nobody, 5500, 0, Does, nullptr } };
// The real Mathredis goes back to his table: on foot if somebody is watching, otherwise at once.
void EveningEnds(Player* p, State& s, bool watched)
{
    if (!s.evening) return;
    s.evening = false; s.stays = 0; Unlight(p, s);
    if (Creature* c = Find_(p, s, Mathredis))
    {
        EmptyHands(c); c->SetStandState(UNIT_STAND_STATE_STAND); Engage(c, false);
        if (watched) Cots::Route::Go(c, { { Table.x, Table.y, Table.z, Table.o } }, false);
        else { Cots::Route::Free(c->GetGUID()); c->StopMoving(); c->GetMotionMaster()->Clear(); c->NearTeleportTo(Table.x, Table.y, Table.z, Table.o); }
    }
    if (watched) Vanish(p, s.lothos); else Remove(p, s.lothos);
}

// ---- the scenes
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
        if (l.text) if (Creature* c = Find_(p, s, l.who); c && p->GetDistance(c) < 90.0f)
        {
            Creature* he = Find_(p, s, l.to); WorldObject* to = l.to == Him ? static_cast<WorldObject*>(p) : he;
            if (to && !c->isMoving()) c->SetFacingToObject(to);
            if (he && MayTurn(he)) he->SetFacingToObject(c);
            Tell(p, c, l.emote, l.action, ForPlayer(p, l.text));
        }
        if (++s.next < s.lines) { uint32 const w = s.scene[s.next].wait; s.wait = w ? w : l.text ? 1300 + 42 * uint32(std::strlen(l.text)) : 1500; return; }
    }
    s.scene = nullptr;
    if (auto then = s.after) { s.after = nullptr; then(p, s); }
}
bool Waits(Player* p) { return Open(p, UnfinishedLibram) && !p->GetReqKillOrCastCurrentCount(UnfinishedLibram, int32(CreditLibram)); }
void Update(Player* p, State& s)
{
    // handed in just now, and before the eyes of those whom it concerns
    auto now = [p, &s](uint32 quest, bool& was, Place const& at) { bool const done = Done(p, quest), yes = done && !was && !s.fresh && Near(p, at, 30.0f, 15.0f); was = done; return yes; };
    if (now(EmperorKeeps, s.chapter, Ledge)) Begin(s, TheFirstChapter);
    if (now(StillSing, s.song, Throne)) Begin(s, TheCradleSong);
    if (now(AudienceWithFire, s.flame, Ledge)) if (Creature* c = Find_(p, s, Lothos)) { c->SetStandState(UNIT_STAND_STATE_SIT); s.sits = 45000; }
    if (s.sits && (s.sits -= Tick) == 0) if (Creature* c = Find_(p, s, Lothos)) c->SetStandState(UNIT_STAND_STATE_STAND);
    if (s.mathredis && !Near(p, Ledge, 60.0f, 40.0f)) { Remove(p, s.mathredis); if (s.scene == TheFirstChapter) { s.scene = nullptr; s.after = nullptr; } }
    if (s.evening)
    {
        if (!Near(p, Table, 60.0f, 60.0f) || !p->IsAlive() || !Begun(p, UnfinishedLibram)) { if (s.scene == TheLibram) { s.scene = nullptr; s.after = nullptr; } EveningEnds(p, s, false); }      // gone, or given up
        else if (Done(p, UnfinishedLibram)) { if (!s.stays) s.stays = 90000; else if ((s.stays -= Tick) == 0) EveningEnds(p, s, true); }      // they sit there for a while
    }
    RunScene(p, s);
}
void Clear(Player* p, State& s)
{
    if (s.sits) if (Creature* c = Find_(p, s, Lothos)) c->SetStandState(UNIT_STAND_STATE_STAND);
    s.scene = nullptr; s.after = nullptr; s.sits = 0; EveningEnds(p, s, false);
    Remove(p, s.lothos); Remove(p, s.mathredis); s.fresh = true;
}
class cots_blackrock_player : public PlayerScript
{
public:
    cots_blackrock_player() : PlayerScript("cots_blackrock_player", { PLAYERHOOK_ON_UPDATE, PLAYERHOOK_ON_BEFORE_LOGOUT, PLAYERHOOK_ON_BEFORE_TELEPORT }) { }
    void OnPlayerUpdate(Player* p, uint32 diff) override
    {
        if (!p->IsInWorld() || p->GetTeamId(true) != TEAM_HORDE || p->IsBeingTeleported()) return;
        State& s = Of(p);
        if ((s.timer += diff) < Tick) return;
        s.timer = std::min<uint32>(s.timer - Tick, Tick);
        Update(p, s);
        s.fresh = false;
    }
    void OnPlayerBeforeLogout(Player* p) override { Clear(p, Of(p)); }
    bool OnPlayerBeforeTeleport(Player* p, uint32 map, float x, float y, float, float, uint32, Unit*) override { if (p->GetMapId() != map || p->GetDistance2d(x, y) > 120.0f) Clear(p, Of(p)); return true; }
};
class cots_blackrock_all : public AllCreatureScript
{
public:
    cots_blackrock_all() : AllCreatureScript("cots_blackrock_all") { }
    bool CanCreatureGossipHello(Player* p, Creature* c) override
    {
        if (c->GetEntry() != MathredisStock || c->GetSpawnId() != SpawnMathredis || !Waits(p) || Of(p).evening) return false;
        ClearGossipMenuFor(p);
        if (!Engaged(c)) AddGossipItemFor(p, GOSSIP_ICON_CHAT, "I am ready.", GOSSIP_SENDER_MAIN, 9700121);
        if (c->IsQuestGiver()) p->PrepareQuestMenu(c->GetGUID());
        SendGossipMenuFor(p, TextReady, c);
        return true;
    }
    bool CanCreatureGossipSelect(Player* p, Creature* c, uint32, uint32 action) override
    {
        if (c->GetEntry() != MathredisStock || action != 9700121) return false;
        CloseGossipMenuFor(p);
        State& s = Of(p);
        if (!Waits(p) || s.scene || s.evening || Engaged(c) || p->IsInCombat() || !p->IsAlive()) return true;
        Engage(c, true); s.evening = true; s.stays = 0; p->Dismount();
        Begin(s, TheLibram, [](Player* q, State&) { if (Open(q, UnfinishedLibram)) q->KilledMonsterCredit(CreditLibram); });
        return true;
    }
};
// ---- 108: two bedrolls beside a cold fire
class cots_bedroll : public GameObjectScript
{
public:
    cots_bedroll() : GameObjectScript("cots_bedroll") { }
    bool OnGossipHello(Player* p, GameObject*) override
    {
        if (!Open(p, LastCamp) || p->GetReqKillOrCastCurrentCount(LastCamp, int32(CreditCamp))) return true;
        p->HandleEmoteCommand(EMOTE_ONESHOT_KNEEL);
        Show(p, "The bedroll has never been untied. A name is sewn into the cloth: Mathredis.");
        p->KilledMonsterCredit(CreditCamp);
        return true;
    }
};
}
void AddSC_cots_blackrock() { new cots_blackrock_player(); new cots_blackrock_all(); new cots_bedroll(); }
