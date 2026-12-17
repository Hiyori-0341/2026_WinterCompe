#include "FontManager.h"
#include <Windows.h>

FontManager& FontManager::Instance()
{
	static FontManager instance;
	return instance;
}

bool FontManager::Init()
{
	// すでに初期化済みの場合はtrueを返す
	if (m_library) return true;

	// FreeTypeライブラリを初期化する
	FT_Error error = FT_Init_FreeType(&m_library);
	if (error != 0)
	{
		m_library = nullptr;
		OutputDebugStringA("FontManager:FT_Init_FreeType failed \n");
		return false;
	}

	return true;
}

void FontManager::UnInit()
{
	// 先にフォントを解放してからライブラリを解放する
	for(auto & pair : m_fontMap)
	{
		FT_Done_Face(pair.second);
	}
	m_fontMap.clear();

	// FreeTypeライブラリを解放する
	if(m_library)
	{
		FT_Done_FreeType(m_library);
		m_library = nullptr;
	}
}

bool FontManager::LoadFont(const std::string& name, const std::string& path)
{
	if (!m_library) return false;
	
	// 同じ名前が登録済みの場合、古いほうを解放して差し替える
	if (m_fontMap.count(name) > 0)
	{
		UnLoadFont(name);
	}

	FT_Face face = nullptr;
	FT_Error error = 
		FT_New_Face(
			m_library, 
			path.c_str(), 
			0, &face);

	if (error != 0)
	{
		OutputDebugStringA("FontManager:FT_New_Face failed \n");
		return false;
	}

	// unicodeで文字を引けるようにする
	error = FT_Select_Charmap(face, FT_ENCODING_UNICODE);
	if(error != 0)
	{
		OutputDebugStringA("FontManager:FT_Select_Charmap failed \n");
		FT_Done_Face(face);
		return false;
	}

	m_fontMap[name] = face;
	return true;
}

void FontManager::UnLoadFont(const std::string& name)
{
	auto it = m_fontMap.find(name);
	if (it == m_fontMap.end()) return;

	FT_Done_Face(it->second);
	m_fontMap.erase(it);
}

bool FontManager::HasFont(const std::string& name) const
{
	return m_fontMap.count(name) > 0;
}

FT_Face FontManager::GetFace(const std::string& name) const
{
	auto it = m_fontMap.find(name);
	return (it != m_fontMap.end()) ? it->second : nullptr;
}

FT_Library FontManager::GetLibrary() const
{
	return m_library;
}
