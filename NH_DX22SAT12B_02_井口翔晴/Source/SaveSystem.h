#pragma once
#include <filesystem>
#include <string>
class GameSession;
class SaveSystem
{
public:
    static std::filesystem::path DefaultPath();
    static bool Exists(const std::filesystem::path& path = DefaultPath());
    static bool Save(const GameSession& session, std::string& error,
        const std::filesystem::path& path = DefaultPath());
    static bool Load(GameSession& session, std::string& error,
        const std::filesystem::path& path = DefaultPath());
};
