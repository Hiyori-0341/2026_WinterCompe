#ifndef __FONT_MANAGER_H__
#define __FONT_MANAGER_H__

#include <string>
#include <unordered_map>
#include <ft2build.h>
#include FT_FREETYPE_H

//FreeTypeライブラリを使用してフォントを管理するクラス
//フォントの読み込み、文字のレンダリング、テクスチャへの変換などを行う
class FontManager
{
public:
	static FontManager& Instance();

	bool Init();
	void UnInit();

	// フォントを読み込む
	bool LoadFont(const std::string& name, 
				  const std::string& path);
	void UnLoadFont(const std::string& name);

	bool HasFont(const std::string& name) const;
	FT_Face GetFace(const std::string& name) const;
	FT_Library GetLibrary() const;

private:
	FontManager() = default;
	~FontManager() = default;
	// コピーコンストラクタと代入演算子を削除してシングルトンを保証する
	FontManager(const FontManager&) = delete;
	FontManager& operator=(const FontManager&) = delete;

private:
	FT_Library m_library = nullptr;
	std::unordered_map<std::string, FT_Face> m_fontMap;
};


#endif __FONT_MANAGER_H__