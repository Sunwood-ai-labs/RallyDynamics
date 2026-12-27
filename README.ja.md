<div align="center">

![RallyDynamics — Unreal Engine 向け 6自由度車両物理・タイヤ熱摩耗・AIレースプラグイン](assets/readme/header.png)

**6自由度車両物理・2層タイヤ温度＆摩耗・空力スリップストリーム・LiDAR レーシング AI を備えた、Unreal Engine 用データ駆動 C++ プラグイン。**

[![CI](https://github.com/Sunwood-ai-labs/RallyDynamics/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/Sunwood-ai-labs/RallyDynamics/actions/workflows/ci.yml) [![Docs](https://github.com/Sunwood-ai-labs/RallyDynamics/actions/workflows/docs.yml/badge.svg?branch=main)](https://sunwood-ai-labs.github.io/RallyDynamics/) [![Unreal Engine 5.9](https://img.shields.io/badge/Unreal_Engine-5.9-0E1128?logo=unrealengine&logoColor=white)](https://github.com/Sunwood-ai-labs/RallyDynamics/blob/main/RallyDynamics.uplugin) [![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)](https://github.com/Sunwood-ai-labs/RallyDynamics/tree/main/Source/RallyDynamics) [![License: MIT](https://img.shields.io/github/license/Sunwood-ai-labs/RallyDynamics?color=22C55E)](https://github.com/Sunwood-ai-labs/RallyDynamics/blob/main/LICENSE)

[![English](https://img.shields.io/badge/README-English-38BDF8?style=for-the-badge)](README.md) [![日本語](https://img.shields.io/badge/README-%E6%97%A5%E6%9C%AC%E8%AA%9E-0F172A?style=for-the-badge)](README.ja.md) [![ドキュメント](https://img.shields.io/badge/Docs-GitHub_Pages-F97316?style=for-the-badge)](https://sunwood-ai-labs.github.io/RallyDynamics/ja/)

</div>

## リリースと試験手順

[開発ロードマップ](ROADMAP.md) · [現在の進捗と試験結果](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/15) · [版別の合格条件](https://github.com/Sunwood-ai-labs/RallyDynamics/milestones)

GitHub Releases の `RallyDynamics-vX.Y.Z.zip` をプロジェクトの `Plugins/` に展開し、C++プロジェクトを再ビルドします。車両とコースの入力データは別途用意します。 [GitHub Releases](https://github.com/Sunwood-ai-labs/RallyDynamics/releases)

v1.9.0ではBlueprintで `GetCar → Wheels[0]` を開くと、滑りの大きさ `Slip` と、力が上限にどれだけ近いかを示す `ForceUtilization` を見比べられます。

- [v1.9.0 · 四輪の摩擦限界](https://sunwood-ai-labs.github.io/RallyDynamics/ja/guide/releases/v1.9.0) — [タイヤが滑り始めてから力が戻るまでを測る](https://sunwood-ai-labs.github.io/RallyDynamics/ja/guide/articles/v1.9.0-wheel-grip-limits)
- [v1.8.0 · タイヤの力が立ち上がる距離](https://sunwood-ai-labs.github.io/RallyDynamics/ja/guide/releases/v1.8.0) — [速度を倍にして、同じ距離でタイヤの力が立ち上がるかを測る](https://sunwood-ai-labs.github.io/RallyDynamics/ja/guide/articles/v1.8.0-tyre-response-distance)
- [v1.7.0 · 坂道での停止保持と後退](https://sunwood-ai-labs.github.io/RallyDynamics/ja/guide/releases/v1.7.0) — [停止中の滑りとブレーキ解除後の動きを分けて測る](https://sunwood-ai-labs.github.io/RallyDynamics/ja/guide/articles/v1.7.0-braking-to-rest)
- [v1.6.0 · 旋回と制動の回帰試験](https://sunwood-ai-labs.github.io/RallyDynamics/ja/guide/releases/v1.6.0) — [旋回中の制動でタイヤの横力を測る](https://sunwood-ai-labs.github.io/RallyDynamics/ja/guide/articles/v1.6.0-combined-grip)
- [v1.5.0 · 四輪の力と滑り](https://sunwood-ai-labs.github.io/RallyDynamics/ja/guide/releases/v1.5.0) — [制動と旋回で四輪の力を読み分ける](https://sunwood-ai-labs.github.io/RallyDynamics/ja/guide/articles/v1.5.0-wheel-forces)
- [v1.4.0 · 風向と後流の移動](https://sunwood-ai-labs.github.io/RallyDynamics/ja/guide/releases/v1.4.0) — [横風で後流の中心がどこに移るかを測る](https://sunwood-ai-labs.github.io/RallyDynamics/ja/guide/articles/v1.4.0-wind-and-wake)
- [v1.3.0 · 制動熱とブレーキフェード](https://sunwood-ai-labs.github.io/RallyDynamics/ja/guide/releases/v1.3.0) — [ブレーキの発熱と冷却を切り分ける](https://sunwood-ai-labs.github.io/RallyDynamics/ja/guide/articles/v1.3.0-brake-heat)
- [v1.2.0 · タイヤ内圧とグリップ](https://sunwood-ai-labs.github.io/RallyDynamics/ja/guide/releases/v1.2.0) — [温度と空気圧の影響を分けて調べる](https://sunwood-ai-labs.github.io/RallyDynamics/ja/guide/articles/v1.2.0-tyre-pressure)
- [v1.1.0 · 左右で異なる路面グリップ](https://sunwood-ai-labs.github.io/RallyDynamics/ja/guide/releases/v1.1.0) — [片側だけ濡れた路面で制動距離を比較する](https://sunwood-ai-labs.github.io/RallyDynamics/ja/guide/articles/v1.1.0-split-grip)

## 📸 ショーケース（Unreal Engine 5.9 実機画面）

**「熱海ゴースト 6台AIラリーレース（Unreal Engine 5.9 / 全長 13.44 km）」** プロジェクトから、他プロジェクトの `Plugins/RallyDynamics` にそのまま組み込める単体プラグインとして切り出しました。全6台が台本なしの物理・熱摩耗・後流・LiDAR AI で走行します。

<table>
  <tr>
    <td width="50%">
      <img src="assets/screenshots/showcase-chase-hud.jpg" alt="Unreal Engine 5.9 での6台AIバトルとリアルタイムテレメトリHUD" />
      <p align="center"><b>6台AIバトル＆テレメトリ HUD</b> — 海岸線 146 km/h 走行時の G サークル・4輪温度＆残量・後流ドラッグ表示。</p>
    </td>
    <td width="50%">
      <img src="assets/screenshots/showcase-wet-thermal.jpg" alt="お宮噴出ポイントのウェット区間と0.99Gコーナリング時のタイヤ熱・摩耗テレメトリ" />
      <p align="center"><b>ウェット区間＆2層タイヤ熱摩耗</b> — 動的ウェット区間での表面/内部発熱（73〜83 °C）・摩耗（50〜72%）・0.99G 荷重。</p>
    </td>
  </tr>
  <tr>
    <td width="50%">
      <img src="assets/screenshots/showcase-duob-course.jpg" alt="166 km/h の高速市街地区間と6台順位表" />
      <p align="center"><b>高速市街地区間</b> — 166 km/h 走行時の縁石段差クエリとリアルタイム・サスペンション伸縮。</p>
    </td>
    <td width="50%">
      <img src="assets/screenshots/showcase-race-result.jpg" alt="全周13.44kmの6台AIレース完走リザルトと後流空気抵抗-9%表示" />
      <p align="center"><b>全周 13.44 km 完走リザルト</b> — 台本なしの6台完走結果と、フィニッシュ時のスリップストリーム後流（空気抵抗 -9%）。</p>
    </td>
  </tr>
</table>

掲載画面の道路は [© OpenStreetMap contributors](https://www.openstreetmap.org/copyright?locale=ja)（ODbL）、地形と遠景は[国土地理院の標高データ・航空写真](https://maps.gsi.go.jp/development/ichiran.html)、建物と一部の道路幅は[3D都市モデル「熱海市・2023年度」（熱海市、国土交通省 Project PLATEAU）](https://www.geospatial.jp/ckan/dataset/plateau-22205-atami-shi-2023)を加工して作成しました。[PLATEAUの利用条件](https://www.mlit.go.jp/plateau/site-policy/)をご覧ください。プラグインの配布ZIPにはゲーム本体や地理データを含みません。

## ✨ 主な機能

- **6自由度剛体＋4輪サスペンション**: ばね・ダンパー、ロール剛性（ARB）、バンプ/ドループストッパー、キャンバー変化、動的な荷重移動をシミュレーション。
- **複合スリップ＆2層タイヤ温度・摩耗モデル**: 摩擦円・荷重感度に加え、表面温度（`SurfaceTemp`）・内部温度（`CoreTemp`）の2層熱モデルと倍率変更可能な摩耗（`WearRate`）を実装。
- **空力・後流（スリップストリーム）**: 前後ダウンフォース（`DownFront` / `DownRear`）と、先行車後流による空気抵抗低減（`WakeDrag`）・フロントダウンフォース変化（`WakeFront`）。
- **データ駆動コース＆路面摩擦マップ**: バイナリ形式（`ATK1`）でコース中心線・車道幅・縁石段差・標高グリッド・摩擦マップ・日陰マップを保持し、実行時にウェット区間（`SetWetness`）を追加可能。
- **台本なし LiDAR レーシング AI**: 走行ライン・減速計画（`plan.inl`）、LiDAR 周辺車両認識（`lidar.h`）、性格パラメータ（`Persona`）による追い越し・ブロック状態遷移（`driver.h`）。
- **UE 非依存の標準 C++17 コア**: `Source/RallyDynamics/Public/Rally/` 配下は Unreal Engine の型を一切使わない純粋な C++17 実装。UE 側の `URallySim`（`UObject` / Blueprint 対応）が座標変換とフレーム間補間を担当します。

> [!NOTE]
> 物理の式に基づく計算値ですが、車両やタイヤの多くの定数には仮定を含みます（実車の実測データ再現ではありません）。

## 🏗️ アーキテクチャ

```mermaid
flowchart LR
  subgraph Data["データファイル"]
    C["cars.txt\n(車両スペック & AI性格)"]
    T["track.bin (ATK1)\n(標高・幅・摩擦・日陰)"]
  end

  subgraph Core["標準 C++17 コア (Public/Rally/*.h)"]
    S["spec.h / track.h"]
    V["vehicle.h\n6-DOF・サス・タイヤ・空力"]
    L["lidar.h + plan.inl + driver.h\nLiDAR & レーシングAI"]
    R["race.h\n固定刻みレースループ"]
  end

  subgraph UE["Unreal Engine Runtime モジュール"]
    U["URallySim (RallySim.h / .cpp)\n座標変換 & フレーム補間"]
    BP["Blueprint / C++ Actor & HUD"]
  end

  C --> S
  T --> S
  S --> R
  V <--> R
  L <--> R
  R --> U
  U --> BP
```

### ディレクトリ構成

```text
RallyDynamics/
├── RallyDynamics.uplugin                  # UE Runtime プラグイン定義
├── Source/
│   └── RallyDynamics/
│       ├── RallyDynamics.Build.cs         # モジュール定義 (Core, CoreUObject, Engine)
│       ├── Private/
│       │   └── RallySim.cpp               # UE 座標変換・フレーム間補間実装
│       └── Public/
│           ├── RallySim.h                 # URallySim / FRallyCar / FRallyWheel (BlueprintType)
│           └── Rally/                     # UE 非依存の C++17 物理・AI コアヘッダ群
│               ├── driver.h               # 性格パラメータ付きレーシング AI
│               ├── lidar.h                # 周辺車両・境界の LiDAR 認識
│               ├── plan.inl               # 走行ライン・目標速度計画
│               ├── race.h                 # 複数台・固定刻みシミュレーション管理
│               ├── spec.h                 # cars.txt ローダー
│               ├── track.h                # track.bin (ATK1) ローダー・路面クエリ
│               └── vehicle.h              # 6自由度車両・タイヤ・サスペンション・空力
├── assets/                                # README ヘッダー・ロゴ・UE 5.9 スクショ
├── docs/                                  # 日英バイリンガル VitePress ドキュメント
└── scripts/                               # README 構成・アセット検証スクリプト
```

## 🚀 導入方法

対象の Unreal Engine C++ プロジェクトの `Plugins/` 配下にそのまま `git clone`（または `git submodule add`）してください：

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

C++ から `URallySim` を利用する場合は、ゲームモジュールの `*.Build.cs` の `PublicDependencyModuleNames` に `"RallyDynamics"` を追加し、プロジェクトファイルを再生成してビルドしてください。

- **動作確認環境**: Unreal Engine 5.9（Windows / MSVC）

## 💻 クイックスタート（Blueprint / C++）

`URallySim`（`UObject`）を生成し、`cars.txt` と `track.bin` を置いたフォルダを読み込んで固定刻みでステップを進めます。

```cpp
#include "RallySim.h"

// 1. 生成とデータ読み込み
URallySim* Sim = NewObject<URallySim>(this);
if (Sim->Load(FPaths::ProjectDir() / TEXT("Data")))
{
    // Seed = 1, PlayerCar = 0 (-1 で全車AI観戦), WearRate = 4.0倍速
    Sim->Start(1, 0, 4.0f);
    Sim->SetWetness(11200.0f, 11500.0f, 0.8f); // 任意のウェット区間（m）を追加
}

// 2. Tick(float DeltaTime) で入力反映と物理ステップ進行
Sim->SetPlayerInput(Throttle, Brake, Steer, bHandbrake);
Sim->Advance(DeltaTime);

// 3. フレーム間補間済みの姿勢とテレメトリを取得
for (int32 i = 0; i < Sim->NumCars(); ++i)
{
    const FRallyCar Car = Sim->GetCar(i);
    const FTransform BodyTransform = Sim->BodyPose(i);
    const FTransform WheelFL = Sim->WheelPose(i, 0, true);
}
```

`URallySim` / `FRallyCar` / `FRallyWheel` の全プロパティ仕様や `cars.txt` / `track.bin` のフォーマット詳細は、[オンラインドキュメント（日本語）](https://sunwood-ai-labs.github.io/RallyDynamics/ja/guide/api) を参照してください。

## 🧪 ローカル検証

物理コアは Unreal Engine に依存しないため、CI では毎回 `Source/RallyDynamics/Public/Rally/race.h` を標準 C++17（`g++`）でスタンドアロンコンパイル＆スモークテストしています。README の構成チェックはローカルでも実行できます：

```bash
python scripts/lint_readme_polish.py --repo .
python scripts/package_source.py
g++ -std=c++17 -O2 -I Source/RallyDynamics/Public tests/wet_strips.cpp -o wet_strips
./wet_strips
```

## 📄 ライセンス

[MIT License](LICENSE) のもとで公開しています。
