#pragma once
#include "SuspendData.h"
#include <filesystem>
class SceneGame;
class GameSession;

// ゲームの中断データの保存・読み込み・復元を管理する
class SuspendSystem
{
public:
    static std::filesystem::path DefaultPath();
    static bool Exists(const std::filesystem::path& path = DefaultPath());
    static bool Remove(std::string& error, const std::filesystem::path& path = DefaultPath());
    static bool Read(SuspendData& data,
                     std::string& error,
                     const std::filesystem::path& path = DefaultPath());
    static bool Write(const SuspendData& data,
                      std::string& error,
                      const std::filesystem::path& path = DefaultPath());
    static bool Save(const SceneGame& game,
                     GameSession& session,
                     std::string& error,
                     const std::filesystem::path& path = DefaultPath());
    static bool Restore(SceneGame& game, const SuspendData& data, std::string& error);

private:
    static SuspendData Capture(const SceneGame& game, const GameSession& session);
};
