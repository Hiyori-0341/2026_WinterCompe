#pragma once
#include "RandomQuest.h"
#include "Inventory.h"

class QuestBook
{
public:
    void Clear();
    bool Add(QuestInstance quest);
    const std::vector<QuestInstance>& GetQuests() const;
    const QuestInstance* Find(QuestInstanceID id) const;
    bool Accept(QuestInstanceID id, const Inventory& bag);
    std::vector<QuestInstanceID> GetActiveQuestIDs() const;
    void ApplyRunRecord(const QuestRunRecord& record, const Inventory& bag);
    void RefreshDeliveries(const Inventory& bag);
    QuestReportResult Report(QuestInstanceID id, Inventory& bag,
        Inventory& warehouse, std::int64_t& money);
    bool ReplaceUnaccepted(
        QuestInstanceID oldID,
        QuestInstance replacement);
    const std::vector<QuestInstance>& GetHistory() const;
    void ArchiveReported();
private:
    friend class SaveSystem;
    bool HasQuestID(QuestInstanceID id) const;
    static constexpr int MAX_ACTIVE_QUESTS = 3;
    QuestInstance* FindMutable(QuestInstanceID id);
    std::vector<QuestInstance> m_quests;
    std::vector<QuestInstance> m_history;
};