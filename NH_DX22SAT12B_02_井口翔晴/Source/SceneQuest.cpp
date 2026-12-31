#include "SceneQuest.h"

#include <algorithm>
#include "InputManager.h"
#include "SceneManager.h"

namespace
{
    const char* StateText(QuestState state)
    {
        switch (state)
        {
        case QuestState::NotAccepted: return u8"未受注";
        case QuestState::Accepted:    return u8"受注中";
        case QuestState::Completed:   return u8"達成・報告可能";
        case QuestState::Reported:    return u8"報告済み";
        }
        return u8"不明";
    }

    const char* DifficultyText(QuestDifficulty difficulty)
    {
        switch (difficulty)
        {
        case QuestDifficulty::Easy:   return u8"易しい";
        case QuestDifficulty::Normal: return u8"普通";
        case QuestDifficulty::Hard:   return u8"難しい";
        }
        return u8"不明";
    }

    std::string DeliveryName(const DeliveryItem& item)
    {
        if (const auto* material = std::get_if<MaterialID>(&item))
        {
            return GetMaterialInfo(*material).name;
        }
        const auto* data = FindConsumableData(std::get<ConsumableID>(item));
        return data ? data->name : u8"不明なアイテム";
    }

    std::string ObjectiveText(const QuestInstance& quest)
    {
        if (const auto* goal = std::get_if<DefeatObjective>(&quest.objective))
        {
            return std::string(GetEnemyData(goal->enemy).name)
                + u8"を" + std::to_string(goal->count) + u8"体討伐";
        }
        if (const auto* goal = std::get_if<DeliverObjective>(&quest.objective))
        {
            return DeliveryName(goal->item)
                + u8"を" + std::to_string(goal->count) + u8"個納品";
        }
        const auto& goal = std::get<ReachFloorObjective>(quest.objective);
        return std::to_string(goal.floor) + u8"階に到達";
    }

    const char* ReportMessage(QuestReportResult result)
    {
        switch (result)
        {
        case QuestReportResult::Success:
            return u8"報告しました。報酬を受け取りました。";
        case QuestReportResult::NotCompleted:
            return u8"まだ報告できません。達成条件と持ち物を確認してください。";
        case QuestReportResult::WarehouseFull:
            return u8"倉庫が満杯です。空きを作ってから報告してください。";
        case QuestReportResult::InvalidReward:
            return u8"報酬データに問題があります。";
        case QuestReportResult::MoneyLimit:
            return u8"所持金の上限を超えるため報告できません。";
        case QuestReportResult::Busy:
            return u8"現在は報告できません。";
        }
        return u8"報告できませんでした。";
    }
}

SceneQuest::SceneQuest()
{
    if (!m_renderer.Init())
    {
        MessageBoxA(nullptr, "Failed to initialize quest screen.", "Error", MB_OK);
    }
    // クエストは GameSession が保持する。ここでは生成・初期化しない。
}

void SceneQuest::MoveSelection(int step, int count)
{
    if (count <= 0) return;
    m_selectedIndex = (m_selectedIndex + step + count) % count;
    m_message.clear();
}

void SceneQuest::ChangePage(int step, int count)
{
    if (count <= 0) return;
    const int pageCount = (count + QUESTS_PER_PAGE - 1) / QUESTS_PER_PAGE;
    const int page = m_selectedIndex / QUESTS_PER_PAGE;
    const int row = m_selectedIndex % QUESTS_PER_PAGE;
    const int nextPage = (page + step + pageCount) % pageCount;
    m_selectedIndex = (std::min)(nextPage * QUESTS_PER_PAGE + row, count - 1);
    m_message.clear();
}

void SceneQuest::Decide()
{
    auto& manager = SceneManager::Instance();
    const auto& quests = manager.GetGameSession().GetQuestBook().GetQuests();
    if (m_selectedIndex < 0 || m_selectedIndex >= static_cast<int>(quests.size())) return;

    // 表示位置ではなく、選択したクエスト固有の ID を渡す。
    const QuestInstanceID id = quests[m_selectedIndex].id;
    const QuestState state = quests[m_selectedIndex].state;
    switch (state)
    {
    case QuestState::NotAccepted:
        m_message = manager.AcceptQuest(id)
            ? u8"受注しました。達成後にここで報告してください。"
            : u8"受注できません。受注上限（達成・未報告も含め3件）などを確認してください。";
        break;
    case QuestState::Completed:
        m_message = ReportMessage(manager.ReportQuest(id));
        break;
    case QuestState::Accepted:
        m_message = u8"まだ条件を達成していません。納品対象は持ち物に入れてください。";
        break;
    case QuestState::Reported:
        m_message = u8"このクエストは報告済みです。";
        break;
    }
}

void SceneQuest::Update()
{
    auto& input = InputManager::Instance();
    if (input.IsTrigger(InputAction::Cancel))
    {
        SceneManager::Instance().RequestChange(SceneType::Town);
        return;
    }
    if (!m_renderer.IsReady()) return;

    const auto& quests = SceneManager::Instance()
        .GetGameSession().GetQuestBook().GetQuests();
    const int count = static_cast<int>(quests.size());
    if (count == 0)
    {
        m_selectedIndex = 0;
        return;
    }
    m_selectedIndex = std::clamp(m_selectedIndex, 0, count - 1);

    // 決定と移動が同時に来ても、表示中の選択に対して操作する。
    if (input.IsTrigger(InputAction::Decide))
    {
        Decide();
        return;
    }

    const bool up = input.IsRepeat(InputAction::Up);
    const bool down = input.IsRepeat(InputAction::Down);
    if (up != down)
    {
        MoveSelection(up ? -1 : 1, count);
        return;
    }
    const bool left = input.IsRepeat(InputAction::Left);
    const bool right = input.IsRepeat(InputAction::Right);
    if (left != right) ChangePage(left ? -1 : 1, count);
}

void SceneQuest::Draw()
{
    if (!m_renderer.IsReady()) return;
    const auto& session = SceneManager::Instance().GetGameSession();
    const auto& book = session.GetQuestBook();
    const auto& quests = book.GetQuests();
    const int count = static_cast<int>(quests.size());

    m_renderer.BeginWindow();
    m_renderer.DrawPanel({ 40.0f, 30.0f, 1200.0f, 70.0f });
    m_renderer.DrawPanel({ 40.0f, 110.0f, 480.0f, 440.0f });
    m_renderer.DrawPanel({ 540.0f, 110.0f, 700.0f, 440.0f });
    m_renderer.DrawPanel({ 40.0f, 570.0f, 1200.0f, 100.0f });

    m_renderer.DrawLabel(u8"クエスト一覧", { 65.0f, 50.0f }, 26);
    m_renderer.DrawLabel(
        std::string(u8"受注中・達成: ") + std::to_string(book.GetActiveQuestIDs().size()),
        { 420.0f, 55.0f }, 20);
    m_renderer.DrawLabel(std::string(u8"所持金: ") + std::to_string(session.GetMoney()),
        { 850.0f, 55.0f }, 20);

    if (count == 0)
    {
        m_renderer.DrawLabel(u8"クエストはありません。", { 70.0f, 160.0f }, 22);
    }
    else
    {
        const int selected = std::clamp(m_selectedIndex, 0, count - 1);
        const int page = selected / QUESTS_PER_PAGE;
        const int pageCount = (count + QUESTS_PER_PAGE - 1) / QUESTS_PER_PAGE;
        const int first = page * QUESTS_PER_PAGE;
        const int last = (std::min)(first + QUESTS_PER_PAGE, count);
        m_renderer.DrawLabel(std::to_string(page + 1) + " / " + std::to_string(pageCount),
            { 430.0f, 125.0f }, 18);

        for (int i = first; i < last; ++i)
        {
            const float y = 160.0f + 72.0f * static_cast<float>(i - first);
            if (i == selected) m_renderer.DrawCursor({ 58.0f, y + 4.0f, 14.0f, 14.0f });
            m_renderer.DrawLabel(ObjectiveText(quests[i]), { 85.0f, y }, 20);
            m_renderer.DrawLabel(StateText(quests[i].state), { 85.0f, y + 30.0f }, 18);
        }

        const auto& quest = quests[selected];
        m_renderer.DrawLabel(ObjectiveText(quest), { 565.0f, 145.0f }, 24);
        m_renderer.DrawLabel(std::string(u8"難易度: ") + DifficultyText(quest.difficulty),
            { 565.0f, 190.0f }, 20);
        m_renderer.DrawLabel(std::string(u8"状態: ") + StateText(quest.state),
            { 565.0f, 225.0f }, 20);
        m_renderer.DrawLabel(std::string(u8"進捗: ") + std::to_string(quest.progress)
            + " / " + std::to_string(GetQuestTarget(quest)), { 565.0f, 260.0f }, 20);

        const bool delivery = std::holds_alternative<DeliverObjective>(quest.objective);
        m_renderer.DrawLabel(delivery
            ? u8"持ち物から納品します。倉庫の中は対象外です。"
            : u8"1回の探索で達成し、生還すると進捗が反映されます。",
            { 565.0f, 305.0f }, 18);
        m_renderer.DrawLabel(u8"報酬（素材は倉庫へ）", { 565.0f, 345.0f }, 20);
        float rewardY = 380.0f;
        if (quest.reward.money > 0)
        {
            m_renderer.DrawLabel(std::to_string(quest.reward.money) + u8" G",
                { 590.0f, rewardY }, 20);
            rewardY += 30.0f;
        }
        for (const auto& reward : quest.reward.materials)
        {
            m_renderer.DrawLabel(std::string(GetMaterialInfo(reward.id).name)
                + " x " + std::to_string(reward.count), { 590.0f, rewardY }, 20);
            rewardY += 30.0f;
        }
        const char* command = u8"決定: 条件を確認";
        if (quest.state == QuestState::NotAccepted) command = u8"決定: 受注する";
        if (quest.state == QuestState::Completed) command = u8"決定: 報告して報酬を受け取る";
        if (quest.state == QuestState::Reported) command = u8"報告済み";
        m_renderer.DrawLabel(command, { 565.0f, 505.0f }, 20);
    }
    m_renderer.DrawLabel(m_message, { 65.0f, 590.0f }, 18);
    m_renderer.DrawLabel(u8"上下: 選択    左右: ページ    Enter / A: 決定    Esc / B: 地上へ戻る",
        { 65.0f, 630.0f }, 18);
    m_renderer.EndWindow();
}
