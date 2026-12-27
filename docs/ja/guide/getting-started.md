# 導入ガイド

`RallyDynamics` は単体の Unreal Engine Runtime プラグインとして構成されており、任意の UE C++ プロジェクトの `Plugins/` フォルダへそのまま配置できます。

GitHub Releases の `RallyDynamics-vX.Y.Z.zip` をプロジェクトの `Plugins/` に展開し、C++プロジェクトを再ビルドします。車両とコースの入力データは別途用意します。 [GitHub Releases](https://github.com/Sunwood-ai-labs/RallyDynamics/releases)

## 1. プラグインの配置

対象の UE プロジェクトの `Plugins/` 配下に `git clone`（または `git submodule add`）します：

```bash
cd <YourUEProject>/Plugins
git clone https://github.com/Sunwood-ai-labs/RallyDynamics.git
```

## 2. `.uproject` で有効化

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

## 3. モジュール依存関係の追加（C++）

C++ から `URallySim` / `FRallyCar` / `FRallyWheel` を利用する場合は、ゲームモジュールの `*.Build.cs` に `"RallyDynamics"` を追加してプロジェクトファイルを再生成・ビルドします：

```csharp
PublicDependencyModuleNames.AddRange(new string[] {
    "Core", "CoreUObject", "Engine", "RallyDynamics"
});
```

- 動作確認環境: **Unreal Engine 5.9**（Windows / MSVC）

## 4. データフォルダの準備

`URallySim::Load(Directory)` は指定フォルダ内の以下の 2 ファイルを読み込みます：

- `cars.txt` — 車両スペックと AI ドライバー性格定義
- `track.bin` — コース中心線・標高・摩擦マップ・日陰マップ（`ATK1` バイナリ形式）

詳細は [データ形式](/ja/guide/data-formats) を参照してください。

## 5. シミュレーションの実行

```cpp
#include "RallySim.h"

URallySim* Sim = NewObject<URallySim>(this);
if (Sim->Load(FPaths::ProjectDir() / TEXT("Data")))
{
    Sim->Start(/*Seed=*/1, /*PlayerCar=*/0, /*WearRate=*/4.0f);
}
```

毎フレームの `Tick(float DeltaTime)` で入力反映・ステップ進行・描画姿勢取得を行います：

```cpp
Sim->SetPlayerInput(Throttle, Brake, Steer, bHandbrake);
Sim->Advance(DeltaTime);

for (int32 i = 0; i < Sim->NumCars(); ++i)
{
    const FRallyCar Telemetry = Sim->GetCar(i);
    const FTransform BodyTransform = Sim->BodyPose(i);
    const FTransform Wheel0 = Sim->WheelPose(i, 0, true);
}
```
