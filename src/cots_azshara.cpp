// Children of the Sun, Azshara: the three at Valormok, the way to the ridge, the meeting in the ruins, the council, and the two who went their own way.
#include "cots_azshara.h"
#include "cots_common.h"
#include "AllCreatureScript.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "TemporarySummon.h"
#include <cstring>

namespace
{
using namespace Cots;
constexpr uint32 Tick = 500, TeleportFlash = 41232, WhiteLight = 9700155, GhostVisual = 22650;
constexpr float SeeFar = 110.0f, SeeHigh = 50.0f, AwayFrom = 35.0f;
constexpr bool Does = true, Says = false;
constexpr Place Camp{ 1, 3567.0f, -4399.5f, 112.0f, 0.0f }, Cliff{ 1, 3675.1118f, -5046.604f, 136.15367f, 4.1386523f };
constexpr Place Hall{ 1, 1917.6f, -4127.9f, 43.3f, 2.18f };              // before the ambassador
constexpr Place Seat{ 1, 3986.848f, -4775.987f, 304.6715f, 0.6695048f }, Middle{ 1, 3993.6f, -4771.6f, 304.8f, 0.0f };

struct State;
struct Line { uint32 who, to, wait, emote; bool action; char const* text; void (*also)(Player*, State&) = nullptr; };
enum Slots : uint32 { SlotRuinMirveda, SlotRuinValanna, SlotRuinNemeth, SlotWalkValanna, SlotWalkMirveda, SlotSeats, SlotVoice = SlotSeats + 11, SlotCount };
struct State : DataMap::Base
{
    uint32 timer = 0; bool fresh = true;
    std::array<ObjectGuid, SlotCount> cast{};
    std::set<uint32> left;                          // quests whose people have gone from Valormok
    Line const* scene = nullptr; std::size_t lines = 0, next = 0; uint32 wait = 0; void (*after)(Player*, State&) = nullptr;
    bool ridge = false, spoken = false, home = false;       // 50: they stand at the edge; they have spoken; they walk to their places in the camp
    bool council = false, second = false; uint32 outside = 1, seats = 0; ObjectGuid light;
    uint32 mumble = 6000, line = 0, arrives = 0;
    bool empty = false; uint32 before = 1;          // 69: the naga have gone from the ruins for him
};
State& Of(Player* p) { return *p->CustomData.GetDefault<State>("children_azshara"); }
uint32 Count(Player* p, uint32 quest, uint32 credit) { return p->GetReqKillOrCastCurrentCount(quest, int32(credit)); }

// ---- what is said: who, to whom he turns (Him: the player), how long after the line before (0: as long as that one takes to read), gesture
constexpr uint32 Nobody = 1000, Him = 1001;
constexpr Line AtTheEdge[] = {
    { SlotWalkMirveda, Nobody, 4500, EMOTE_ONESHOT_POINT, Says, "Our ancestors lived down there. Four of them still speak to us." },
    { SlotWalkValanna, SlotWalkMirveda, 0, EMOTE_ONESHOT_TALK, Says, "Then we owe them a hearing." },
    { SlotWalkValanna, Him, 4500, EMOTE_ONESHOT_POINT, Says, "The streets belong to the naga. Back to Valormok! We clear the city first." } };
constexpr Line WhoWasThat[] = {
    { SlotRuinNemeth, SlotRuinMirveda, 3000, EMOTE_ONESHOT_QUESTION, Says, "Who was that?" },
    { SlotRuinMirveda, SlotRuinNemeth, 0, EMOTE_ONESHOT_NO, Says, "Nobody of Eldarath. He had no part in the spell!" },
    { SlotRuinValanna, SlotRuinMirveda, 0, EMOTE_ONESHOT_TALK, Says, "He called out to a dead city. And he was alive." },
    { SlotRuinMirveda, SlotRuinValanna, 0, EMOTE_ONESHOT_QUESTION, Says, "\"Nobody here is hungry.\" Do you understand what that means?" } };
enum Seats_ : uint32 { Amb = SlotSeats, Pyr, Mir, Val, Nem, Sar, Cae, Bal, Cys, Bra, Vae };
// the eleven who sit in the circle. The place between Balandar and Braelyn stays empty: it was Elosai's
struct Chair { uint32 entry; Place at; };
constexpr Chair Chairs[] = {
    { CouncilDawnsinger, { 1, 3989.1233f, -4776.6953f, 304.68686f, 0.73233736f } }, { CouncilPyreanor, { 1, 3987.543f, -4772.118f, 304.7108f, 0.6969983f } },
    { CouncilMirveda, { 1, 3986.2078f, -4764.389f, 304.78488f, 5.08737f } }, { CouncilValanna, { 1, 3988.4224f, -4763.568f, 304.7972f, 5.1109324f } }, { CouncilNemeth, { 1, 3990.8257f, -4763.398f, 304.80328f, 4.643626f } },
    { CouncilSarophas, { 1, 3993.3813f, -4764.736f, 304.80283f, 4.3412514f } }, { CouncilCaelynn, { 1, 3996.6401f, -4766.681f, 304.80447f, 3.9171348f } }, { CouncilBalandar, { 1, 3997.875f, -4768.2383f, 304.80447f, 3.811106f } },
    { CouncilCyssa, { 1, 3997.7039f, -4780.1855f, 304.76883f, 2.5308988f } }, { CouncilBraelyn, { 1, 4000.6748f, -4774.5674f, 304.80307f, 3.2534726f } }, { CouncilVaelorin, { 1, 3999.446f, -4777.671f, 304.78534f, 2.9275303f } } };
void PutLight(Player* p, State& s)
{
    if (GameObject* g = p->SummonGameObject(WhiteLight, Middle.x, Middle.y, Floor(p, Middle.x, Middle.y, Middle.z), 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 600, false)) s.light = g->GetGUID();
    for (uint32 i = Pyr; i <= Vae; ++i) if (Creature* c = Find(p, s.cast[i])) c->SetFacingTo(c->GetAngle(Middle.x, Middle.y));      // all of them look at it
}
void TakeLight(Player* p, State& s)
{
    if (s.light && p->IsInWorld()) if (GameObject* g = ObjectAccessor::GetGameObject(*p, s.light)) g->Delete();
    s.light.Clear();
}
// the prince himself, as they saw him in the deep: a shape of light between them, for as long as his voice lasts
void PrinceComes(Player* p, State& s)
{
    Creature* c = Call(p, Stranger, Middle.x, Middle.y, Middle.z, 0.0f);
    if (!c) return;
    s.cast[SlotVoice] = c->GetGUID(); c->SetName("Tortheldrin"); c->AddAura(GhostVisual, c); c->CastSpell(c, TeleportFlash, true);
    if (Creature* a = Find(p, s.cast[Amb])) c->SetFacingToObject(a);
}
void Leave(Player* p, State& s, uint32 seat)
{
    if (Creature* c = Find(p, s.cast[seat])) { c->CastSpell(c, TeleportFlash, true); c->DespawnOrUnsummon(900ms); }
    s.cast[seat].Clear();
}
void BraelynLeaves(Player* p, State& s) { Leave(p, s, Bra); }
// the light goes with him, at the moment when he vanishes
void PrinceGoes(Player* p, State& s) { Leave(p, s, SlotVoice); p->m_Events.AddEventAtOffset([p] { if (p->IsInWorld()) TakeLight(p, Of(p)); }, 900ms); }
template <uint32 A, uint32 B> void TwoLeave(Player* p, State& s) { Leave(p, s, A); if (B != A) Leave(p, s, B); }
void AllSalute(Player* p, State& s)
{
    for (uint32 i = Pyr; i <= Vae; ++i) if (Creature* c = Find(p, s.cast[i])) { c->HandleEmoteCommand(EMOTE_ONESHOT_SALUTE); if (i != Amb) Tell(p, c, 0, Says, "Kael'thas Sunstrider!"); }
}
constexpr Line Council[] = {
    { Pyr, Amb, 5000, EMOTE_ONESHOT_QUESTION, Says, "You summon the envoys of Quel'Thalas to the edge of the world without a word of explanation. I trust that you have cause, Ambassador." },
    { Amb, Pyr, 0, EMOTE_ONESHOT_TALK, Says, "I have. Listen, and judge for yourselves." },
    { Amb, Nobody, 2500, EMOTE_ONESHOT_KNEEL, Does, "Dawnsinger lays the splinter into the light.", PutLight },
    { SlotVoice, Nobody, 3500, EMOTE_ONESHOT_TALK, Says, "The Well is gone, but my city still stands. Nobody here is hungry, and nobody dies.", PrinceComes },
    { SlotVoice, Nobody, 7500, EMOTE_ONESHOT_TALK, Says, "Come to Eldre'Thalas, in the southern forests. There is enough for everyone." },
    { Nobody, Nobody, 7000, 0, Does, nullptr, PrinceGoes },
    { Pyr, Mir, 2500, EMOTE_ONESHOT_QUESTION, Says, "Can you prove that this is genuine?" },
    { Mir, Pyr, 0, EMOTE_ONESHOT_YES, Says, "I have. The crystal is Highborne work, and the voice was bound to it soon after the Sundering." },
    { Sar, Mir, 0, EMOTE_ONESHOT_EXCLAMATION, Says, "Then his invitation is ten thousand years old. Empires have turned to dust in less!" },
    { Cae, Sar, 0, EMOTE_ONESHOT_NO, Says, "His city endures. It lies in Feralas, and the orcs call it Dire Maul. They took the work of the Highborne for a fighting pit." },
    { Bal, Cae, 0, EMOTE_ONESHOT_TALK, Says, "Ogres hold the northern quarter. Beyond the western gate the lamps still burn, and no ogre will set foot there." },
    { Cys, Bal, 9000, EMOTE_ONESHOT_TALK, Says, "Lamps of that kind feed on magic. Something has sustained them for ten thousand years." },
    { Bra, Cys, 0, EMOTE_ONESHOT_LAUGH, Says, "You would chase an echo while Felwood overflows with power? Debate as long as you like. I intend to take it!" },
    { Nobody, Nobody, 7000, 0, Does, nullptr, BraelynLeaves },
    { Val, Amb, 3000, EMOTE_ONESHOT_QUESTION, Says, "She knows too much, Ambassador. Shall I bring her back?" },
    { Amb, Val, 0, EMOTE_ONESHOT_NO, Says, "Let her go. Quel'Thalas has no use for ambition without discipline." },
    { Vae, Amb, 0, EMOTE_ONESHOT_TALK, Says, "Prince Kael'thas must be informed at once." },
    { Amb, Vae, 0, EMOTE_ONESHOT_TALK, Says, "His Highness deserves certainty, Magister. He shall have it from me." },
    { Vae, Amb, 0, EMOTE_ONESHOT_BOW, Says, "A wise precaution, Ambassador." },
    { Amb, Cae, 0, EMOTE_ONESHOT_POINT, Says, "Magistrix Caelynn, the expedition is yours. Cyssa will guard it, and Nemeth will find you a way in. To the tauren, you are scholars cataloguing old stones." },
    { Mir, Amb, 0, EMOTE_ONESHOT_BEG, Says, "I have studied this hunger for years, Ambassador. My place is in that city!" },
    { Amb, Mir, 0, EMOTE_ONESHOT_NO, Says, "You have staked your life's work on a cure, Mirveda. I require a judge who has not." },
    { Cae, Amb, 0, EMOTE_ONESHOT_BOW, Says, "You will have the truth, Ambassador, whatever it may be." },
    { Amb, Nobody, 0, EMOTE_ONESHOT_TALK, Says, "We have outlived the Sundering, our exile and the Scourge. We shall outlive this hunger as well. For Quel'Thalas! For Kael'thas Sunstrider!" },
    { Nobody, Nobody, 7500, 0, Does, nullptr, AllSalute },
    { Nobody, Nobody, 4500, 0, Does, nullptr, TwoLeave<Pyr, Pyr> }, { Nobody, Nobody, 1500, 0, Does, nullptr, TwoLeave<Sar, Bal> }, { Nobody, Nobody, 1500, 0, Does, nullptr, TwoLeave<Cae, Cys> }, { Nobody, Nobody, 1500, 0, Does, nullptr, TwoLeave<Nem, Vae> }, { Nobody, Nobody, 1500, 0, Does, nullptr, TwoLeave<Mir, Val> },
    { Nobody, Nobody, 3500, 0, Does, nullptr } };
// the second council: everybody but Braelyn, whose place is empty now as well
void AllLookAtHim(Player* p, State& s) { for (uint32 i = Amb; i <= Vae; ++i) if (Creature* c = Find(p, s.cast[i])) c->SetFacingToObject(p); }
void HeShakesHisHead(Player* p, State&) { p->HandleEmoteCommand(EMOTE_ONESHOT_NO); }
void AmbTurnsAway(Player* p, State& s) { if (Creature* c = Find(p, s.cast[Amb])) c->SetFacingToObject(p); if (Creature* c = Find(p, s.cast[Cae])) c->SetFacingTo(c->GetAngle(Middle.x, Middle.y)); }
void CaelynnLeaves(Player* p, State& s) { Leave(p, s, Cae); }
constexpr Line Council2[] = {
    { Nobody, Nobody, 3000, 0, Does, nullptr, PutLight },
    { Amb, Cae, 2000, EMOTE_ONESHOT_QUESTION, Says, "Magistrix Caelynn, you have seen the city of the prince. What is your report?" },
    { Cae, Amb, 0, EMOTE_ONESHOT_TALK, Says, "Eldre'Thalas is dead, Ambassador. We found nothing there but ghosts." },
    { Sar, Cae, 0, EMOTE_ONESHOT_EXCLAMATION, Says, "All of them? But the lamps were burning!" },
    { Cae, Sar, 0, EMOTE_ONESHOT_NO, Says, "Nobody was left to put them out." },
    { Mir, Cae, 0, EMOTE_ONESHOT_QUESTION, Says, "And the cure? The prince declared that nobody in his city was hungry." },
    { Cae, Nobody, 4500, EMOTE_ONESHOT_TALK, Says, "He was the last of them, and he had lost his mind." },
    { Mir, Cae, 5000, EMOTE_ONESHOT_TALK, Says, "Then there was no cure." },
    { Cae, Mir, 4500, EMOTE_ONESHOT_NO, Says, "No. There was none." },
    { Pyr, Cae, 5000, EMOTE_ONESHOT_QUESTION, Says, "What sustained him for ten thousand years, Magistrix?" },
    { Cae, Pyr, 5000, EMOTE_ONESHOT_TALK, Says, "Something that is dead now." },
    { Pyr, Nobody, 4000, EMOTE_ONESHOT_YES, Says, "Good." },
    { Amb, Cys, 4000, EMOTE_ONESHOT_QUESTION, Says, "Champion Cyssa, do you confirm this?" },
    { Cys, Amb, 0, EMOTE_ONESHOT_SALUTE, Says, "I do, Ambassador." },
    { Amb, Nem, 0, EMOTE_ONESHOT_QUESTION, Says, "Nemeth?" },
    { Nem, Amb, 3500, EMOTE_ONESHOT_YES, Says, "We came too late for all of them." },
    { Amb, Him, 0, EMOTE_ONESHOT_QUESTION, Says, "And you, $N? You brought us his voice. Do you have anything to add?" },
    { Cae, Him, 5000, 0, Does, "Caelynn lays a hand on her sleeve. All of them are looking at you.", AllLookAtHim },
    { Nobody, Nobody, 4500, 0, Does, nullptr, HeShakesHisHead },
    { Vae, Amb, 3500, EMOTE_ONESHOT_TALK, Says, "Do not despair, my friends. Prince Kael'thas is forging a path of his own in Outland, and he has forgotten none of us." },
    { Mir, Cae, 0, EMOTE_ONESHOT_BOW, Says, "You have told me the truth, Magistrix, and I am grateful for it. Most would have tried to spare me." },
    { Cae, Nobody, 0, 0, Does, "Caelynn does not answer." },
    { Val, Mir, 4000, EMOTE_ONESHOT_TALK, Says, "Come, Mirveda. We are going home. I have a bag full of seeds, and you have a great deal of dead soil." },
    { Amb, Nobody, 0, EMOTE_ONESHOT_TALK, Says, "Then we return to our posts, as we always have. For Quel'Thalas! For Kael'thas Sunstrider!" },
    { Nobody, Nobody, 5000, 0, Does, nullptr, AllSalute },
    { Nobody, Nobody, 4500, 0, Does, nullptr, TwoLeave<Pyr, Vae> }, { Nobody, Nobody, 1500, 0, Does, nullptr, TwoLeave<Sar, Bal> }, { Nobody, Nobody, 1500, 0, Does, nullptr, TwoLeave<Cys, Nem> }, { Nobody, Nobody, 2000, 0, Does, nullptr, TwoLeave<Mir, Val> },
    { Nobody, Nobody, 2000, 0, Does, nullptr, AmbTurnsAway },
    { Cae, Nobody, 1500, 0, Does, "Caelynn takes a folded page out of her sleeve. She holds it over the light for a moment, and puts it away again." },
    { Nobody, Nobody, 7500, 0, Does, nullptr, CaelynnLeaves },
    { Nobody, Nobody, 2500, 0, Does, nullptr } };
constexpr char const* Mumbles[] = { "Eleven. Eleven. Ten. Eleven.", "One each evening. At sunset. Never before.", "My discipline is excellent. Excellent.", "No. No, that is incorrect. Again." };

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
        if (l.text) if (Creature* c = l.who < SlotCount ? Find(p, s.cast[l.who]) : nullptr; c && p->GetDistance(c) < 160.0f)
        {
            // he turns to the one he speaks to, who looks back at him
            Creature* he = l.to < SlotCount ? Find(p, s.cast[l.to]) : nullptr; Unit* to = l.to == Him ? static_cast<Unit*>(p) : he;
            if (to && to != c && !c->GetVictim()) c->SetFacingToObject(to);
            if (he && !he->GetVictim()) he->SetFacingToObject(c);
            Tell(p, c, l.emote, l.action, ForPlayer(p, l.text));
        }
        if (++s.next < s.lines) { uint32 const w = s.scene[s.next].wait; s.wait = w ? w : l.text ? 1300 + 42 * uint32(std::strlen(l.text)) : 1500; return; }
        if (s.after) { s.wait = 3500; return; }      // the last words are heard before anything follows from them
    }
    s.scene = nullptr;
    if (auto then = s.after) { s.after = nullptr; then(p, s); }
}

// ---- 50: Valanna and Mirveda go along to the ridge and back
bool Possible(Player* p) { return p->IsAlive() && p->GetMapId() == 1 && p->GetZoneId() == 16 && !p->IsInFlight() && !p->IsFlying(); }
void UpdateWalk(Player* p, State& s)
{
    bool const want = Taken(p, HighGround) && Possible(p);
    if (!Taken(p, HighGround)) s.ridge = s.spoken = s.home = false;
    if (s.fresh && Ready(p, HighGround)) s.spoken = true;
    static constexpr uint32 slots[] = { SlotWalkValanna, SlotWalkMirveda }, who[] = { ValannaRidge, MirvedaRidge }, was[] = { SpawnValannaValormok, SpawnMirvedaValormok };
    static constexpr Place edge[] = { { 1, 3672.9f, -5046.2f, 136.15f, 4.05f }, { 1, 3677.4f, -5047.6f, 136.15f, 4.25f } };
    bool const back = want && s.spoken && !s.scene && Near(p, Camp, 45.0f, 25.0f);
    for (uint32 i = 0; i < 2; ++i)
    {
        Creature* c = Find(p, s.cast[slots[i]]);
        if (!c) s.cast[slots[i]].Clear();
        if (!want || s.home) { if (c && !(s.home && s.left.count(HighGround))) Remove(p, s.cast[slots[i]]); continue; }
        if (!c)
        {
            if (back) continue;      // they are at home already
            Creature* from = s.left.count(HighGround) ? nullptr : Spawned(p, was[i]); float x, y, z, o = p->GetOrientation();
            if (from && p->GetDistance(from) < 50.0f) from->GetPosition(x, y, z, o);
            else p->GetClosePoint(x, y, z, p->GetObjectSize(), 4.0f, float(M_PI) * (i ? 1.2f : 0.8f));
            c = Call(p, who[i], x, y, z, o);
            if (!c) continue;
            s.cast[slots[i]] = c->GetGUID(); c->SetImmuneToNPC(false); Against(c, 14);
        }
        if (s.ridge) continue;
        if (c->GetVictim() && p->GetDistance(c) < 50.0f) continue;
        if (p->GetDistance(c) > 50.0f)
        {
            c->CombatStop(true); c->GetThreatMgr().ClearAllThreat();
            float x, y, z; p->GetClosePoint(x, y, z, p->GetObjectSize(), 4.0f, float(M_PI) * (i ? 1.2f : 0.8f));
            c->NearTeleportTo(x, y, z, p->GetOrientation()); c->GetMotionMaster()->Clear();
        }
        if (c->GetMotionMaster()->GetCurrentMovementGeneratorType() != FOLLOW_MOTION_TYPE) c->GetMotionMaster()->MoveFollow(p, 2.5f, float(M_PI) * (i ? 1.28f : 0.72f));
    }
    if (!want) return;
    if (!s.home && !s.left.count(HighGround)) s.left.insert(HighGround);          // the walkers have taken their places at once: nobody stands there twice
    if (!s.spoken && !s.ridge && !p->IsInCombat() && Near(p, Cliff, 14.0f, 8.0f) && Find(p, s.cast[SlotWalkValanna]) && Find(p, s.cast[SlotWalkMirveda]))
    {
        if (!Begin(s, AtTheEdge, [](Player* q, State& t) { t.ridge = false; t.spoken = true; if (Open(q, HighGround)) q->KilledMonsterCredit(CreditRidge); })) return;
        s.ridge = true;
        for (uint32 i = 0; i < 2; ++i) if (Creature* c = Find(p, s.cast[slots[i]])) { c->CombatStop(true); Walk(c, edge[i].x, edge[i].y, Floor(p, edge[i].x, edge[i].y, edge[i].z), edge[i].o); }
        Show(p, "Below lie the white towers of Eldarath, broken, in the last light of the day.");
    }
    if (s.ridge && !Near(p, Cliff, 60.0f, 40.0f)) { s.ridge = false; s.scene = nullptr; s.after = nullptr; }      // he has gone on: they speak when he comes again
    if (back && !s.home) { s.home = true; s.left.erase(HighGround); for (uint32 i : slots) Remove(p, s.cast[i]); }      // into their own places, all at once
}

// ---- 69: they wait in the ruins
bool Meets(Player* p) { return Taken(p, FallOfEldarath); }
// The avenues are clear: nobody of Blizzard's is in the ruins while the quest lasts, and after it until he has gone away
void UpdateAvenues(Player* p, State& s)
{
    float const far = p->GetMapId() == 1 ? p->GetDistance2d(3546.2f, -5238.0f) : 1e6f;
    bool const want = (Meets(p) || s.empty) && far < (s.empty ? 250.0f : 215.0f);
    if (want == s.empty) { if (want && p->GetPhaseMask() != DreamPhase && !p->IsGameMaster()) p->SetPhaseMask(DreamPhase, true); return; }
    if (want) { if (p->IsGameMaster()) return; s.before = std::max<uint32>(1, p->GetPhaseMask() & ~DreamPhase); s.empty = true; p->CombatStop(true); p->SetPhaseMask(DreamPhase, true); }
    else { s.empty = false; p->SetPhaseMask(s.before, true); }
}
void UpdateRuins(Player* p, State& s)
{
    static constexpr Place spots[] = { { 1, 3547.9f, -5174.6f, 81.0f, 3.95f }, { 1, 3542.6f, -5174.9f, 81.0f, 5.5f }, { 1, 3541.9f, -5180.2f, 81.0f, 0.6f } };
    static constexpr uint32 who[] = { MirvedaRuins, ValannaRuins, NemethRuins };
    for (uint32 i = 0; i < 3; ++i)
    {
        uint32 const slot = SlotRuinMirveda + i; Creature* c = Find(p, s.cast[slot]);
        if (!c) s.cast[slot].Clear();
        if (Meets(p) && p->IsAlive() && Near(p, TheRuins, SeeFar, SeeHigh)) { if (!c) if ((c = Call(p, who[i], spots[i].x, spots[i].y, spots[i].z, spots[i].o))) { s.cast[slot] = c->GetGUID(); if (i) c->SetSheath(SHEATH_STATE_UNARMED); } }
        else if (c && !(p->IsAlive() && p->GetMapId() == 1 && p->GetDistance2d(c) < AwayFrom + 10.0f)) Remove(p, s.cast[slot]);
    }
}
// their places at Valormok empty behind his back
void UpdateCamp(Player* p, State& s)
{
    if (!Meets(p)) s.left.erase(FallOfEldarath);
    else if (!s.left.count(FallOfEldarath)) { Creature* c = Spawned(p, SpawnMirvedaValormok); if (s.fresh || !c || p->GetDistance(c) > AwayFrom) s.left.insert(FallOfEldarath); }
    if (!Taken(p, HighGround)) s.left.erase(HighGround);
    for (uint32 g : { uint32(SpawnValannaValormok), uint32(SpawnMirvedaValormok), uint32(SpawnNemethValormok), uint32(SpawnBraelynJaedenar), uint32(SpawnElosaiWretched) })
        if (Creature* c = Spawned(p, g)) if (p->IsWithinDist(c, 120.0f) && p->HaveAtClient(c) != p->CanSeeOrDetect(c, false, true)) p->UpdateVisibilityOf(c);
}

// ---- 74: the council
uint32 Which(State const& s) { return s.second ? SecondCouncil : TheCouncil; }
void Return(Player* p, State& s, bool heard)
{
    for (uint32 i = SlotSeats; i < SlotCount; ++i) Remove(p, s.cast[i]);
    TakeLight(p, s); s.council = false; s.scene = nullptr; s.after = nullptr;
    p->SetPhaseMask(s.outside, true); Remember(p, KeptDream, 0);
    if (heard && Open(p, Which(s))) p->KilledMonsterCredit(s.second ? CreditSecond : CreditCouncil);
}
void CouncilEnds(Player* p, State& s)
{
    // the same way as they came: she raises her hands, the light takes him, and he stands in her hall again
    if (Creature* c = Find(p, s.cast[Amb])) { c->SetFacingToObject(p); c->HandleEmoteCommand(EMOTE_ONESHOT_SPELL_CAST); }
    p->CastSpell(p, TeleportFlash, true);
    p->m_Events.AddEventAtOffset([p]
    {
        State& t = Of(p);
        if (!p->IsInWorld() || !t.council || p->IsBeingTeleported()) return;
        Return(p, t, true); t.arrives = 1500;
        p->TeleportTo(Hall.map, Hall.x, Hall.y, Hall.z, Hall.o);
    }, 1200ms);
}
void CouncilBegins(Player* p, State& s)
{
    s.outside = std::max<uint32>(1, p->GetPhaseMask() & ~DreamPhase); s.council = true; s.second = Open(p, SecondCouncil); s.seats = 0; s.arrives = 1500; Remember(p, KeptDream, 2);
    p->Dismount(); p->CombatStop(true);
    p->SetPhaseMask(DreamPhase, true);
    p->TeleportTo(Seat.map, Seat.x, Seat.y, Seat.z, Seat.o);
}
void UpdateCouncil(Player* p, State& s)
{
    if (!s.council) return;
    if (!Taken(p, Which(s)) || !p->IsAlive()) { bool const there = Near(p, Seat, 60.0f, 60.0f); Return(p, s, false); if (there && p->IsAlive()) p->TeleportTo(Hall.map, Hall.x, Hall.y, Hall.z, Hall.o); return; }
    if (p->GetPhaseMask() != DreamPhase) p->SetPhaseMask(DreamPhase, true);
    if (!Near(p, Seat, 60.0f, 60.0f)) return;       // still on the way
    if (s.seats && !Near(p, Middle, 17.0f, 7.0f)) { p->NearTeleportTo(Seat.x, Seat.y, Seat.z, Seat.o); return; }      // nobody leaves the tower before the end
    if (!s.seats)
    {
        s.seats = 1;
        for (uint32 i = 0; i < std::size(Chairs); ++i)
            if (s.second && Chairs[i].entry == CouncilBraelyn) continue;
            else if (Creature* c = Call(p, Chairs[i].entry, Chairs[i].at.x, Chairs[i].at.y, Chairs[i].at.z, Chairs[i].at.o)) { s.cast[SlotSeats + i] = c->GetGUID(); c->SetSheath(SHEATH_STATE_UNARMED); }
        if (s.second) Begin(s, Council2, CouncilEnds); else Begin(s, Council, CouncilEnds);
    }
}

// ---- the two who went their own way
bool BraelynGone(Player* p) { return Done(p, TheCouncil); }
bool ElosaiSeen(Player* p) { return Done(p, 9434); }
void UpdateStrays(Player* p, State& s)
{
    // Blizzard's Braelyn leaves Sun Rock Retreat for whoever has seen her walk out of the council and has nothing more to do with her
    if (p->GetMapId() == 1 && BraelynGone(p) && p->IsWithinDist2d(949.2f, 1002.2f, 200.0f))
        if (Creature* c = Spawned(p, 29251); c && p->HaveAtClient(c)) { uint32 const d = p->GetQuestDialogStatus(c); if (d == DIALOG_STATUS_NONE || d == DIALOG_STATUS_UNAVAILABLE) c->DestroyForPlayer(p); }
    if (p->GetMapId() != 1 || !ElosaiSeen(p)) return;
    Creature* c = Spawned(p, SpawnElosaiWretched);
    if (!c || !p->HaveAtClient(c) || c->IsInCombat() || p->GetDistance(c) > 22.0f) return;
    if (s.mumble > Tick) { s.mumble -= Tick; return; }
    Tell(p, c, 0, Says, Mumbles[s.line++ % std::size(Mumbles)]); s.mumble = urand(9000, 15000);
}

void Clear(Player* p, State& s)
{
    if (s.council) Return(p, s, false);
    if (s.empty) { s.empty = false; p->SetPhaseMask(s.before, true); }
    for (ObjectGuid& g : s.cast) Remove(p, g);
    s.scene = nullptr; s.after = nullptr; s.ridge = false; s.home = false; s.fresh = true;
}
class cots_azshara_player : public PlayerScript
{
public:
    cots_azshara_player() : PlayerScript("cots_azshara_player", { PLAYERHOOK_ON_UPDATE, PLAYERHOOK_ON_BEFORE_LOGOUT, PLAYERHOOK_ON_BEFORE_TELEPORT, PLAYERHOOK_ON_LOGIN }) { }
    void OnPlayerLogin(Player* p) override
    {
        // he left the game in the middle of the council, or of the memory: back to where he came from
        uint32 const k = p->GetTeamId(true) == TEAM_HORDE ? Remembered(p, KeptDream) : 0;
        if (!k || k == 3) return;      // 3: the feast in Dire Maul (cots_eldrethalas.cpp)
        p->m_Events.AddEventAtOffset([p, k]
        {
            Remember(p, KeptDream, 0);
            Place const& to = k == 2 ? Hall : TheRuins;
            if (p->IsInWorld() && p->GetMapId() == 1) p->TeleportTo(to.map, to.x, to.y, to.z, to.o);
        }, 1500ms);
    }
    void OnPlayerUpdate(Player* p, uint32 diff) override
    {
        if (!p->IsInWorld() || p->GetTeamId(true) != TEAM_HORDE || p->IsBeingTeleported()) return;
        State& s = Of(p);
        if ((s.timer += diff) < Tick) return;
        s.timer = std::min<uint32>(s.timer - Tick, Tick);
        if (Dreaming(p)) return;
        if (s.arrives) { s.arrives = s.arrives > Tick ? s.arrives - Tick : 0; if (!s.arrives) p->CastSpell(p, TeleportFlash, true); }      // the light that he steps out of
        UpdateCouncil(p, s);
        if (!s.council) { UpdateAvenues(p, s); UpdateWalk(p, s); UpdateRuins(p, s); UpdateCamp(p, s); UpdateStrays(p, s); }
        RunScene(p, s);
        s.fresh = false;
    }
    void OnPlayerBeforeLogout(Player* p) override { Clear(p, Of(p)); }
    bool OnPlayerBeforeTeleport(Player* p, uint32 map, float x, float y, float, float, uint32, Unit*) override
    {
        State& s = Of(p);
        if (Dreaming(p) || (s.council && map == Seat.map && std::hypot(x - Seat.x, y - Seat.y) < 2.0f)) return true;
        if (p->GetMapId() != map || p->GetDistance2d(x, y) > 120.0f) Clear(p, s);      // a short step (a blink, a door) ends nothing
        return true;
    }
};
// The ambassador in Grommash Hold takes him to the council.
class cots_azshara_all : public AllCreatureScript
{
public:
    cots_azshara_all() : AllCreatureScript("cots_azshara_all") { }
    static bool Waits(Player* p) { return (Open(p, TheCouncil) && !Count(p, TheCouncil, CreditCouncil)) || (Open(p, SecondCouncil) && !Count(p, SecondCouncil, CreditSecond)); }
    bool CanCreatureGossipHello(Player* p, Creature* c) override
    {
        if (c->GetEntry() != DawnsingerStock || !Waits(p) || Of(p).council) return false;
        ClearGossipMenuFor(p);
        AddGossipItemFor(p, GOSSIP_ICON_CHAT, "I am ready.", GOSSIP_SENDER_MAIN, 9700074);
        if (c->IsQuestGiver()) p->PrepareQuestMenu(c->GetGUID());
        SendGossipMenuFor(p, TextCouncilReady, c);
        return true;
    }
    bool CanCreatureGossipSelect(Player* p, Creature* c, uint32, uint32 action) override
    {
        if (c->GetEntry() != DawnsingerStock || action != 9700074) return false;
        CloseGossipMenuFor(p);
        State& s = Of(p);
        if (!Waits(p) || s.council || s.scene || p->IsInCombat()) return true;
        c->SetFacingToObject(p); c->HandleEmoteCommand(EMOTE_ONESHOT_SPELL_CAST); p->CastSpell(p, TeleportFlash, true);
        p->m_Events.AddEventAtOffset([p] { if (p->IsInWorld() && p->IsAlive() && Waits(p) && !p->IsBeingTeleported() && p->GetMapId() == 1 && !Of(p).council) CouncilBegins(p, Of(p)); }, 1200ms);
        return true;
    }
};
// Braelyn among the warlocks of Jaedenar, Elosai at the lake in Winterspring. For whoever can't see them they aren't there.
struct Stray : public ScriptedAI
{
    Stray(Creature* c) : ScriptedAI(c) { if (c->GetEntry() == ElosaiWretched) me->SetReactState(REACT_DEFENSIVE); }
    uint32 fire = 0;
    bool CanBeSeen(Player const* p) override { return SeenAzshara(p, me->GetEntry()); }
    bool CanAIAttack(Unit const* u) const override { Player const* p = u ? u->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr; return !p || SeenAzshara(p, me->GetEntry()); }
    void Reset() override { fire = 500; }
    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim()) return;
        fire = fire > diff ? fire - diff : 0;
        if (me->HasUnitState(UNIT_STATE_CASTING)) return;
        if (me->GetEntry() == BraelynJaedenar && !fire) { DoCastVictim(9053); fire = 4200; return; }
        DoMeleeAttackIfReady();
    }
};
class cots_stray : public CreatureScript { public: cots_stray() : CreatureScript("cots_stray") { } CreatureAI* GetAI(Creature* c) const override { return new Stray(c); } };
}

bool Cots::SeenAzshara(Player const* seer, uint32 entry)
{
    Player* p = const_cast<Player*>(seer);
    bool const camp = entry >= ValannaValormok && entry <= NemethValormok, stray = entry == BraelynJaedenar || entry == ElosaiWretched;
    if (!camp && !stray) return true;
    if (p->IsGameMaster()) return true;
    if (p->GetTeamId(true) != TEAM_HORDE) return camp;
    if (entry == BraelynJaedenar) return BraelynGone(p);
    if (entry == ElosaiWretched) return ElosaiSeen(p);
    State& s = Of(p);
    return !s.left.count(FallOfEldarath) && (entry == NemethValormok || !s.left.count(HighGround));
}
bool Cots::ClickAzshara(Player* p, Creature* c)
{
    if (c->GetEntry() != MirvedaRuins || !Open(p, FallOfEldarath)) return false;
    ClearGossipMenuFor(p);
    AddGossipItemFor(p, GOSSIP_ICON_CHAT, "<Speak the words.>", GOSSIP_SENDER_MAIN, 9700069);
    SendGossipMenuFor(p, TextWordsReady, c);
    return true;
}
void Cots::HideThree(Player* p) { State& s = Of(p); for (uint32 i = SlotRuinMirveda; i <= SlotRuinNemeth; ++i) Remove(p, s.cast[i]); }
void Cots::AfterTheDream(Player* p)
{
    State& s = Of(p); s.scene = nullptr; s.after = nullptr;
    UpdateRuins(p, s); Begin(s, WhoWasThat);
}
// The black of the way out of Acherus: a spell of Blizzard's that also teaches Death Knights something. Only its other two effects are used
void Cots::Black(Player* p, bool on)
{
    constexpr uint32 Transition = 58351;
    if (!on) { p->RemoveAurasDueToSpell(Transition); return; }
    if (SpellInfo const* i = sSpellMgr->GetSpellInfo(Transition)) p->AddAura(i, 6, p);
}
void AddSC_cots_azshara() { new cots_azshara_player(); new cots_azshara_all(); new cots_stray(); }
