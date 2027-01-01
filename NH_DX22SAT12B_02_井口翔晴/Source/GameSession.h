#pragma once
#include <optional>
#include <array>

#include "BuildData.h"
#include "QuestData.h"
#include "QuestBook.h"
#include "Inventory.h"
#include "InventoryItem.h"

struct RunResult;

// ƒV[ƒ“‚ğØ‚è‘Ö‚¦‚Ä‚à•Û‚·‚éƒQ[ƒ€î•ñ
class GameSession
{
    friend class SuspendSystem;
public:
    void Reset();

    BuildID GetSelectedBuild() const;

    bool SelectBuild(BuildID id);
    bool IsBuildUnlocked(BuildID id) const;
    BuildUnlockResult UnlockBuild(BuildID id);
    std::vector<BuildID> GetUnlockedBuildIDs() const;

    void ApplyRunResult(const RunResult& result);

    const Inventory& GetTownInventory() const;

    // V‚µ‚¢’Tõ‚ÌŠJn‚ğŠm’è‚·‚é
    bool BeginRun();

    const Inventory& GetWarehouse() const;

    bool DepositItem(
        const InventoryItem& item,
        int count = 1);

    bool WithdrawItem(
        const InventoryItem& item,
        int count = 1);

    std::int64_t GetMoney() const;

    const QuestBook& GetQuestBook() const;

    bool AcceptQuest(QuestInstanceID id);

    QuestReportResult ReportQuest(QuestInstanceID id);

private:
    friend class SaveSystem;
    void RefreshUnacceptedQuests();
    void RefillQuestSlots();

    BuildID m_selectedBuild = BuildID::Standard;
    std::array<bool, static_cast<std::size_t>(BuildID::Count)> m_unlockedBuilds{};
    QuestBook m_questBook;

    QuestInstanceID m_nextQuestID = 1;

    std::mt19937 m_questRandom;

    Inventory m_townInventory;

    // “¯‚¶’TõŒ‹‰Ê‚ğŒJ‚è•Ô‚µ”½‰f‚µ‚È‚¢‚½‚ß‚Ìó‘Ô
    bool m_runInProgress = false;

    Inventory m_warehouse{ 1000 };

    std::int64_t m_money = 0;
};