# RallyDynamics (Unreal Engine Plugin)

Unreal Engine 向けの自作車両物理・AIレースシミュレーションプラグインです。  
「熱海ゴースト 6台AIラリーレース（Unreal Engine 5.9）」プロジェクトから、他プロジェクトの `Plugins/RallyDynamics` へそのまま組み込める単体プラグインとして切り出しています。

## 主な機能

- **6自由度剛体＋4輪サスペンション物理**: ばね・ダンパー、ロール剛性（ARB）、キャンバー変化、バンプ/ドループ、荷重移動
- **複合スリップタイヤモデル**: 摩擦円、荷重感度、2層タイヤ温度（表面温度 `SurfaceTemp` / 内部温度 `CoreTemp`）、タイヤ摩耗（`Wear`）
- **空力・後流（スリップストリーム）**: 前後ダウンフォース（`DownFront` / `DownRear`）、後流によるドラッグ低減・フロントダウンフォース変化（`WakeDrag` / `WakeFront`）
- **路面モデル**: 標高・コース幅・縁石段差・路面摩擦マップ・日陰マップ・ウェット区間（`SetWetness`）
- **AIドライバー & LiDAR 認識**: 走行ライン計画、周辺車両認識、状態遷移を備えた台本なしレース AI
- **UE 非依存のコア設計**: 計算本体（`Source/RallyDynamics/Public/Rally/*.h`）は標準 C++ のみで実装されており、UE 側の `URallySim`（`UObject` / Blueprint 対応）からラップして呼び出します

> [!NOTE]
> 物理の式に基づくシミュレーション計算ですが、多くの定数・パラメータは仮定を含みます（実車の実測データ再現ではありません）。

## ディレクトリ構成

```text
RallyDynamics/
├── RallyDynamics.uplugin
└── Source/
    └── RallyDynamics/
        ├── RallyDynamics.Build.cs
        ├── Private/
        │   └── RallySim.cpp          # UE 向けラッパー・座標変換・補間
        └── Public/
            ├── RallySim.h            # URallySim / FRallyCar / FRallyWheel (BlueprintType)
            └── Rally/                # UE 非依存の物理・AI コアヘッダ群
                ├── driver.h          # AI ドライバー
                ├── lidar.h           # 周辺認識（LiDAR）
                ├── plan.inl          # 走行計画・ライン計算
                ├── race.h            # レース進行・複数台ステップ管理
                ├── spec.h            # cars.txt ローダー（車両・ドライバー定義）
                ├── track.h           # track.bin (ATK1) ローダー・路面クエリ
                └── vehicle.h         # 6-DOF 車両・タイヤ・サスペンション・空力
```

## 導入方法

対象の Unreal Engine C++ プロジェクトの `Plugins/` 配下にそのまま配置（または `git submodule add`）してください。

```bash
cd <YourUEProject>/Plugins
git clone https://github.com/Sunwood-ai-labs/RallyDynamics.git
```

プロジェクトの `.uproject` でプラグインを有効化します：

```json
{
  "Plugins": [
    {
      "Name": "RallyDynamics",
      "Enabled": true
    }
  ]
}
```

プロジェクトの `*.Build.cs` から C++ で利用する場合は `RallyDynamics` を依存モジュールに追加し、プロジェクトファイルを再生成してビルドしてください。

- 動作確認環境: Unreal Engine 5.9（Windows / MSVC）

## 使い方（Blueprint / C++ API）

`URallySim` オブジェクトを生成し、データフォルダ（`cars.txt` と `track.bin` を配置したディレクトリ）を読み込んでステップを進めます。

| メソッド | 概要 |
| --- | --- |
| `Load(Directory)` | `cars.txt` と `track.bin` を指定フォルダから読み込み |
| `Start(Seed, PlayerCar, WearRate)` | 乱数シード・プレイヤー車両番号（`-1` で全車 AI）・摩耗倍率を指定して開始 |
| `Advance(Seconds)` | 固定刻みでシミュレーションを進行（端数は次フレームへ持ち越し） |
| `SetPlayerInput(Throttle, Brake, Steer, bHand)` | プレイヤー操作入力を設定 |
| `SetWetness(FromM, ToM, Amount)` | 指定区間（m）の路面ウェット量を追加 |
| `NumCars()` / `GetCar(Index)` / `IsOver()` | 車両数・テレメトリ（`FRallyCar` / `FRallyWheel`）・終了状態の取得 |
| `BodyPose(Index)` / `WheelPose(Index, WheelIndex, bSpin)` | 描画用にフレーム間補間済みの `FTransform`（UE 単位・座標系）を取得 |

## データ形式の概要

- **`cars.txt`**: `car <name> key=value ...` と `driver <name> key=value ...` のテキスト形式（読み込み処理は `Source/RallyDynamics/Public/Rally/spec.h` を参照）
- **`track.bin`**: マジックバイト `ATK1` で始まるバイナリ形式。コース中心線・幅・縁石・標高グリッド・摩擦マップ・日陰マップを格納（読み込み処理は `Source/RallyDynamics/Public/Rally/track.h` を参照）

## ライセンス

[MIT License](LICENSE)
