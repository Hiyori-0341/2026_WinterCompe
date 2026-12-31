#pragma once
#include <optional>

#include "BuildData.h"
#include "QuestData.h"
#include "Inventory.h"
#include "InventoryItem.h"

struct RunResult;

// ƒV[ƒ“‚ğØ‚è‘Ö‚¦‚Ä‚à•Û‚·‚éƒQ[ƒ€î•ñ
class GameSession
{
public:
    void Reset();

    BuildID GetSelectedBuild() const;

    bool SelectBuild(BuildID id);

    bool AcceptQuest(QuestID id);

    const QuestProgress& GetQuestProgress() const;

    std::optional<QuestID> GetActiveQuestID() const;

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

private:
    BuildID m_selectedBuild = BuildID::Standard;
	QuestProgress m_quest;

    Inventory m_townInventory;

    // “¯‚¶’TõŒ‹‰Ê‚ğŒJ‚è•Ô‚µ”½‰f‚µ‚È‚¢‚½‚ß‚Ìó‘Ô
    bool m_runInProgress = false;

    Inventory m_warehouse{ 1000 };
};