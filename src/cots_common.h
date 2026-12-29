// What both acts share: what a character keeps, where a quest stands, and people for one player only.
#pragma once
#include "cots_helper.h"
#include "Chat.h"
#include "DBCStores.h"
#include "DatabaseEnv.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "World.h"
#include "WorldSession.h"
#include <array>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <string>

namespace Cots
{
constexpr char const* Source = "children-of-the-sun";
// what a character keeps (character_settings). New ones go to the end: the old ones stay where they are, because characters have them saved.
enum Kept : uint32 { KeptFound, KeptBuried, KeptTravelers, KeptScenes, KeptForestSong, KeptMarsh, KeptCaptives, KeptScouts, KeptDream, KeptTracks, KeptCount };
struct Memory : DataMap::Base { bool read = false; std::array<uint32, KeptCount> kept{}; };
inline uint32 Remembered(Player* p, uint32 i)
{
    if (sWorld->getBoolConfig(CONFIG_PLAYER_SETTINGS_ENABLED)) return p->GetPlayerSetting(Source, i).value;
    Memory& s = *p->CustomData.GetDefault<Memory>("children_memory");
    if (!s.read)
    {
        s.read = true;
        if (QueryResult r = CharacterDatabase.Query("SELECT data FROM character_settings WHERE guid = {} AND source = '{}'", p->GetGUID().GetCounter(), Source))
        {
            std::string const all = r->Fetch()[0].Get<std::string>(); char const* t = all.c_str(); char* end = nullptr;
            for (uint32& v : s.kept) { v = uint32(std::strtoul(t, &end, 10)); if (end == t) { v = 0; break; } t = end; }
        }
    }
    return s.kept[i];
}
inline void Remember(Player* p, uint32 i, uint32 v)
{
    if (Remembered(p, i) == v) return;
    if (sWorld->getBoolConfig(CONFIG_PLAYER_SETTINGS_ENABLED)) { p->UpdatePlayerSetting(Source, i, v); return; }      // saved together with his quests
    Memory& s = *p->CustomData.GetDefault<Memory>("children_memory");
    s.kept[i] = v; std::string all;
    for (uint32 x : s.kept) all += std::to_string(x) + ' ';
    CharacterDatabase.Execute("REPLACE INTO character_settings (guid, source, data) VALUES ({}, '{}', '{}')", p->GetGUID().GetCounter(), Source, all);
}

// ---- where a quest stands
inline bool Done(Player* p, uint32 q) { return p->GetQuestRewardStatus(q); }
inline bool Open(Player* p, uint32 q) { return p->GetQuestStatus(q) == QUEST_STATUS_INCOMPLETE; }
inline bool Ready(Player* p, uint32 q) { return !Done(p, q) && p->GetQuestStatus(q) == QUEST_STATUS_COMPLETE; }
inline bool Taken(Player* p, uint32 q) { return Open(p, q) || Ready(p, q); }
inline bool Begun(Player* p, uint32 q) { return Taken(p, q) || Done(p, q); }
inline bool Near(Player const* p, Place const& a, float r, float high = 12.0f) { return p->GetMapId() == a.map && p->GetDistance2d(a.x, a.y) <= r && std::abs(p->GetPositionZ() - a.z) < high; }

// ---- people for one player
inline Creature* Find(Player* p, ObjectGuid const& g) { return g && p->IsInWorld() ? ObjectAccessor::GetCreature(*p, g) : nullptr; }
inline void Remove(Player* p, ObjectGuid& g) { if (Creature* c = Find(p, g)) c->DespawnOrUnsummon(); g.Clear(); }
inline float Floor(Player* p, float x, float y, float z) { float const g = p->GetMap()->GetHeight(p->GetPhaseMask(), x, y, z + 2.0f, true, 5.0f); return std::isfinite(g) && std::abs(g - z) < 1.5f ? g : z; }
inline Creature* Call(Player* p, uint32 entry, float x, float y, float z, float o)
{
    Creature* c = p->SummonCreature(entry, x, y, Floor(p, x, y, z), o, TEMPSUMMON_MANUAL_DESPAWN, 0, nullptr, true);
    if (c) c->SetImmuneToNPC(true);      // no part of whatever fight happens around him
    return c;
}
inline Creature* Spawned(Player* p, uint32 spawn)
{
    auto const b = p->GetMap()->GetCreatureBySpawnIdStore().equal_range(spawn);
    for (auto i = b.first; i != b.second; ++i) if (i->second->IsAlive()) return i->second;
    return nullptr;
}
inline void Walk(Creature* c, float x, float y, float z, float o, bool run = false) { c->SetWalk(!run); c->GetMotionMaster()->Clear(); c->GetMotionMaster()->MovePoint(0, x, y, z, run ? FORCED_MOVEMENT_RUN : FORCED_MOVEMENT_WALK, 0.0f, o, true, true); }
// Heard by this player alone, however far away the speaker stands.
inline void Tell(Player* p, Creature* c, uint32 emote, bool action, std::string const& text)
{
    WorldPacket data;
    ChatHandler::BuildChatPacket(data, action ? CHAT_MSG_MONSTER_EMOTE : CHAT_MSG_MONSTER_SAY, LANG_UNIVERSAL, c, p, text);
    p->SendDirectMessage(&data);
    if (emote && c->getStandState() == UNIT_STAND_STATE_STAND && !c->GetVictim()) c->HandleEmoteCommand(emote);
}
// Something the player sees for himself, written across the middle of the screen.
inline void Show(Player* p, char const* text) { p->GetSession()->SendAreaTriggerMessage("{}", text); }
inline bool Hates(uint32 mine, uint32 his)
{
    FactionTemplateEntry const* a = sFactionTemplateStore.LookupEntry(mine); FactionTemplateEntry const* b = sFactionTemplateStore.LookupEntry(his);
    return a && b && (a->IsHostileTo(*b) || b->IsHostileTo(*a));
}
// Two creatures may only fight each other if at least one of them counts the other among his enemies. Ours wear Silvermoon's
// colours; where those are not enough against this enemy and against those whom we call ourselves (14), those of the guards of
// the Undercity or of Orgrimmar.
inline void Against(Creature* c, uint32 foe)
{
    uint32 const own = c->GetCreatureTemplate()->faction;
    for (uint32 f : { own, 1604u, 71u, 85u }) if (Hates(f, foe) && Hates(f, 14)) { c->SetFaction(f); return; }
    for (uint32 f : { own, 1604u, 71u, 85u }) if (Hates(f, foe)) { c->SetFaction(f); return; }
}
// ---- how people carry themselves while they talk
inline bool MayTurn(Creature* c) { return c && c->IsAlive() && !c->GetVictim() && !c->isMoving() && c->getStandState() == UNIT_STAND_STATE_STAND && !c->HasUnitState(UNIT_STATE_CASTING) && !c->GetUInt32Value(UNIT_CHANNEL_SPELL); }
// somebody of Blizzard's who is taking part in a scene of ours: he makes no gestures of his own meanwhile
struct Stage : DataMap::Base { bool on = false; };
inline bool Engaged(Creature* c) { Stage const* s = c->CustomData.Get<Stage>("children_stage"); return s && s->on; }
inline void Engage(Creature* c, bool on) { c->CustomData.GetDefault<Stage>("children_stage")->on = on; }
struct Facing : DataMap::Base { Position home; bool away = false; uint32 turn = 0; };
// He turns to somebody, and back to where he was looking once nobody has spoken to him for a while.
inline void TurnTo(Creature* c, WorldObject const* to, uint32 back = 9000)
{
    if (!to || c == to || !MayTurn(c)) return;
    Facing& f = *c->CustomData.GetDefault<Facing>("children_facing");
    if (!f.away || c->GetExactDist2d(&f.home) > 0.5f) { f.home = c->GetPosition(); f.away = true; }
    uint32 const n = ++f.turn;
    if (!c->HasInArc(0.35f, to)) c->SetFacingToObject(const_cast<WorldObject*>(to));
    c->m_Events.AddEventAtOffset([c, n]
    {
        Facing& g = *c->CustomData.GetDefault<Facing>("children_facing");
        if (g.turn != n) return;
        g.away = false; if (MayTurn(c) && c->GetExactDist2d(&g.home) < 0.5f) c->SetFacingTo(g.home.GetOrientation());
    }, Milliseconds(back));
}
// The gesture that goes with a sentence, if none was chosen for it.
inline uint32 Gesture(uint32 emote, bool action, std::string const& t)
{
    if (emote || action || t.empty()) return emote;
    std::size_t const e = t.find_last_not_of("\"'. ");
    if (e != std::string::npos && t[e] == '?') return EMOTE_ONESHOT_QUESTION;
    if (e != std::string::npos && t[e] == '!') return EMOTE_ONESHOT_EXCLAMATION;
    if (!t.compare(0, 3, "No.") || !t.compare(0, 3, "No,") || !t.compare(0, 7, "Nobody ")) return EMOTE_ONESHOT_NO;
    if (!t.compare(0, 3, "Yes") || !t.compare(0, 5, "Good.") || !t.compare(0, 6, "I know")) return EMOTE_ONESHOT_YES;
    return EMOTE_ONESHOT_TALK;
}
// Whom line i is spoken to: whoever spoke last before it, or, at the beginning, whoever answers. -1: he is alone.
template <class L, class W> int Partner(L const& l, std::size_t n, std::size_t i, W who)
{
    for (std::size_t k = i; k-- > 0;) if (!l[k].action && who(l[k]) != who(l[i])) return int(k);
    for (std::size_t k = i + 1; k < n; ++k) if (!l[k].action && who(l[k]) != who(l[i])) return int(k);
    return -1;
}
// a text with his name or his class in it
inline std::string ForPlayer(Player* p, std::string t)
{
    static char const* const classes[] = { "friend", "warrior", "paladin", "hunter", "rogue", "priest", "death knight", "shaman", "mage", "warlock", "friend", "druid" };
    for (std::size_t i; (i = t.find("$c")) != std::string::npos;) t.replace(i, 2, classes[p->getClass() < std::size(classes) ? p->getClass() : 0]);
    for (std::size_t i; (i = t.find("$N")) != std::string::npos;) t.replace(i, 2, p->GetName());
    return t;
}
// another shape for a while; never kept beyond this visit
inline void Wear(Player* p, uint32 display) { if (!p->IsMounted() && p->GetShapeshiftForm() == FORM_NONE && p->GetDisplayId() != display) p->SetDisplayId(display); }
}
