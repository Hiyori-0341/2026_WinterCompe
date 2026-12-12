#pragma once

// Debugビルド専用
// 生成したダンジョンをImGuiのウィンドウに文字で表示する
// # = 壁、 . = 床、 S = スタート、 E = 階段
// 表示は画面と同じ向き(上が奥になる)
#ifdef _DEBUG

#include <string>
#include "DungeonGenerator.h"
#include "DungeonMap.h"

class DungeonDebugView
{
public:
	DungeonDebugView();

	void Update();

private:
	void GenerateOnce();
	void GenerateWithRetry();
	void RunStressTest();
	std::string BuildRow(int y) const;

private:
	static constexpr int STRESS_COUNT = 1000;

	DungeonParams m_params;
	DungeonMap m_map;
	int m_seed;
	bool m_lastSucceeded;

	int m_stressFailures;
	int m_firstFailedSeed;
};

#endif