// Children of the Sun: life in the settlements. People at work, the three in the Drag who can't keep their voices down, those who greet
// the player after Deatholme, and the two beside the Dead Scar at the very end.
#include "cots_azshara.h"
#include "cots_common.h"
#include "CellImpl.h"
#include "GameTime.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "Item.h"
#include "ScriptMgr.h"
#include <map>
#include <unordered_map>

namespace
{
using namespace Cots;
constexpr uint32 Tick = 500;
struct State : DataMap::Base
{
    uint32 timer = 0, now = 0, slow = 0;
    uint32 drag = 3000; std::array<uint32, 3> said{};
    uint32 quiet = 3000, bows = 0, line = urand(0, 5); std::map<ObjectGuid, uint32> greeted;
    ObjectGuid mirveda, valanna, blade; bool thanked = false, fresh = true; uint32 words = 0, step = 0;
};
State& Of(Player* p) { return *p->CustomData.GetDefault<State>("children_life"); }

struct Around
{
    Player* p; float range; WorldObject const* i_focus = p;
    bool operator()(Creature* c) const { return c->IsAlive() && p->IsWithinDist(c, range, false) && c->IsVisible() && !c->IsPet() && !c->IsInCombat() && p->InSamePhase(c) && p->HaveAtClient(c); }
};
std::list<Creature*> People(Player* p, float range)
{
    std::list<Creature*> l; Around check{ p, range };
    Acore::CreatureListSearcher<Around> search(p, l, check); Cell::VisitObjects(p, search, range);
    return l;
}

// ---- 9: the three in the Drag. They are heard from the street below, one at a time, until he has found them
constexpr char const* Loudly[3][5] = {
    { "They call this a street! In Silvermoon we'd call it a quarry!", "Look at that one! He's wearing a bone in his nose!", "Does nobody in this city own a comb?", "I asked for a chair. They brought me half a boar!", "Savages! Charming, of course, but savages!" },
    { "Do you know who my uncle is?", "My uncle would have this whole street torn down by noon!", "You there, with the tusks! Is this the meat, or is it the plate?", "My uncle has a hawkstrider with better manners than you!", "I'm going to tell my uncle about this!" },
    { "Another one! This can't be as bad as the last!", "It was worse!", "Who brews this? I want his name!", "Is there any wine? Does anybody here know what wine is?", "Eight! That was the eighth, and I still can't feel anything!" } };
void UpdateDrag(Player* p, State& s)
{
    if (!Open(p, HighestEsteem) || p->GetMapId() != 1 || p->IsInFlight()) return;
    if (s.drag > Tick) { s.drag -= Tick; return; }
    static constexpr Place at[] = { { 1, 1778.2f, -4481.6f, 45.6f, 0 }, { 1, 1929.7f, -4512.1f, 29.3f, 0 }, { 1, 1908.2f, -4454.8f, 53.4f, 0 } };
    uint32 const found = Remembered(p, KeptTravelers); int best = -1; float far = 95.0f;
    for (int i = 0; i < 3; ++i) if (float const d = p->GetDistance2d(at[i].x, at[i].y); !(found & (1u << i)) && d < far) { far = d; best = i; }
    s.drag = 2000;
    if (best < 0) return;
    Creature* c = p->FindNearestCreature(TravelerFirst + uint32(best), 110.0f, true);
    if (!c || c->isMoving()) return;
    char const* t = Loudly[best][s.said[best]++ % 5];
    if (far < 12.0f) TurnTo(c, p);
    WorldPacket data; ChatHandler::BuildChatPacket(data, far > 30.0f ? CHAT_MSG_MONSTER_YELL : CHAT_MSG_MONSTER_SAY, LANG_UNIVERSAL, c, p, t); p->SendDirectMessage(&data);
    c->HandleEmoteCommand(Gesture(0, false, t));
    s.drag = urand(8000, 12000);
}

// ---- after Deatholme: Tranquillien, and the streets of Silvermoon
struct Greets { uint32 entry, emote; char const* text; };
constexpr Greets Tranquillien[] = {
    { 16252, EMOTE_ONESHOT_SALUTE, "The traitor is dead. Tranquillien salutes you, $N." }, { 16289, EMOTE_ONESHOT_QUESTION, "Is it confirmed? Dar'Khan is dead? Then Silvermoon must be told at once!" },
    { 16231, EMOTE_ONESHOT_LAUGH, "I hear that he died badly. How delightful!" }, { 16251, EMOTE_ONESHOT_YES, "We watched that tower for months. You walked in and finished it." },
    { 16200, EMOTE_ONESHOT_SALUTE, "Three went in. Three came out. Clean work." }, { 16213, EMOTE_ONESHOT_CHEER, "The traitor is dead, and Quel'Thalas stands! Well fought, $N!" },
    { 16199, EMOTE_ONESHOT_BOW, "The finest magisters of the realm could not break that tower. You have my respect, $N." }, { 16205, EMOTE_ONESHOT_BOW, "The Sunwell has been avenged, $N. The magisters of Silvermoon are in your debt." },
    { 16197, EMOTE_ONESHOT_EXCLAMATION, "Dar'Khan is dead! Let the criers carry it through all of Quel'Thalas!" }, { 16198, EMOTE_ONESHOT_QUESTION, "His remains may still be of use to science. You did leave some, I trust?" },
    { 16542, EMOTE_ONESHOT_BOW, "The finest room in Tranquillien is yours tonight, $N!" }, { 16253, EMOTE_ONESHOT_EXCLAMATION, "A feast for the whole town! Do not ask what it is." }, { 16528, EMOTE_ONESHOT_CHEER, "Make way for $N! Make way for the slayer of Dar'Khan!" } };
constexpr char const* ToElves[] = { "Bal'a dash, $N! The south is ours again!", "Behold the slayer of Dar'Khan Drathir!", "You have avenged the Sunwell, $N. Quel'Thalas does not forget.", "They will speak your name in the Court of the Sun tonight, $N.", "The magisters have been debating since sunrise how you accomplished it, $N!", "House and title count for little beside a deed like yours, $N." };
constexpr char const* ToOthers[] = { "There goes the one who killed the traitor! Remember that face.", "Walk these streets as our equal, $N. Few outsiders ever earn that right.", "So the Horde has champions after all. Silvermoon takes note, $N.", "An outsider succeeded where our own captains hesitated. Remarkable!", "Dar'Khan fell by your hand, $N? Then this city owes you a great deal.", "Welcome to Silvermoon, $N! The entire court speaks of you." };
bool WarchiefKnows(Player* p) { return Done(p, WarchiefElf) || Done(p, WarchiefOthers); }
void UpdateGreetings(Player* p, State& s)
{
    if (p->GetMapId() != 530 || p->IsInCombat() || p->IsInFlight() || !p->IsAlive()) return;
    s.quiet = s.quiet > Tick ? s.quiet - Tick : 0; s.bows = s.bows > Tick ? s.bows - Tick : 0;
    bool const known = WarchiefKnows(p), town = !known && Done(p, TraitorsTower) && p->GetDistance2d(7560.0f, -6840.0f) < 150.0f, city = Done(p, 9167) && p->GetZoneId() == 3487;
    if ((!town && !city) || (s.quiet && s.bows)) return;
    auto lately = [&s, known](Creature* c) { auto const i = s.greeted.find(c->GetGUID()); return i != s.greeted.end() && s.now - i->second < (known ? 2400000u : 900000u); };
    std::list<Creature*> l = People(p, town ? 30.0f : 14.0f);
    l.sort([p](Creature* a, Creature* b) { return p->GetDistance(a) < p->GetDistance(b); });
    for (Creature* c : l)
    {
        uint32 const e = c->GetEntry(); bool const guard = e == 16222 || e == 20672 || e == 16541; Greets const* mine = nullptr;
        for (Greets const& g : Tranquillien) if (town && g.entry == e) mine = &g;
        bool const folk = city && (e == 18799 || e == 17845 || e == 18336 || e == 18147 || e == 17769);
        if ((!guard && !mine && !folk) || lately(c) || !c->IsWithinLOSInMap(p)) continue;
        if (guard) { if (s.bows || p->GetDistance(c) > 11.0f) continue; s.greeted[c->GetGUID()] = s.now; s.bows = known ? 8000 : 2500; TurnTo(c, p, 5000); c->HandleEmoteCommand(EMOTE_ONESHOT_SALUTE); return; }
        if (s.quiet) continue;
        if (folk && p->GetDistance(c) > 11.0f) continue;
        s.greeted[c->GetGUID()] = s.now; TurnTo(c, p, 6000);
        if (mine)
        {
            Tell(p, c, mine->emote, false, ForPlayer(p, mine->text)); s.quiet = 6500; uint32 n = 0;
            for (Creature* o : l)      // the others clap or cheer, one after the other
            {
                if (o == c || n >= 4 || !MayTurn(o)) continue;
                bool his = o->GetEntry() == 16541; for (Greets const& g : Tranquillien) his |= g.entry == o->GetEntry();
                if (!his) continue;
                TurnTo(o, p, 5000); uint32 const what = n % 2 ? EMOTE_ONESHOT_CHEER : EMOTE_ONESHOT_APPLAUD;
                o->m_Events.AddEventAtOffset([o, what] { if (MayTurn(o)) o->HandleEmoteCommand(what); }, Milliseconds(700 + 450 * n)); ++n;
            }
        }
        else
        {
            std::string const t = e == 18147 ? "The Farstriders salute you, $N!" : e == 17769 ? "I would gladly serve beside you, $N." : p->getRace() == RACE_BLOODELF ? ToElves[s.line % std::size(ToElves)] : ToOthers[s.line % std::size(ToOthers)];
            ++s.line; Tell(p, c, t.find("hank you") != std::string::npos ? uint32(EMOTE_ONESHOT_BOW) : t[0] == 'B' || t[0] == 'W' ? uint32(EMOTE_ONESHOT_WAVE) : t[0] == 'L' ? uint32(EMOTE_ONESHOT_POINT) : Gesture(0, false, t), false, ForPlayer(p, t)); s.quiet = known ? 90000 : 14000;
        }
        return;
    }
}

// ---- small gestures of those who have a trade and nothing else to do. Not many, and none of those who move by an order of their own
enum Trade : uint8 { Smith, Crafts, Scholar, Watch, Sells, Cooks, Noble };
std::unordered_map<uint32, Trade> const Trades = {
    { 15400, Smith }, { 16273, Crafts }, { 16278, Crafts }, { 18277, Crafts }, { 16160, Crafts }, { 16161, Crafts }, { 16268, Crafts },
    { 15924, Scholar }, { 16210, Scholar }, { 15970, Scholar }, { 16199, Scholar }, { 16205, Scholar }, { 16239, Scholar }, { 16291, Scholar }, { 16240, Scholar }, { 16293, Scholar }, { 16480, Scholar }, { 9836, Scholar },
    { 9700102, Scholar }, { 9700123, Scholar }, { 9700201, Scholar }, { 9700212, Scholar },
    { 15399, Watch }, { 15939, Watch }, { 15921, Watch }, { 16220, Watch }, { 16462, Watch }, { 16203, Watch }, { 16201, Watch }, { 17094, Watch }, { 20406, Watch }, { 9700101, Watch }, { 9700113, Watch }, { 9700202, Watch }, { 9700203, Watch }, { 9700211, Watch }, { 9700213, Watch },
    { 16260, Sells }, { 16261, Sells }, { 16264, Sells }, { 16443, Sells }, { 16444, Sells }, { 18426, Sells }, { 17656, Sells }, { 16274, Sells }, { 16860, Sells }, { 16253, Cooks },
    { 16144, Noble }, { 17092, Noble }, { 16288, Noble }, { 17097, Noble }, { 17100, Noble }, { 17098, Noble }, { 17095, Noble }, { 4198, Noble }, { 7505, Noble } };
struct Work : DataMap::Base { uint32 next = 0; };
void UpdateTrades(Player* p)
{
    uint32 const now = uint32(GameTime::GetGameTimeMS().count());
    for (Creature* c : People(p, 45.0f))
    {
        auto const t = Trades.find(c->GetEntry());
        if (t == Trades.end() || Engaged(c) || !MayTurn(c) || p->GetTarget() == c->GetGUID()) continue;
        Work& w = *c->CustomData.GetDefault<Work>("children_trade");
        if (!w.next) { w.next = now + urand(1000, 12000); continue; }
        if (int32(now - w.next) < 0 || c->GetUInt32Value(UNIT_NPC_EMOTESTATE)) continue;
        w.next = now + urand(16000, 34000);
        auto keep = [c](uint32 state, uint32 ms) { c->SetUInt32Value(UNIT_NPC_EMOTESTATE, state); c->m_Events.AddEventAtOffset([c, state] { if (c->GetUInt32Value(UNIT_NPC_EMOTESTATE) == state) c->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0); }, Milliseconds(ms)); };
        auto one = [c](std::initializer_list<uint32> l) { c->HandleEmoteCommand(*(l.begin() + urand(0, uint32(l.size()) - 1))); };
        switch (t->second)
        {
            case Smith: keep(EMOTE_STATE_WORK_SHEATHED, 9000); break;
            case Crafts: keep(EMOTE_STATE_USE_STANDING_NO_SHEATHE, 7000); break;
            case Cooks: if (urand(0, 2)) keep(EMOTE_STATE_USE_STANDING_NO_SHEATHE, 7000); else one({ EMOTE_ONESHOT_EAT, EMOTE_ONESHOT_YES }); break;
            case Scholar: if (urand(0, 2)) one({ EMOTE_ONESHOT_TALK, EMOTE_ONESHOT_NO, EMOTE_ONESHOT_YES, EMOTE_ONESHOT_QUESTION }); else keep(EMOTE_STATE_USE_STANDING_NO_SHEATHE, 5000); break;
            case Watch: one({ EMOTE_ONESHOT_POINT, EMOTE_ONESHOT_YES, EMOTE_ONESHOT_SALUTE, EMOTE_ONESHOT_NO }); break;
            case Sells: one({ EMOTE_ONESHOT_WAVE, EMOTE_ONESHOT_TALK, EMOTE_ONESHOT_POINT, EMOTE_ONESHOT_BOW }); break;
            case Noble: one({ EMOTE_ONESHOT_TALK, EMOTE_ONESHOT_NO, EMOTE_ONESHOT_LAUGH, EMOTE_ONESHOT_QUESTION }); break;
        }
    }
}

// ---- 172: beside the Dead Scar
constexpr Place AtTheBlade{ 530, 8720.075f, -7148.375f, 35.288067f, 0.8164586f }, BehindHer{ 530, 8717.3f, -7149.3f, 36.6f, 0.65f }, TheBlade{ 530, 8721.4f, -7147.0f, 34.9f, 0.0f };
void UpdateScar(Player* p, State& s)
{
    bool const done = Done(p, OneBladeOfGrass), want = (Taken(p, OneBladeOfGrass) || (done && Begun(p, LeavingTheSanctum))) && p->IsAlive() && Near(p, AtTheBlade, 100.0f, 50.0f);
    Creature* m = Find(p, s.mirveda); Creature* v = Find(p, s.valanna);
    if (!want)
    {
        if (m && p->GetMapId() == 530 && p->GetDistance2d(m) < 45.0f) { }      // not before his eyes
        else { Remove(p, s.mirveda); Remove(p, s.valanna); if (GameObject* g = s.blade ? ObjectAccessor::GetGameObject(*p, s.blade) : nullptr) g->Delete(); s.blade.Clear(); }
    }
    else
    {
        if (!m) if ((m = Call(p, MirvedaScar, AtTheBlade.x, AtTheBlade.y, AtTheBlade.z, AtTheBlade.o))) { s.mirveda = m->GetGUID(); m->SetSheath(SHEATH_STATE_UNARMED); m->SetStandState(UNIT_STAND_STATE_KNEEL); }
        if (!v) if ((v = Call(p, ValannaScar, BehindHer.x, BehindHer.y, BehindHer.z, BehindHer.o))) { s.valanna = v->GetGUID(); v->SetSheath(SHEATH_STATE_UNARMED); }
        if (!s.blade || !ObjectAccessor::GetGameObject(*p, s.blade)) if (GameObject* g = p->SummonGameObject(BladeOfGrass, TheBlade.x, TheBlade.y, Floor(p, TheBlade.x, TheBlade.y, TheBlade.z), 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 3600, false)) s.blade = g->GetGUID();
    }
    if (done && !s.thanked && !s.fresh && v && m) { s.step = 1; s.words = 2500; }
    s.thanked = done;
    if (!s.step) return;
    if (s.words > Tick) { s.words -= Tick; return; }
    if (!v || !m) { s.step = 0; return; }
    if (s.step == 1) { TurnTo(v, m); Tell(p, v, EMOTE_ONESHOT_TALK, false, "You assured me that nothing would ever grow here."); s.words = 4500; s.step = 2; }
    else { Tell(p, m, 0, false, "I have never been so glad to be wrong."); s.step = 0; }
}

void Clear(Player* p, State& s)
{
    Remove(p, s.mirveda); Remove(p, s.valanna); if (p->IsInWorld()) if (GameObject* g = s.blade ? ObjectAccessor::GetGameObject(*p, s.blade) : nullptr) g->Delete();
    s.blade.Clear(); s.step = 0; s.fresh = true;
}
class cots_life_player : public PlayerScript
{
public:
    cots_life_player() : PlayerScript("cots_life_player", { PLAYERHOOK_ON_SEND_INITIAL_PACKETS_BEFORE_ADD_TO_MAP, PLAYERHOOK_ON_UPDATE, PLAYERHOOK_ON_BEFORE_LOGOUT, PLAYERHOOK_ON_BEFORE_TELEPORT }) { }
    // Before the release the staff was another item, one that the game knows no place on the back for. Whoever owns it gets the new one, with everything he has done to it.
    void OnPlayerSendInitialPacketsBeforeAddToMap(Player* p, WorldPacket&) override
    {
        if (p->IsInWorld()) return;
        constexpr uint32 Before = 21276, Now = 18122;
        if (Item* i = p->GetItemByEntry(Before)) if (sObjectMgr->GetItemTemplate(Now) && sObjectMgr->GetItemTemplate(Now)->ItemId == Now && !p->GetItemByEntry(Now))
        {
            i->SetEntry(Now); i->SetState(ITEM_CHANGED, p);
            if (i->IsEquipped()) p->SetVisibleItemSlot(i->GetSlot(), i);
        }
    }
    void OnPlayerUpdate(Player* p, uint32 diff) override
    {
        if (!p->IsInWorld() || p->IsBeingTeleported()) return;
        State& s = Of(p); s.now += diff;
        if ((s.timer += diff) < Tick) return;
        s.timer = std::min<uint32>(s.timer - Tick, Tick);
        if (++s.slow >= 4) { s.slow = 0; UpdateTrades(p); }
        if (p->GetTeamId(true) != TEAM_HORDE) return;
        UpdateDrag(p, s); UpdateGreetings(p, s); UpdateScar(p, s);
        s.fresh = false;
    }
    void OnPlayerBeforeLogout(Player* p) override { Clear(p, Of(p)); }
    bool OnPlayerBeforeTeleport(Player* p, uint32 map, float x, float y, float, float, uint32, Unit*) override { if (p->GetMapId() != map || p->GetDistance2d(x, y) > 120.0f) Clear(p, Of(p)); return true; }
};
}
void AddSC_cots_life() { new cots_life_player(); }
