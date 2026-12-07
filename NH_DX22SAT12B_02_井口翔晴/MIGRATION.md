# HEWからの基盤移植

## 組み込み済み

- SceneManager：HEWのシーン所有・遷移予約・暗転中の切り替えを、新作向けのTitle/Game構成に整理。両方向に0.35秒のフェードを適用。SceneManagerは描画基盤の初期化後にInitし、終了前にShutdownする。
- SceneFade：HEWから移植。移植先のSetDepthTest(bool)に対応。
- UIBase：HEWから移植。画面中央原点、ピクセル単位、右・上が正。タイトルの画像なしパネルで利用。テクスチャ描画後のレンダーステートは呼び出し側で設定する。
- DebugGui / ImGui：HEWのWin32・DX11バックエンドを移植。HEWのInputManager依存を既存Inputに置換し、F1で表示を切り替える。表示内容はFPSとウィンドウサイズ。StartupのWndProcにも接続。
- Sound：HEWの音声フェード・一時停止・再開に更新。毎フレームUpdateを呼ぶ。初期化・終了はMainに集約し、シーン遷移で音声エンジンを破棄しない。即時FadeOutのpause指定は実際の一時停止を呼ぶよう補正。音源は追加していない。
- json.hpp：HEWで使用するJSONライブラリを同梱。武器・敵・部屋データの入出力に利用可能。具体的なデータ形式や読込処理は未実装。

## 確認用の操作

- 起動時：タイトル。白い横線と点滅するパネルを表示する簡易画面。
- Enter：ゲームへ移動。以前の移動・拡縮デモを維持。
- Esc：ゲームからタイトルへ戻る。
- F1：デバッグGUI表示切り替え（Debug構成）。
- 矢印／左スティック：デモの四角を移動。R／A：リセット。

タイトル画像、HUD、文字描画、射撃、敵、ダンジョン自動生成は今回の移植には含めていない。タイトル表示を完成させる際はUIBaseを使う画像UI等を追加する。

## 後から追加するもの

ModelとAnimationManagerはセットでの検証、Effekseerは関連ライブラリと素材の準備が必要なため未移植。HEW固有のPlayer、GridObject、Field、StageManager、ステージ編集、折りたたみ処理は移植していない。新作ではXZ平面の連続座標でキャラクターを管理する。

既存のEasing、InputKeyboard、InputController、Cameraは維持。現在のカメラとデモはXY平面のままなので、企画のXZ平面での戦闘にはカメラ設定と移動・描画座標を変更する必要がある。

## 検証

MSVC v143でx64 Debug/Releaseをビルド確認する。画面・入力・音声の実機動作確認は別途必要。
