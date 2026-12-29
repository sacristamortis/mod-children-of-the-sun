// Children of the Sun, Act Two: who waits where, who walks along, who blocks the way, and the war before Deatholme.
#include "cots_act_two.h"
#include "cots_common.h"
#include "AllCreatureScript.h"
#include "GossipDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "TemporarySummon.h"

namespace
{
using namespace Cots;
constexpr uint32 Tick = 500;
constexpr float SeeFar = 110.0f, SeeHigh = 50.0f, AwayFrom = 35.0f;
constexpr bool Does = true, Says = false;

// ---- places
constexpr Place Mouth{ 1, 1967.5627f, -3223.0251f, 100.30226f, 1.8746921f }, MouthM{ 1, 1968.3112f, -3227.116f, 100.53124f, 2.2320483f };
constexpr Place Ambush{ 1, 1713.6394f, -3146.6196f, 93.32481f, 2.414253f }, Stone{ 1, 1633.1512f, -3083.236f, 87.821724f, 1.6956134f };
constexpr Place LookoutA{ 1, 2787.6409f, -3107.6523f, 175.62048f, 5.8148913f }, LookoutB{ 1, 2884.7888f, -3359.491f, 166.98972f, 0.75692546f };
constexpr Place ForestSong{ 1, 2965.0f, -3275.0f, 160.0f, 0.0f }, SentinelAt{ 1, 2903.8962f, -3286.928f, 158.63524f, 3.454765f };
constexpr Place Bush{ 0, -11674.5205f, 384.6271f, 43.388123f, 6.0235825f }, Tree{ 0, -11805.964f, 416.4746f, 46.761417f, 3.5534961f }, JungleEdge{ 0, -11831.42f, 396.67255f, 44.70194f, 6.255266f };
constexpr Place CaptainAt{ 1, -3915.6697f, -2803.1016f, 37.22618f, 4.611059f };
constexpr Place Marsh[] = { { 1, -3113.3374f, -3173.5852f, 35.638866f, 5.050878f }, { 1, -2806.1057f, -3307.111f, 33.68044f, 4.2890496f }, { 1, -2931.3438f, -3785.1274f, 41.01648f, 4.4932513f } };
constexpr Place OverseerAt{ 0, -6958.6836f, -1264.9362f, 181.37184f, 5.902586f }, Ledge{ 0, -6852.8335f, -1250.9518f, 183.30994f, 5.219278f }, Wagon{ 0, -6557.074f, -1107.6995f, 310.23843f, 1.6025406f };
constexpr Place Reeds{ 0, -10155.779f, -2792.1956f, 23.050438f, 5.736138f }, Harborage{ 0, -10106.9f, -2813.6f, 22.2f, 3.93f };
constexpr Place NemethAt{ 0, -12385.7f, 180.8f, 2.6f, 3.54f };
// Blizzard's people, by their places in the world
enum Stock : uint32 { ElosaiSpawn = 21699, NemethSpawn = 720, AvuunSpawn = 32101, MagtoorSpawn = 34160, ProtectorSpawn = 32102, ArtificerSpawn = 35095, LucielSpawn = 32809, QuartermasterSpawn = 32789, SarophasSpawn = 6867 };
constexpr uint32 StoneInfernals[] = { 33198, 33199 }, StoneFelguard = 108884;

struct State;
struct Actor { uint32 entry; Place at; uint32 stand, emote; bool (*wanted)(Player*, State&); };
enum Slots : uint32
{
    SlotCanyonValanna, SlotCanyonMirveda, SlotOldGrunt, SlotCorpses, SlotZentari = SlotCorpses + 4, SlotCaptives, SlotValannaWaits = SlotCaptives + 3, SlotScouts, SlotLedge = SlotScouts + 2, SlotPeons, SlotOutside = SlotPeons + 2, SlotInside = SlotOutside + 5, SlotCount = SlotInside + 5
};
// who: a slot, or SpawnOf + a place in the world, or Eyes: what the player sees
constexpr uint32 SpawnOf = 10000000, Eyes = 99;
struct Line { uint32 who, wait, emote; bool action; char const* text; uint32 to = 0; };      // to: whom he speaks to, where it isn't whoever spoke before him

struct State : DataMap::Base
{
    uint32 timer = 0, now = 0;
    bool fresh = true;
    std::array<ObjectGuid, SlotCount> cast{};
    std::array<uint32, SlotCount> back{};           // a fallen soldier comes back at this time
    std::vector<ObjectGuid> foes;
    std::array<bool, 151> done{}, took{};
    std::set<uint32> left;                          // quests whose people have gone from their old places
    Line const* scene = nullptr; std::size_t lines = 0, next = 0; uint32 wait = 0; void (*after)(Player*, State&) = nullptr;
    bool canyon = false, ambushed = false, spoken = false, kneels = false;                  // 15
    bool zentari = false, leaper = false, struck = false, sat = false; uint32 leap = 0; ObjectGuid leaperGuid;      // 25
    bool captain = false, overseer = false, golem = false, counted = false, ash = false, greeted = false, unmasked = false, sentinel = false, cup = false;
    ObjectGuid golemGuid;
    uint32 worn = 0; bool sheltered = false;        // the shape he wears; whether nobody attacks him in it
    uint32 elosai = 0; bool elosaiHidden = false;
};
State& Of(Player* p) { return *p->CustomData.GetDefault<State>("children_act_two"); }
uint32 Count(Player* p, uint32 quest, uint32 credit) { return p->GetReqKillOrCastCurrentCount(quest, int32(credit)); }

// ---- who is wanted
bool InCanyon(Player* p, State&) { return Taken(p, WhereHellscreamFell); }
bool AtTheStone(Player* p, State&) { return Begun(p, WhereHellscreamFell); }
bool BeforeTheCanyon(Player* p, State&) { return Open(p, WhereHellscreamFell); }
bool InTheJungle(Player* p, State&) { return Taken(p, TheDarkspear); }
template <uint32 N> bool Free_(Player* p) { return (Remembered(p, KeptCaptives) & (1u << N)) != 0; }
template <uint32 N> bool Scout(Player* p, State&) { return Open(p, HeldAtLostPoint) && !(Remembered(p, KeptScouts) & (1u << N)); }
bool OnTheLedge(Player* p, State&) { return Taken(p, EnginesOfWar); }
bool WarOutside(Player* p, State&) { return Begun(p, WarOnDeatholme) && !Done(p, TraitorsDestruction); }
bool WarInside(Player* p, State&) { return Taken(p, TraitorsDestruction); }

constexpr uint32 Sits = UNIT_STAND_STATE_SIT, Fell = UNIT_STAND_STATE_DEAD, Kneels = UNIT_STAND_STATE_KNEEL;
Actor const Actors[SlotCount] = {
    { ValannaCanyon, Mouth, 0, EMOTE_STATE_READY_BOW, InCanyon },
    { MirvedaCanyon, MouthM, 0, 0, InCanyon },
    { OldGrunt, Stone, 0, EMOTE_STATE_USE_STANDING_NO_SHEATHE, AtTheStone },
    { DeadFelguard, { 1, 1959.8387f, -3208.998f, 97.85681f, 5.601406f }, Fell, 0, BeforeTheCanyon },
    { DeadInfernal, { 1, 1962.6f, -3205.4f, 98.78f, 2.1f }, Fell, 0, BeforeTheCanyon },
    { DeadFelguard, { 1, 1953.4652f, -3216.2517f, 99.97722f, 5.233833f }, Fell, 0, BeforeTheCanyon },
    { DeadFelguard, { 1, 1950.4f, -3213.1f, 100.29f, 0.7f }, Fell, 0, BeforeTheCanyon },
    { ZentariBeside, Bush, Sits, 0, InTheJungle },
    { CaptiveFirst, { 0, -11708.014f, 540.07526f, 50.37142f, 0.8006835f }, Kneels, 0, InTheJungle },
    { CaptiveSecond, { 0, -11711.672f, 663.26843f, 50.45508f, 5.729056f }, Kneels, 0, InTheJungle },
    { CaptiveSister, { 0, -11548.186f, 598.38586f, 50.690487f, 3.5260088f }, Kneels, 0, InTheJungle },
    { ValannaWaits, JungleEdge, 0, 0, InTheJungle },
    { OgreScout, { 1, -3925.4082f, -2869.8684f, 46.484726f, 1.5715702f }, Kneels, 0, Scout<0> },
    { OgreScout, { 1, -3929.2935f, -2866.6677f, 46.484726f, 0.8254416f }, Kneels, 0, Scout<1> },
    { SarophasLedge, Ledge, 0, EMOTE_STATE_READY1H, OnTheLedge },
    { WoundedPeon, { 0, -6853.5f, -1249.0f, 183.31f, 5.0f }, Sits, 0, OnTheLedge },
    { WoundedPeon, { 0, -6851.9f, -1249.3f, 183.31f, 5.5f }, Kneels, 0, OnTheLedge },
    // the war for Deatholme: beside the undead who stand there anyway
    { GuardianSoldier, { 530, 6746.5f, -6501.0f, 23.25f, 3.9f }, 0, 0, WarOutside }, { ForsakenSoldier, { 530, 6748.0f, -6479.0f, 22.28f, 2.4f }, 0, 0, WarOutside },
    { GuardianSoldier, { 530, 6807.0f, -6483.0f, 16.28f, 1.0f }, 0, 0, WarOutside }, { GuardianSoldier, { 530, 6797.0f, -6489.0f, 18.0f, 2.3f }, 0, 0, WarOutside },
    { ForsakenSoldier, { 530, 6899.0f, -6513.0f, 14.9f, 0.5f }, 0, 0, WarOutside },
    { GuardianSoldier, { 530, 6655.0f, -6384.5f, 34.19f, 2.7f }, 0, 0, WarInside }, { ForsakenSoldier, { 530, 6587.0f, -6386.5f, 31.2f, 2.6f }, 0, 0, WarInside },
    { GuardianSoldier, { 530, 6585.0f, -6379.0f, 31.78f, 3.9f }, 0, 0, WarInside }, { GuardianSoldier, { 530, 6557.0f, -6385.0f, 32.06f, 2.7f }, 0, 0, WarInside },
    { GuardianSoldier, { 530, 6586.0f, -6412.0f, 31.14f, 3.8f }, 0, 0, WarInside } };

// ---- lines
constexpr Line AtTheMouth[] = { { SlotCanyonValanna, 0, 0, Says, "There you are, $N. I have had to hold her back twice already." } };
constexpr Line Behind[] = { { SlotCanyonValanna, 0, 0, Says, "On the left! Behind the smoke!" } };
constexpr Line WhereHeFell[] = {
    { SlotOldGrunt, 1500, EMOTE_ONESHOT_EXCLAMATION, Says, "Watch your feet, elves! Hellscream died on this ground. Here you kneel, or you stand back." },
    { SlotCanyonMirveda, 6500, EMOTE_ONESHOT_TALK, Says, "Forgive us, warrior. I came to examine the soil." },
    { SlotOldGrunt, 4500, EMOTE_ONESHOT_TALK, Says, "Bah! It's ash, and it's been ash since the day he fell. What do you want with it?" },
    { SlotCanyonValanna, 5500, EMOTE_ONESHOT_QUESTION, Says, "How many warriors did he take with him?" },
    { SlotOldGrunt, 4500, EMOTE_ONESHOT_TALK, Says, "Hah! Only Thrall, and the pit lord threw him down like a whelp! That demon thought he owned us all. So Grom took his axe and charged him alone." },
    { SlotCanyonValanna, 8500, 0, Says, "Your chieftain went first." },
    { SlotOldGrunt, 3500, EMOTE_ONESHOT_QUESTION, Says, "Where else does a chieftain go?" },
    { SlotCanyonValanna, 4500, EMOTE_ONESHOT_NO, Says, "Our officers send others." },
    { SlotOldGrunt, 4500, EMOTE_ONESHOT_TALK, Says, "Hrm. Then you've had bad chieftains, ranger." },
    { SlotCanyonValanna, 5000, 0, Does, "Valanna gives no answer. After a while she kneels." } };
constexpr Line Unscientific[] = {
    { SpawnOf + SpawnValannaPost, 2500, EMOTE_ONESHOT_KNEEL, Does, "Valanna scrapes a hollow in the mud with the tip of an arrow, drops something in, and covers it again." },
    { SpawnOf + SpawnMirvedaPost, 5750, 0, Says, "What are you doing?" },
    { SpawnOf + SpawnValannaPost, 3000, EMOTE_ONESHOT_TALK, Says, "Something unscientific." } };
constexpr Line FromAbove[] = { { Eyes, 500, 0, Does, "Below you lies Forest Song. Tall strangers with hooves are at work among the night elves, and crystals glow between the trees." } };
constexpr Line Moss[] = {
    { SpawnOf + ArtificerSpawn, 1000, EMOTE_ONESHOT_QUESTION, Says, "And this? What is the word for this?" },
    { SpawnOf + LucielSpawn, 4500, EMOTE_ONESHOT_TALK, Says, "Moss." },
    { SpawnOf + ArtificerSpawn, 3000, EMOTE_ONESHOT_TALK, Says, "Moss. We had nothing so soft on the last world." } };
constexpr Line GoodEvening[] = { { SpawnOf + QuartermasterSpawn, 0, EMOTE_ONESHOT_TALK, Says, "Ah, friend! Is it \"good evening\" or \"good night\" at this hour? I never know." } };
constexpr Line InTheBush[] = { { SlotZentari, 500, 0, Says, "Da ranger send ya? Hah! And me tinkin' nobody be comin'. Stay low, mon. Dey be watchin' da trees. Dey never be watchin' da ground." } };
constexpr Line OneOfUs[] = {
    { SlotValannaWaits, 2000, EMOTE_ONESHOT_QUESTION, Says, "That spear was meant for me. Why, troll?" },
    { SlotZentari, 4500, 0, Says, "Ya be Horde now, ain't ya? Den ya be one of us, mon. We don't be leavin' our own." } };
constexpr Line TheCount[] = {
    { SpawnOf + SpawnValannaJungle, 1500, EMOTE_ONESHOT_TALK, Says, "Twenty-six." },
    { SpawnOf + NemethSpawn, 3500, 0, Does, "Nemeth looks down at the claws on his string. He closes his hand around the last two, and lets them drop into the grass behind him." },
    { SpawnOf + NemethSpawn, 7000, EMOTE_ONESHOT_TALK, Says, "Twenty-five." } };
constexpr Line WretchedLiar[] = { { SpawnOf + SpawnValannaJungle, 3500, EMOTE_ONESHOT_LAUGH, Says, "You are a wretched liar, Nemeth.", SpawnOf + NemethSpawn } };
constexpr Line OverTheMarsh[][1] = {
    { { Eyes, 500, 0, Does, "Two sentries are sharing a loaf of bread. One of them is nearly asleep." } },
    { { Eyes, 500, 0, Does, "No banner, and no patrol. But the mud is full of boot prints, and every one of them points west." } },
    { { Eyes, 500, 0, Does, "Across the water stand the walls of Theramore. From up here one could count the masts in the harbor." } } };
constexpr Line AWorkingMind[] = {
    { SpawnOf + SpawnCaelynnKargath, 3000, EMOTE_ONESHOT_TALK, Says, "If the advisor has finished decorating, I have work for a person of ability." },
    { SpawnOf + SarophasSpawn, 6000, EMOTE_ONESHOT_TALK, Says, "She means you. One assumes." } };
constexpr Line TheLeftSide[] = { { SlotLedge, 0, 0, Says, "Take the left side, if you please! I have been at this for an hour, and I refuse to be seen sweating!" } };
constexpr Line TheWord[] = {
    { SpawnOf + SpawnCaelynnGorge, 1500, EMOTE_ONESHOT_SPELL_CAST, Does, "Caelynn bends over a bowl of ash and speaks a single word. The air smells of rain. Nothing else happens." },
    { SpawnOf + SpawnCaelynnGorge, 7000, EMOTE_ONESHOT_TALK, Says, "It would not answer to me. I had hoped that it might answer to you." },
    { SpawnOf + SpawnMirvedaGorge, 6500, 0, Says, "To me? You outrank me in every respect, Magistrix." },
    { SpawnOf + SpawnCaelynnGorge, 4500, EMOTE_ONESHOT_TALK, Says, "In every respect but one. You have never accepted a refusal." } };
constexpr Line InTheReeds[] = {
    { SpawnOf + AvuunSpawn, 1500, EMOTE_ONESHOT_TALK, Says, "You should have sent word that you lived." },
    { SpawnOf + MagtoorSpawn, 5000, EMOTE_ONESHOT_TALK, Says, "To whom? We believed that you were the dead ones." },
    { SpawnOf + AvuunSpawn, 5500, EMOTE_ONESHOT_TALK, Says, "There is healing now. Come with us, all of you. The Prophet has need of every hand." },
    { SpawnOf + MagtoorSpawn, 6000, EMOTE_ONESHOT_QUESTION, Says, "What for?" },
    { SpawnOf + AvuunSpawn, 3500, EMOTE_ONESHOT_TALK, Says, "The Dark Portal will open again one day. When it does, we are going home." },
    { SpawnOf + MagtoorSpawn, 6000, EMOTE_ONESHOT_QUESTION, Says, "And whoever lives there now?" },
    { SpawnOf + AvuunSpawn, 4500, 0, Says, "They will have to leave." } };
constexpr Line TheCup[] = {
    { SpawnOf + AvuunSpawn, 500, EMOTE_ONESHOT_TALK, Says, "For me? You have so little, and you bring me your water. Sit, friend. You look tired." },
    { SpawnOf + AvuunSpawn, 7000, EMOTE_ONESHOT_EAT, Says, "Thank you. I was... what was I saying?" } };
constexpr Line WakeUp[] = { { SpawnOf + ProtectorSpawn, 1500, EMOTE_ONESHOT_EXCLAMATION, Says, "Anchorite! Anchorite, wake up!", SpawnOf + AvuunSpawn } };
constexpr char const* CaptiveLines[] = { "Took ya long enough, mon! Dey already be pickin' out da spices!", "Da loa be smilin' on me today! Gimme someting sharp, and I be right behind ya.", "Zen'tari! Ya come in here wit no shield? Ya big fool, I be tellin' mama!" };

Creature* Who(Player* p, State& s, uint32 who) { return who >= SpawnOf ? Spawned(p, who - SpawnOf) : who < SlotCount ? Find(p, s.cast[who]) : nullptr; }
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
        if (l.who == Eyes) Show(p, l.text);
        else if (Creature* c = Who(p, s, l.who); c && p->GetDistance(c) < 160.0f)
        {
            if (!l.action)
            {
                int const k = Partner(s.scene, s.lines, s.next, [](Line const& x) { return x.who; });
                Creature* he = l.to ? Who(p, s, l.to) : k >= 0 ? Who(p, s, s.scene[k].who) : nullptr;
                TurnTo(c, he ? static_cast<WorldObject*>(he) : p); if (he) TurnTo(he, c);
            }
            Tell(p, c, Gesture(l.emote, l.action, l.text), l.action, l.text);
        }
        if (++s.next < s.lines) { s.wait = s.scene[s.next].wait; return; }
        if (s.after) { s.wait = 3000; return; }      // the last words are heard before anything follows from them
    }
    s.scene = nullptr;
    if (auto then = s.after) { s.after = nullptr; then(p, s); }
}

// ---- those who wait, and those who walk along
bool Follows(Player* p, State& s, uint32 i)
{
    if (i == SlotCanyonValanna || i == SlotCanyonMirveda) return s.canyon && Taken(p, WhereHellscreamFell);
    if (i == SlotZentari) return s.zentari && Taken(p, TheDarkspear);
    if (i >= SlotCaptives && i < SlotCaptives + 3) return Taken(p, TheDarkspear) && (Remembered(p, KeptCaptives) & (1u << (i - SlotCaptives)));
    return false;
}
// they have been brought where they were going, and stay there
bool Settled(Player* p, State& s, uint32 i)
{
    if (i == SlotCanyonValanna || i == SlotCanyonMirveda) return s.spoken && Near(p, Stone, 45.0f, 25.0f) && !Open(p, WhereHellscreamFell);
    if (i == SlotZentari || (i >= SlotCaptives && i < SlotCaptives + 3)) return s.leaper && Near(p, JungleEdge, 60.0f, 30.0f);
    return false;
}
bool Soldier(uint32 i) { return i >= SlotOutside; }
bool Fighter(uint32 e) { return e == ValannaCanyon || e == MirvedaCanyon || e == ZentariBeside || e == ValannaWaits || e == SarophasLedge; }
uint32 FoeOf(uint32 e) { return e == ZentariBeside || e == ValannaWaits ? 28 : e == SarophasLedge ? 54 : 90; }
void Follow(Player* p, Creature* c, uint32 i)
{
    if (c->GetMotionMaster()->GetCurrentMovementGeneratorType() == FOLLOW_MOTION_TYPE) return;
    static constexpr float side[] = { 0.72f, 1.28f, 0, 0, 0, 0, 0, 0.75f, 1.0f, 1.18f, 1.36f };
    c->GetMotionMaster()->MoveFollow(p, i >= SlotCaptives ? 3.5f : 2.5f, float(M_PI) * side[i]);
}
void UpdateActors(Player* p, State& s)
{
    for (uint32 i = 0; i < SlotCount; ++i)
    {
        Actor const& a = Actors[i];
        Creature* have = Find(p, s.cast[i]);
        if (!have) s.cast[i].Clear();
        if (have && !have->IsAlive())       // only soldiers can fall
        {
            if (!s.back[i]) { s.back[i] = s.now + 45000; continue; }
            if (s.now + 20000 < s.back[i]) continue;
            Remove(p, s.cast[i]); have = nullptr;
        }
        bool const follows = Follows(p, s, i), near = Near(p, a.at, SeeFar, SeeHigh);
        bool const possible = p->IsAlive() && !p->IsInFlight() && !p->IsFlying() && p->GetMapId() == a.at.map && p->GetDistance2d(a.at.x, a.at.y) < 900.0f;
        bool const want = a.wanted(p, s) && (follows ? possible : near);
        if (!want)
        {
            if (!have || Route::Busy(have)) continue;
            if (p->GetMapId() == a.at.map && p->IsAlive() && p->GetDistance2d(have) < AwayFrom + 10.0f && !Soldier(i)) { if (have->GetMotionMaster()->GetCurrentMovementGeneratorType() == FOLLOW_MOTION_TYPE) { have->GetMotionMaster()->Clear(); have->GetMotionMaster()->MoveIdle(); } continue; }      // not before his eyes
            if (Soldier(i) && have->IsInCombat() && p->GetDistance2d(have) < SeeFar) continue;
            Remove(p, s.cast[i]);
            continue;
        }
        if (!have)
        {
            if (s.back[i]) { if (s.now < s.back[i]) continue; s.back[i] = 0; }
            Creature* c;
            if (follows)
            {
                if (p->IsInCombat()) continue;
                float x, y, z; p->GetClosePoint(x, y, z, p->GetObjectSize(), 3.5f, float(M_PI) * (0.8f + 0.1f * float(i % 4)));
                c = Call(p, a.entry, x, y, z, p->GetOrientation());
            }
            else c = Call(p, a.entry, a.at.x, a.at.y, a.at.z, a.at.o);
            if (!c) continue;
            s.cast[i] = c->GetGUID();
            if (!follows)
            {
                if (a.stand) c->SetStandState(a.stand);
                if (a.emote) c->SetUInt32Value(UNIT_NPC_EMOTESTATE, a.emote);
            }
            if (a.entry == MirvedaCanyon) c->RemoveNpcFlag(UNIT_NPC_FLAG_QUESTGIVER);      // she takes the quest in only at the stone
            if (i >= SlotCaptives && i < SlotCaptives + 3 && follows) c->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
            if (Fighter(a.entry)) Against(c, FoeOf(a.entry));
            if (Soldier(i)) { c->SetImmuneToNPC(false); Against(c, 21); Helper::Home(c); }
            have = c;
        }
        if (!follows) continue;
        if (Settled(p, s, i)) { if (have->GetMotionMaster()->GetCurrentMovementGeneratorType() == FOLLOW_MOTION_TYPE) { have->GetMotionMaster()->Clear(); have->GetMotionMaster()->MoveIdle(); } continue; }
        if (Fighter(a.entry) && have->IsImmuneToNPC()) have->SetImmuneToNPC(false);
        if (have->GetVictim() && p->GetDistance(have) < 50.0f) continue;
        if (p->GetDistance(have) > 50.0f)
        {
            have->CombatStop(true); have->GetThreatMgr().ClearAllThreat();
            float x, y, z; p->GetClosePoint(x, y, z, p->GetObjectSize(), 3.5f, float(M_PI) * (0.8f + 0.1f * float(i % 4)));
            have->NearTeleportTo(x, y, z, p->GetOrientation()); have->GetMotionMaster()->Clear();
        }
        if (s.scene && (i == SlotCanyonValanna || i == SlotCanyonMirveda) && s.spoken) continue;        // they are standing at the stone and talking
        if (have->getStandState() != UNIT_STAND_STATE_STAND) have->SetStandState(UNIT_STAND_STATE_STAND);
        if (have->GetUInt32Value(UNIT_NPC_EMOTESTATE)) have->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
        Follow(p, have, i);
    }
}

// ---- those who block the way
Creature* Enemy(Player* p, State& s, uint32 entry, Place const& at, float dx = 0.0f, float dy = 0.0f)
{
    float const x = at.x + dx, y = at.y + dy;
    Creature* c = p->SummonCreature(entry, x, y, Floor(p, x, y, at.z), at.o, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 60000, nullptr, true);
    if (c) s.foes.push_back(c->GetGUID());
    return c;
}
void SetOn(Creature* c, Unit* target) { if (c && c->AI() && target && target->IsAlive()) { c->EngageWithTarget(target); c->AI()->AttackStart(target); } }
void UpdateFoes(Player* p, State& s)
{
    for (std::size_t i = 0; i < s.foes.size();)
    {
        Creature* c = Find(p, s.foes[i]);
        if (c && c->IsAlive() && (p->GetDistance(c) > 120.0f || (!p->IsAlive() && !c->GetVictim()))) { c->DespawnOrUnsummon(); c = nullptr; }
        if (!c) { s.foes[i] = s.foes.back(); s.foes.pop_back(); } else ++i;
    }
}

// ---- 15: the canyon
void Knelt(Player* p, State& s)
{
    if (Creature* v = Find(p, s.cast[SlotCanyonValanna])) v->SetStandState(UNIT_STAND_STATE_KNEEL);
    s.kneels = true;
    if (Open(p, WhereHellscreamFell) && !Count(p, WhereHellscreamFell, CreditStone)) p->KilledMonsterCredit(CreditStone);
}
void UpdateCanyon(Player* p, State& s)
{
    if (!Taken(p, WhereHellscreamFell)) { s.canyon = s.ambushed = s.spoken = s.kneels = false; return; }
    if (p->GetMapId() != 1) return;
    Creature* v = Find(p, s.cast[SlotCanyonValanna]); Creature* m = Find(p, s.cast[SlotCanyonMirveda]);
    if (!s.canyon)
    {
        if (v && m && Near(p, Mouth, 12.0f) && !p->IsInCombat() && Begin(s, AtTheMouth)) s.canyon = true;
        // he comes back in the middle of it
        else if (s.fresh && p->GetDistance2d(Stone.x, Stone.y) < 330.0f && p->GetDistance2d(Mouth.x, Mouth.y) > 60.0f) s.canyon = true;
        return;
    }
    if (p->GetDistance2d(Stone.x, Stone.y) > 520.0f) { s.canyon = false; return; }
    // The old one keeps this place clear, and he does it alone.
    if (Creature* old = Find(p, s.cast[SlotOldGrunt]))
        for (uint32 g : { StoneInfernals[0], StoneInfernals[1], StoneFelguard })
            if (Creature* c = Spawned(p, g)) if (!c->IsInCombat() && old->GetDistance2d(c) < 45.0f) { c->SetCorpseDelay(240); Unit::Kill(old, c, false); }
    if (!s.ambushed && Open(p, WhereHellscreamFell) && Near(p, Ambush, 24.0f))
    {
        s.ambushed = true; Begin(s, Behind);
        Creature* const three[] = { Enemy(p, s, CanyonFelguard, Ambush), Enemy(p, s, CanyonFelguard, Ambush, 2.5f, 2.0f), Enemy(p, s, CanyonInfernal, Ambush, -2.5f, 3.0f) };
        SetOn(three[0], p); SetOn(three[1], v ? static_cast<Unit*>(v) : p); SetOn(three[2], p);
    }
    if (!s.spoken && v && m && !p->IsInCombat() && !v->GetVictim() && !m->GetVictim() && Near(p, Stone, 13.0f) && Find(p, s.cast[SlotOldGrunt]))
    {
        if (Count(p, WhereHellscreamFell, CreditStone) || Ready(p, WhereHellscreamFell)) s.spoken = true;       // he has heard it before
        else if (Begin(s, WhereHeFell, Knelt)) s.spoken = true;
        if (s.spoken)
        {
            Walk(v, 1631.0f, -3079.6f, Floor(p, 1631.0f, -3079.6f, 87.6f), 5.3f); Walk(m, 1635.8f, -3079.4f, Floor(p, 1635.8f, -3079.4f, 87.6f), 4.0f);
            if (Creature* old = Find(p, s.cast[SlotOldGrunt])) old->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
        }
    }
    if (m)
    {
        bool const takes = Ready(p, WhereHellscreamFell) && Near(p, Stone, 40.0f, 25.0f) && !s.scene;
        if (takes && !m->HasNpcFlag(UNIT_NPC_FLAG_QUESTGIVER)) { m->SetNpcFlag(UNIT_NPC_FLAG_QUESTGIVER); p->PlayerTalkClass->SendQuestGiverStatus(uint8(p->GetQuestDialogStatus(m)), m->GetGUID()); }
        else if (!takes && m->HasNpcFlag(UNIT_NPC_FLAG_QUESTGIVER)) m->RemoveNpcFlag(UNIT_NPC_FLAG_QUESTGIVER);
    }
}

// ---- places from which one looks
void UpdateLookouts(Player* p, State& s)
{
    if (p->GetMapId() != 1 || p->IsInFlight() || s.scene || !p->IsAlive()) return;
    if (Open(p, StrangersInTheForest))
    {
        uint32 const seen = Remembered(p, KeptForestSong);
        for (uint32 n = 0; n < 2; ++n)
            if (!(seen & (1u << n)) && Near(p, n ? LookoutB : LookoutA, 9.0f, 6.0f) && (n ? Begin(s, Moss) : Begin(s, FromAbove)))
            {
                Remember(p, KeptForestSong, seen | (1u << n)); p->KilledMonsterCredit(CreditForestSong);
                return;
            }
    }
    if (Open(p, HowCloseTheyStand))
    {
        uint32 const seen = Remembered(p, KeptMarsh);
        for (uint32 n = 0; n < 3; ++n)
            if (!(seen & (1u << n)) && Near(p, Marsh[n], 10.0f, 7.0f) && Begin(s, OverTheMarsh[n]))
            {
                Remember(p, KeptMarsh, seen | (1u << n)); p->KilledMonsterCredit(CreditMarsh);
                return;
            }
    }
}

// ---- in another shape
void Undress(Player* p, State& s)
{
    if (!s.worn) return;
    s.worn = 0; p->RestoreDisplayId();
    if (s.sheltered) { s.sheltered = false; p->SetImmuneToNPC(false); }
}
void UpdateShape(Player* p, State& s)
{
    if (!Taken(p, InTheirOwnWords)) { s.unmasked = s.sentinel = s.greeted = false; }
    bool const elf = Taken(p, InTheirOwnWords) && !s.unmasked && p->IsAlive() && Near(p, ForestSong, 115.0f, 60.0f);
    bool const broken = Taken(p, ACup) && p->IsAlive() && Near(p, Harborage, 75.0f, 30.0f);
    if (!elf && !broken) { Undress(p, s); return; }
    if (!s.worn)
    {
        if (p->IsInCombat() || p->IsMounted() || p->IsInFlight()) return;
        s.worn = elf ? 1957 : 19841;      // his choice, for every player
        if (elf) { s.sheltered = true; p->SetImmuneToNPC(true); }
        Show(p, elf ? "The glamour settles over you. To them you are a night elf." : "Your back bends, and your skin turns gray. To them you are one of the Broken.");
    }
    Wear(p, s.worn);
    if (elf && !s.greeted && !s.scene) if (Creature* q = Spawned(p, QuartermasterSpawn)) if (p->GetDistance(q) < 13.0f) s.greeted = Begin(s, GoodEvening);
    if (elf && !s.sentinel && Ready(p, InTheirOwnWords) && Near(p, SentinelAt, 42.0f, 25.0f))
    {
        s.sentinel = s.unmasked = true; Undress(p, s);
        if (Creature* c = Enemy(p, s, WatchfulSentinel, SentinelAt))
        {
            c->SetFacingToObject(p); Tell(p, c, EMOTE_ONESHOT_TALK, false, "Elune-adore. How strange. You cast the wrong shadow.");
            ObjectGuid const g = c->GetGUID();
            p->m_Events.AddEventAtOffset([p, g] { if (Creature* x = Find(p, g)) if (x->IsAlive()) SetOn(x, p); }, 2500ms);
        }
    }
}

// ---- 25: the jungle
void Brought(Player* p, State&) { if (Open(p, TheDarkspear) && !Count(p, TheDarkspear, CreditBrought)) p->KilledMonsterCredit(CreditBrought); }
void UpdateJungle(Player* p, State& s)
{
    if (!Taken(p, TheDarkspear)) { s.zentari = s.leaper = s.struck = s.sat = false; s.leap = 0; return; }
    if (p->GetMapId() != 0) return;
    if (!s.zentari)
    {
        if (Find(p, s.cast[SlotZentari]) && Near(p, Bush, 10.0f) && !p->IsInCombat() && Begin(s, InTheBush)) s.zentari = true;
        else if (s.fresh && Remembered(p, KeptCaptives)) s.zentari = true;       // he comes back in the middle of it
        return;
    }
    Creature* v = Find(p, s.cast[SlotValannaWaits]); Creature* z = Find(p, s.cast[SlotZentari]);
    if (!s.leaper)
    {
        if (!v || !z || p->IsInCombat() || !Near(p, JungleEdge, 14.0f)) return;
        if (Count(p, TheDarkspear, CreditCaptives) < 3) return;
        s.leaper = true;
        if (Count(p, TheDarkspear, CreditBrought) || Ready(p, TheDarkspear)) { s.struck = s.sat = true; return; }
        // out of a tree, onto the place the author chose
        if (Creature* t = p->SummonCreature(Leaper, Tree.x + 5.0f, Tree.y + 2.0f, Tree.z + 13.0f, Tree.o, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 60000, nullptr, true))
        {
            s.foes.push_back(t->GetGUID()); s.leaperGuid = t->GetGUID(); t->SetReactState(REACT_PASSIVE);
            t->GetMotionMaster()->MoveJump(Tree.x, Tree.y, Tree.z, 9.0f, 5.0f);
        }
        s.leap = 0;
        // Zen'tari has heard the leaves
        float const a = v->GetAngle(Tree.x, Tree.y), x = v->GetPositionX() + 1.8f * std::cos(a), y = v->GetPositionY() + 1.8f * std::sin(a);
        z->GetMotionMaster()->Clear(); Walk(z, x, y, Floor(p, x, y, v->GetPositionZ()), a, true);
        return;
    }
    Creature* t = Find(p, s.leaperGuid);
    if (!s.struck)
    {
        s.leap += Tick;
        if (s.leap == 2500 && t && v) { t->SetFacingToObject(v); t->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK_THROWN); if (z) t->CastSpell(z, 10277, true); }
        if (s.leap < 3500) return;
        s.struck = true;
        if (z) { z->SetImmuneToNPC(true); z->HandleEmoteCommand(EMOTE_ONESHOT_WOUND_CRITICAL); z->SetHealth(std::max<uint32>(1, z->CountPctFromMaxHealth(35))); z->SetStandState(UNIT_STAND_STATE_KNEEL); Tell(p, z, 0, true, "The spear was meant for Valanna. Zen'tari is standing in its way."); }
        if (t && v) { t->SetReactState(REACT_AGGRESSIVE); v->SetImmuneToNPC(false); SetOn(t, v); Helper::Engage(v, t); }
        return;
    }
    if (!s.sat && (!t || !t->IsAlive()) && !p->IsInCombat())
    {
        if (z) z->SetStandState(UNIT_STAND_STATE_SIT);
        if (v) v->SetImmuneToNPC(true);
        s.sat = Begin(s, OneOfUs, Brought);
    }
}

// ---- the others
void UpdateRest(Player* p, State& s)
{
    // 31: whoever frees them has to get past the captain
    if (!Taken(p, HeldAtLostPoint)) s.captain = false;
    else if (!s.captain && Count(p, HeldAtLostPoint, CreditScouts) >= 2 && Near(p, CaptainAt, 38.0f, 20.0f))
    {
        s.captain = true;
        if (Creature* c = Enemy(p, s, DeserterCaptain, CaptainAt)) { Tell(p, c, EMOTE_ONESHOT_POINT, false, "And where do you think you're going with my ransom?"); SetOn(c, p); }
    }
    // 37: the overseer and his two golems
    if (!Taken(p, ThoseWhoDig)) s.overseer = false;
    else if (!s.overseer && Count(p, ThoseWhoDig, CreditSlaves) >= 8 && Near(p, OverseerAt, 34.0f, 15.0f))
    {
        s.overseer = true;
        if (Creature* c = Enemy(p, s, Overseer, OverseerAt)) { Tell(p, c, EMOTE_ONESHOT_POINT, false, "Back in the pit, the lot o' ye! And you, elf, ye'll fetch a bonny price!"); SetOn(c, p); }
        float const o = OverseerAt.o + float(M_PI) / 2;
        for (float side : { 2.6f, -2.6f }) SetOn(Enemy(p, s, OverseersGolem, OverseerAt, side * std::cos(o), side * std::sin(o)), p);
    }
    // 38: Sarophas on the ledge
    if (!Taken(p, EnginesOfWar)) s.golem = false;
    else if (Creature* a = Find(p, s.cast[SlotLedge]))
    {
        bool const found = Count(p, EnginesOfWar, CreditFoundHim) > 0 || Ready(p, EnginesOfWar);
        if (!s.golem && !found && Near(p, Ledge, 26.0f, 9.0f))
        {
            s.golem = true; a->SetImmuneToNPC(false);
            float const x = 3.0f * std::cos(Ledge.o), y = 3.0f * std::sin(Ledge.o);
            if (Creature* g = Enemy(p, s, LedgeGolem, Ledge, x, y)) { s.golemGuid = g->GetGUID(); SetOn(g, a); Helper::Engage(a, g); }
            a->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0); Begin(s, TheLeftSide);
        }
        else if (s.golem && !found)
        {
            Creature* g = Find(p, s.golemGuid);
            if ((!g || !g->IsAlive()) && !a->GetVictim() && Near(p, Ledge, 20.0f, 9.0f)) { a->SetImmuneToNPC(true); p->KilledMonsterCredit(CreditFoundHim); }
            else if (!g && !Near(p, Ledge, 60.0f, 60.0f)) s.golem = false;       // he ran away from it: once more
        }
    }
    // 27 and 39: two who talk once he comes back
    if (!Taken(p, AWager)) s.counted = false;
    else if (!s.counted && Ready(p, AWager) && !p->IsInCombat() && Near(p, NemethAt, 14.0f)) s.counted = Begin(s, TheCount);
    if (!Taken(p, BurntEarth)) s.ash = false;
    else if (!s.ash && Ready(p, BurntEarth) && !p->IsInCombat() && Near(p, Wagon, 13.0f)) s.ash = Begin(s, TheWord);
    // 150
    if (Open(p, WhatTheyCameFor) && !p->IsInCombat() && !p->IsMounted() && Near(p, Reeds, 7.0f, 5.0f))
        Begin(s, InTheReeds, [](Player* q, State&) { if (Open(q, WhatTheyCameFor)) q->KilledMonsterCredit(CreditHeard); });
    if (s.scene == InTheReeds && !Near(p, Reeds, 22.0f, 12.0f)) { s.scene = nullptr; s.after = nullptr; }
    if (!Taken(p, ACup)) s.cup = false;
}
// Elosai runs from the post at the end of Blizzard's own quest, and for whoever has seen that she doesn't come back.
void UpdateElosai(Player* p, State& s)
{
    bool const gone = Done(p, TestingTheTonic) && !Taken(p, Enough) && !Taken(p, WhatGathersBelow);      // whoever still has something to hand in to her finds her
    if (p->GetMapId() != 1 || !p->IsWithinDist2d(-5444.9f, -2466.5f, 200.0f)) { s.elosaiHidden = false; s.elosai = s.elosai ? 90000 : 0; return; }
    if (s.elosai && s.elosai < 90000) s.elosai += Tick;                          // the end of the quest is still playing
    if (!gone || (s.elosai && s.elosai < 90000)) return;
    Creature* c = Spawned(p, ElosaiSpawn);
    if (c && p->HaveAtClient(c)) c->DestroyForPlayer(p);
}

void HandedIn(Player* p, State& s, uint32 q)
{
    switch (q)
    {
        case BlightedWater: Begin(s, Unscientific); break;
        case SuitableSurroundings: Begin(s, AWorkingMind); break;
        case AWager: if (!Begin(s, WretchedLiar) && s.scene == TheCount) s.after = [](Player*, State& t) { Begin(t, WretchedLiar); }; break;
        case WhereHellscreamFell: if (Creature* m = Find(p, s.cast[SlotCanyonMirveda])) m->RemoveNpcFlag(UNIT_NPC_FLAG_QUESTGIVER); break;
        default: break;
    }
}
constexpr uint32 Watched[] = { 13, 15, 25, 27, 31, 32, 33, 37, 38, 39, 44, 147, 149, 150 };
void UpdateQuests(Player* p, State& s)
{
    for (uint32 n : Watched)
    {
        uint32 const q = 121000 + n;
        bool const now = Done(p, q), taken = Taken(p, q);
        if (now && !s.done[n] && !s.fresh) HandedIn(p, s, q);
        if (taken && !s.took[n] && !s.fresh)      // taken this moment, perhaps for the second time: from the beginning
        {
            if (q == StrangersInTheForest) Remember(p, KeptForestSong, 0);
            if (q == HowCloseTheyStand) Remember(p, KeptMarsh, 0);
            if (q == TheDarkspear) Remember(p, KeptCaptives, 0);
            if (q == HeldAtLostPoint) Remember(p, KeptScouts, 0);
        }
        s.done[n] = now; s.took[n] = taken;
    }
    bool const tonic = Done(p, TestingTheTonic);
    if (s.fresh) s.elosai = tonic ? 90000 : 0; else if (tonic && !s.elosai) s.elosai = Tick;
    // Their old places empty behind his back, not before his eyes.
    struct Leaves { uint32 quest, spawn; };
    static constexpr Leaves leaves[] = { { WhereHellscreamFell, SpawnValannaPost }, { TheDarkspear, SpawnValannaJungle }, { EnginesOfWar, SpawnSarophasGorge } };
    for (Leaves const& l : leaves)
    {
        if (!Taken(p, l.quest)) { s.left.erase(l.quest); continue; }
        if (s.left.count(l.quest)) continue;
        Creature* c = Spawned(p, l.spawn);
        if (s.fresh || !c || p->GetDistance(c) > (l.quest == EnginesOfWar ? 0.0f : AwayFrom)) s.left.insert(l.quest);
    }
}
// our own permanent people come and go with the quests: told to his client as soon as it changes
void UpdateSight(Player* p)
{
    for (uint32 g : { uint32(SpawnValannaPost), uint32(SpawnMirvedaPost), uint32(SpawnValannaJungle), uint32(SpawnZentari), uint32(SpawnSarophasGorge) })
        if (Creature* c = Spawned(p, g)) if (p->IsWithinDist(c, 120.0f) && p->HaveAtClient(c) != p->CanSeeOrDetect(c, false, true)) p->UpdateVisibilityOf(c);
}

void Clear(Player* p, State& s)
{
    Undress(p, s);
    for (ObjectGuid& g : s.cast) Remove(p, g);
    for (ObjectGuid& g : s.foes) Remove(p, g);
    s.foes.clear(); s.back.fill(0); s.scene = nullptr; s.after = nullptr; s.fresh = true;
    s.canyon = s.spoken = s.zentari = s.leaper = s.struck = s.sat = s.golem = s.sentinel = s.unmasked = false;
}
class cots_act_two_player : public PlayerScript
{
public:
    cots_act_two_player() : PlayerScript("cots_act_two_player", { PLAYERHOOK_ON_UPDATE, PLAYERHOOK_ON_BEFORE_LOGOUT, PLAYERHOOK_ON_BEFORE_TELEPORT, PLAYERHOOK_ON_PLAYER_JUST_DIED }) { }
    void OnPlayerUpdate(Player* p, uint32 diff) override
    {
        if (!p->IsInWorld() || p->GetTeamId(true) != TEAM_HORDE || p->IsBeingTeleported()) return;
        State& s = Of(p);
        s.now += diff; s.timer += diff;
        if (s.timer < Tick) return;
        s.timer = std::min<uint32>(s.timer - Tick, Tick);
        UpdateQuests(p, s);
        UpdateShape(p, s);
        UpdateCanyon(p, s);
        UpdateJungle(p, s);
        UpdateRest(p, s);
        UpdateLookouts(p, s);
        UpdateActors(p, s);
        UpdateFoes(p, s);
        UpdateElosai(p, s);
        RunScene(p, s);
        UpdateSight(p);
        s.fresh = false;
    }
    void OnPlayerJustDied(Player* p) override { Undress(p, Of(p)); }
    void OnPlayerBeforeLogout(Player* p) override { Clear(p, Of(p)); }
    bool OnPlayerBeforeTeleport(Player* p, uint32 map, float x, float y, float, float, uint32, Unit*) override
    {
        // a short step (a blink, a door) ends nothing
        if (p->GetMapId() != map || p->GetDistance2d(x, y) > 120.0f) Clear(p, Of(p));
        return true;
    }
};

// Blizzard's Anchorite Avuun is handed a cup.
class cots_act_two_all : public AllCreatureScript
{
public:
    cots_act_two_all() : AllCreatureScript("cots_act_two_all") { }
    bool CanCreatureGossipHello(Player* p, Creature* c) override
    {
        if (c->GetEntry() != AvuunStock || !Open(p, ACup)) return false;
        State& s = Of(p);
        if (s.cup || s.scene || c->getStandState() != UNIT_STAND_STATE_STAND || c->IsInCombat()) return s.cup;
        s.cup = true; c->SetFacingToObject(p);
        Begin(s, TheCup, [](Player* q, State& t)
        {
            Creature* a = Spawned(q, AvuunSpawn);
            if (!a) { t.cup = false; return; }
            a->HandleEmoteCommand(EMOTE_ONESHOT_NONE); a->SetStandState(UNIT_STAND_STATE_DEAD);
            a->m_Events.AddEventAtOffset([a] { if (a->getStandState() == UNIT_STAND_STATE_DEAD) a->SetStandState(UNIT_STAND_STATE_STAND); }, 40s);
            Begin(t, WakeUp, [](Player* r, State&) { if (Open(r, ACup)) r->KilledMonsterCredit(CreditCup); });
        });
        return true;
    }
};
}

bool Cots::SeenTwo(Player const* seer, uint32 entry)
{
    Player* p = const_cast<Player*>(seer);
    if (p->GetTeamId(true) != TEAM_HORDE) return true;
    State& s = Of(p);
    if (entry == ValannaPost || entry == MirvedaPost) return !s.left.count(WhereHellscreamFell);
    if (entry == ValannaJungle || entry == ZentariJungle) return !s.left.count(TheDarkspear);
    if (entry == SarophasGorge) return !s.left.count(EnginesOfWar);
    return true;
}
bool Cots::ClickTwo(Player* p, Creature* c)
{
    uint32 const e = c->GetEntry(); State& s = Of(p);
    if (e >= CaptiveFirst && e <= CaptiveSister)
    {
        uint32 const n = e - CaptiveFirst, free = Remembered(p, KeptCaptives);
        if (!Open(p, TheDarkspear) || (free & (1u << n)) || p->IsInCombat()) return true;
        Remember(p, KeptCaptives, free | (1u << n));
        p->HandleEmoteCommand(EMOTE_ONESHOT_KNEEL); c->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP); c->SetStandState(UNIT_STAND_STATE_STAND);
        Tell(p, c, EMOTE_ONESHOT_TALK, false, CaptiveLines[n]);
        p->KilledMonsterCredit(CreditCaptives);
        return true;
    }
    if (e == OgreScout)
    {
        uint32 const n = c->GetGUID() == s.cast[SlotScouts] ? 0 : 1, free = Remembered(p, KeptScouts);
        if (!Open(p, HeldAtLostPoint) || (free & (1u << n)) || p->IsInCombat()) return true;
        Remember(p, KeptScouts, free | (1u << n));
        p->HandleEmoteCommand(EMOTE_ONESHOT_KNEEL); c->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP); c->SetStandState(UNIT_STAND_STATE_STAND);
        Tell(p, c, EMOTE_ONESHOT_CHEER, false, "Good elf! Scout very hungry.");
        Route::Hold(c); ObjectGuid const g = c->GetGUID();
        c->m_Events.AddEventAtOffset([c] { c->GetMotionMaster()->MovePoint(0, -3936.9f, -2845.0f, 41.9f, FORCED_MOVEMENT_RUN); }, 2500ms);
        p->m_Events.AddEventAtOffset([p, g] { Route::Free(g); if (Creature* x = Find(p, g)) x->DespawnOrUnsummon(); }, 7s);
        p->KilledMonsterCredit(CreditScouts);
        return true;
    }
    if (e == SlaveOurs)
    {
        if (!Open(p, ThoseWhoDig)) return false;        // he says what Blizzard lets him say
        if (Count(p, ThoseWhoDig, CreditSlaves) >= 8 || p->IsInCombat() || Route::Busy(c)) return true;
        static constexpr char const* lines[] = { "Is it true? I can simply... walk?", "Is it true? I can simply... walk?", "Bless you! Which way is up?", "The sun. I'd like to see the sun." };
        Route::Hold(c); ObjectGuid const g = c->GetGUID();
        c->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0); c->SetFacingToObject(p); Tell(p, c, EMOTE_ONESHOT_TALK, false, lines[urand(0, 3)]);
        c->m_Events.AddEventAtOffset([c, g] { Route::Free(g); c->DespawnOrUnsummon(0ms, 90s); }, 4s);
        p->KilledMonsterCredit(CreditSlaves);
        return true;
    }
    return false;
}
void AddSC_cots_act_two() { new cots_act_two_player(); new cots_act_two_all(); }
