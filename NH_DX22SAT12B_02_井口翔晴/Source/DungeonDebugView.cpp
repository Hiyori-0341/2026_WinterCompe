#include "DungeonDebugView.h"

#ifdef _DEBUG

#include "DebugGui.h"
#include "imgui.h"

DungeonDebugView::DungeonDebugView()
	: m_params()
	, m_map()
	, m_seed(0)
	, m_lastSucceeded(false)
	, m_stressFailures(-1)
	, m_firstFailedSeed(-1)
{
	GenerateOnce();
}

void DungeonDebugView::GenerateOnce()
{
	m_lastSucceeded = 
		DungeonGenerator::TryGenerate(
			m_params, 
			static_cast<unsigned int>(m_seed), 
			m_map);
}

void DungeonDebugView::GenerateWithRetry()
{
	m_map = DungeonGenerator::Generate(
		m_params, 
		static_cast<unsigned int>(m_seed));
}

void DungeonDebugView::RunStressTest()
{
	m_stressFailures = 0;
	m_firstFailedSeed = -1;

	DungeonMap map;
	for(int seed = 0;seed < STRESS_COUNT; ++seed)
	{
		if(!DungeonGenerator::TryGenerate(
			m_params, 
			static_cast<unsigned int>(seed),
			map))
		{
			++m_stressFailures;
			if(m_firstFailedSeed < 0)
			{
				m_firstFailedSeed = seed;
			}
		}
	}
}

std::string DungeonDebugView::BuildRow(int y) const
{
	std::string row;
	row.reserve(static_cast<size_t>(m_map.GetWidth()));

	for(int x = 0; x < m_map.GetWidth(); ++x)
	{
		if(x == m_map.startX && y == m_map.startY)			row += 'S';
		else if(x == m_map.stairsX && y == m_map.stairsY)	row += 'E';
		else if(m_map.IsFloor(x,y))							row += '.';
		else												row += '#';
	}

	return row;
}

void DungeonDebugView::Update()
{
	// F1でデバッグGUIを隠している間は、何も出さない
	if (!s_showDebugGui) return;

	ImGui::Begin("Dungeon");

	ImGui::InputInt("Seed", &m_seed);
	if (ImGui::Button("Generate (1 try)")) GenerateOnce();
	ImGui::SameLine();
	if (ImGui::Button("Generate (with retry)")) GenerateWithRetry();
	ImGui::SameLine();
	if (ImGui::Button("Next seed"))
	{
		++m_seed;
		GenerateOnce();
	}

	ImGui::SliderInt("Room attempts", &m_params.roomAttempts, 1, 200);
	ImGui::SliderInt("Corridor width", &m_params.corridorWidth, 1, 3);
	ImGui::SliderInt("Extra corridors", &m_params.extraCorridors, 0, 8);

	// 1000回生成するので、Debugビルドでは数秒止まることがある
	if (ImGui::Button("Stress test (1000 seeds)")) RunStressTest();
	if (m_stressFailures >= 0)
	{
		ImGui::Text("Stress: %d / %d failed", m_stressFailures, STRESS_COUNT);
		if (m_firstFailedSeed >= 0 && ImGui::Button("Show first failed seed"))
		{
			m_seed = m_firstFailedSeed;
			GenerateOnce();
		}
	}

	ImGui::Separator();
	ImGui::Text("Result: %s   Rooms: %d", m_lastSucceeded ? "OK" : "FAILED",
		static_cast<int>(m_map.rooms.size()));

	// 行間を詰めて、地図らしく見せる。上の行が奥(yが大きい方)
	ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.0f, 0.0f));
	for (int y = m_map.GetHeight() - 1; y >= 0; --y)
	{
		ImGui::TextUnformatted(BuildRow(y).c_str());
	}
	ImGui::PopStyleVar();

	ImGui::End();
}

#endif