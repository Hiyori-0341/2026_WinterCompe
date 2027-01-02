#include "SuspendSystem.h"
#include "SaveSystem.h"
#include <Windows.h>
#include <fstream>
#include <sstream>
#include <stdexcept>

// 通常セーブと同じフォルダに中断専用ファイルを保存する
std::filesystem::path SuspendSystem::DefaultPath()
{
    return SaveSystem::DefaultPath().parent_path() / L"suspend.json";
}

bool SuspendSystem::Exists(const std::filesystem::path& path)
{
    return SaveSystem::Exists(path);
}

bool SuspendSystem::Remove(std::string& error, const std::filesystem::path& path)
{
    error.clear();
    std::error_code ec;
    std::filesystem::remove(path, ec);
    if (ec)
    {
        error = "Cannot remove suspend data.";
        return false;
    }
    return true;
}

// ファイルサイズを確認し、JSONの読み込みと検証を行う
bool SuspendSystem::Read(SuspendData& data, std::string& error, const std::filesystem::path& path)
{
    try
    {
        if (std::filesystem::file_size(path) > 32 * 1024 * 1024)
        {
            throw std::runtime_error("Suspend file too large.");
        }
        std::ifstream in(path, std::ios::binary);
        if (!in)
        {
            throw std::runtime_error("Cannot read suspend data.");
        }
        std::ostringstream buffer;
        buffer << in.rdbuf();
        return DecodeSuspendData(buffer.str(), data, error);
    }
    catch (const std::exception& e)
    {
        error = e.what();
        return false;
    }
}

// 一時ファイルへの書き込みが成功してから中断データを置き換える
bool SuspendSystem::Write(const SuspendData& data, std::string& error, const std::filesystem::path& path)
{
    error.clear();
    try
    {
        const auto content = EncodeSuspendData(data);
        if (content.size() > 32 * 1024 * 1024)
        {
            throw std::runtime_error("Suspend data too large.");
        }
        if (!path.parent_path().empty())
        {
            std::filesystem::create_directories(path.parent_path());
        }
        auto tmp = path;
        tmp += L".tmp";
        {
            std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
            out << content;
            out.flush();
            if (!out)
            {
                throw std::runtime_error("Suspend write failed.");
            }
            out.close();
            if (out.fail())
            {
                throw std::runtime_error("Suspend close failed.");
            }
        }
        if (!MoveFileExW(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        {
            throw std::runtime_error("Suspend replace failed.");
        }
        return true;
    }
    catch (const std::exception& e)
    {
        error = e.what();
        return false;
    }
}
