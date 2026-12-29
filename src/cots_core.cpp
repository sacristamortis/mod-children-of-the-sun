// What the module needs from others: the shared core (mod-cornerstone), and mod-individual-progression.
// The core's table is looked up first, because a query on a table that does not exist ends the server.
//
// Experience: Individual Progression keeps the experience of quests in a table of its own and rebuilds it with its updates. So this module
// gives the experience of its quests itself, by the same rule.
#include "cots_experience.h"
#include "DatabaseEnv.h"
#include "Log.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include <algorithm>
namespace
{
constexpr uint32 Needed = 10100;      // Cornerstone 1.1.0
class cots_core_check final : public WorldScript
{
public:
    cots_core_check() : WorldScript("cots_core_check", { WORLDHOOK_ON_STARTUP }) { }
    void OnStartup() override
    {
        QueryResult there = WorldDatabase.Query("SELECT COUNT(*) FROM information_schema.TABLES WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME = 'campaign_core'");
        if (!there || !there->Fetch()[0].Get<uint64>()) { LOG_ERROR("module", "Children of the Sun needs mod-cornerstone, and it is not installed. Some of the objects will be missing."); return; }
        QueryResult r = WorldDatabase.Query("SELECT version, number FROM campaign_core");
        if (!r || r->Fetch()[1].Get<uint32>() < Needed) LOG_ERROR("module", "Children of the Sun needs mod-cornerstone 1.1.0 or newer, or some of its objects are missing. Installed: {}.", r ? r->Fetch()[0].Get<std::string>() : "none");
        else LOG_INFO("module", "Children of the Sun 1.1.0, on Cornerstone {}", r->Fetch()[0].Get<std::string>());
    }
};
class cots_experience final : public PlayerScript
{
public:
    cots_experience() : PlayerScript("cots_experience", { PLAYERHOOK_ON_QUEST_COMPUTE_EXP }) { }
    void OnPlayerQuestComputeXP(Player* p, Quest const* q, uint32& xp) override
    {
        if (!p || !q || !xp || q->GetQuestId() < Cots::Values[0].quest || q->GetQuestId() > std::end(Cots::Values)[-1].quest) return;
        auto const v = std::lower_bound(std::begin(Cots::Values), std::end(Cots::Values), q->GetQuestId(), [](Cots::Experience const& e, uint32 id) { return e.quest < id; });
        if (v == std::end(Cots::Values) || v->quest != q->GetQuestId()) return;
        if (uint32 const full = q->XPValue(q->GetQuestLevel() == -1 ? p->GetLevel() : uint8(q->GetQuestLevel()))) xp = uint32(double(xp) * v->value / full);     // what the server's rates and his level have made of it stays in force
    }
};
}
void AddSC_cots_core() { new cots_core_check(); new cots_experience(); }
