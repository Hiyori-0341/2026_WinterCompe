# 同梱依存ファイル

| ライブラリ | 配置 | 用途 |
| --- | --- | --- |
| DirectXTex | Source/DirectXTex | テクスチャ読み込み。TextureLoad.hから構成別LIBを指定 |
| Assimp | Source/assimp、Source/assimp-*.lib/.dll | モデル読み込み。v143用DLLをビルド後コピー |
| Dear ImGui | Source/ImGui | Win32 / DirectX 11デバッグGUI |
| nlohmann/json | Source/json.hpp | 今後のデータ読み込み用。現状のゲームデータテーブルは未実装 |

DirectXTex.libは元プロジェクト `HEW_ProtoType/HEW/DirectXTex/` から補充しています。x64/Win32のDebug/Release用4本をGitの除外ルールから例外扱いにします。デバッグ用PDBやゲーム本体のビルド成果物は管理対象外です。

Assimpのvc142ファイルは既存のものを保持します。外部ライブラリのExternal/への移動や依存管理ツールへの切り替えは今回行っていません。

ライブラリのバージョン・著作権表記は同梱ヘッダーも参照してください。元プロジェクト内にライセンス文書一式は揃っていなかったため、公開配布前に利用するバージョンに対応する文書を整備する必要があります。HEWのパズル用モデル・音源・エフェクトは、このデモの実行依存ではないためコピーしていません。
