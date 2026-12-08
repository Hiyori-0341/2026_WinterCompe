# マウス・右スティックの共通照準入力

## 取得方法

MainでSetWindow(hWnd)とInitを呼び、シーン更新前に毎フレーム一度だけInputManager::Update(deltaTime)を呼びます。ゲーム側は次の結果を読むだけです。

```cpp
const auto& aim = InputManager::Instance().GetAimInput();
if (!aim.isValid) return;
// aim.position：クライアント領域内のピクセル座標。左上原点、右・下が正。
// aim.viewportSize：同じ座標系の幅と高さ。
// aim.device：最後に操作した入力機器（Mouse / Controller）。
```

マウスと右スティックで共通の画面内照準座標を作ります。右スティックは方向を直接返す方式ではなく、仮想カーソルを移動する方式です。既存のGetMoveAxisは左スティック/WASD/十字キー用のままです。

## 切り替えと挙動

- マウス移動でマウス座標へ切り替えます。右スティックの操作中でも実際のマウス移動を優先します。
- マウスが静止していれば、右スティックで仮想カーソルを動かせます。スティックを離すと位置を保持します。
- 右スティックのデッドゾーン処理は既存InputControllerを利用します。斜めの速度は制限し、上入力は画面上方向へ動きます。
- 初期位置はマウスが有効ならマウス位置、マウスが無効または最初からスティック操作中なら画面中央です。
- OSのマウスカーソル自体は動かしません。右スティック操作からマウスへ戻すと、実マウス位置へ切り替わります。
- 画面外のマウス位置は取り込みません。右スティックの仮想カーソルは画面内に制限します。
- 非アクティブ・最小化・無効サイズではisValid=falseになり、照準位置は更新しません。
- ウィンドウサイズ変更時は仮想カーソル位置を比率で引き継ぎます。

既定速度は900ピクセル/秒です。変更するときはSetAimCursorSpeedを呼びます。固定フレーム更新の現状ではMainから1/fFPSを渡し、可変時間へ移行した場合はそのフレームのdeltaTimeに置き換えてください。

## 確認用表示

デバッグGUI表示中は黄色い十字と、入力機器・照準座標を表示します。F1で切り替えできます（Debug構成）。これは入力の確認用です。ゲーム用レティクル・地面への座標変換・Playerの照準回転・射撃処理はまだ実装していません。

次にCamera::ScreenToGroundへaim.positionとaim.viewportSizeを渡すことで、マウス/コントローラーの分岐なしにワールド座標へ変換できます。既に照準を追加している場合も、マウス座標を直接読む部分をこのAPIへ置き換えます。

## 自動テスト

Visual Studio 2022のx64 Native Tools Command Promptでプロジェクトのフォルダーを作業ディレクトリにして実行します。

```bat
if not exist obj\AimInputTests mkdir obj\AimInputTests
cl /nologo /EHsc /std:c++17 /W4 /I Source Tests\AimInputTests.cpp Source\AimInput.cpp /Foobj\AimInputTests\ /Feobj\AimInputTests\AimInputTests.exe
obj\AimInputTests\AimInputTests.exe
```

入力機器切り替え、静止マウス、右スティックの上下、位置保持、画面端、フォーカス、リサイズ、60/120Hzでの移動量、斜め速度を実機なしで検証します。実際のWin32マウス取得とXInput機器の動作は別途確認してください。
