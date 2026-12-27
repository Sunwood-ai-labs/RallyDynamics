<div align="center">

![RallyDynamics — 6-DOF Vehicle Physics, Tyre Thermal/Wear & Racing AI Plugin for Unreal Engine](assets/readme/header.png)

**Data-driven 6-DOF vehicle dynamics, two-layer tyre thermal/wear simulation, aero slipstream, and LiDAR racing AI as a drop-in Unreal Engine C++ plugin.**

[![CI](https://github.com/Sunwood-ai-labs/RallyDynamics/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/Sunwood-ai-labs/RallyDynamics/actions/workflows/ci.yml) [![Docs](https://github.com/Sunwood-ai-labs/RallyDynamics/actions/workflows/docs.yml/badge.svg?branch=main)](https://sunwood-ai-labs.github.io/RallyDynamics/) [![Unreal Engine 5.9](https://img.shields.io/badge/Unreal_Engine-5.9-0E1128?logo=unrealengine&logoColor=white)](https://github.com/Sunwood-ai-labs/RallyDynamics/blob/main/RallyDynamics.uplugin) [![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)](https://github.com/Sunwood-ai-labs/RallyDynamics/tree/main/Source/RallyDynamics) [![License: MIT](https://img.shields.io/github/license/Sunwood-ai-labs/RallyDynamics?color=22C55E)](https://github.com/Sunwood-ai-labs/RallyDynamics/blob/main/LICENSE)

[![English](https://img.shields.io/badge/README-English-0F172A?style=for-the-badge)](README.md) [![日本語](https://img.shields.io/badge/README-%E6%97%A5%E6%9C%AC%E8%AA%9E-38BDF8?style=for-the-badge)](README.ja.md) [![Documentation](https://img.shields.io/badge/Docs-GitHub_Pages-F97316?style=for-the-badge)](https://sunwood-ai-labs.github.io/RallyDynamics/)

</div>

## Releases and experiments

[Roadmap](ROADMAP.md) · [English plan](docs/guide/roadmap.md) · [Progress and test results](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/15) · [Milestones](https://github.com/Sunwood-ai-labs/RallyDynamics/milestones)

Extract the source ZIP named `RallyDynamics-vX.Y.Z.zip` from GitHub Releases into `Plugins/` and rebuild the C++ project. Supply your own vehicle and track inputs. [GitHub Releases](https://github.com/Sunwood-ai-labs/RallyDynamics/releases)

In v1.9.0, open `GetCar → Wheels[0]` in Blueprint. Compare `Slip` with `ForceUtilization` as the tyre slides.

- [v1.9.0 · Wheel grip limits](https://sunwood-ai-labs.github.io/RallyDynamics/guide/releases/v1.9.0) — [Measure how tyre force recovers after sliding](https://sunwood-ai-labs.github.io/RallyDynamics/guide/articles/v1.9.0-wheel-grip-limits)
- [v1.8.0 · Tyre response by distance](https://sunwood-ai-labs.github.io/RallyDynamics/guide/releases/v1.8.0) — [Measure the distance that tyre force takes to build at two speeds](https://sunwood-ai-labs.github.io/RallyDynamics/guide/articles/v1.8.0-tyre-response-distance)
- [v1.7.0 · Stopping and reversing on slopes](https://sunwood-ai-labs.github.io/RallyDynamics/guide/releases/v1.7.0) — [Measuring slip at rest and movement after brake release](https://sunwood-ai-labs.github.io/RallyDynamics/guide/articles/v1.7.0-braking-to-rest)
- [v1.6.0 · Cornering and braking tests](https://sunwood-ai-labs.github.io/RallyDynamics/guide/releases/v1.6.0) — [Measure lateral force under braking](https://sunwood-ai-labs.github.io/RallyDynamics/guide/articles/v1.6.0-combined-grip)
- [v1.5.0 · Wheel forces and slip](https://sunwood-ai-labs.github.io/RallyDynamics/guide/releases/v1.5.0) — [Read individual tyre forces under braking and steering](https://sunwood-ai-labs.github.io/RallyDynamics/guide/articles/v1.5.0-wheel-forces)
- [v1.4.0 · Wind and wake drift](https://sunwood-ai-labs.github.io/RallyDynamics/guide/releases/v1.4.0) — [Measure where the wake moves in a crosswind](https://sunwood-ai-labs.github.io/RallyDynamics/guide/articles/v1.4.0-wind-and-wake)
- [v1.3.0 · Brake heat and fade](https://sunwood-ai-labs.github.io/RallyDynamics/guide/releases/v1.3.0) — [Test brake heating and cooling independently](https://sunwood-ai-labs.github.io/RallyDynamics/guide/articles/v1.3.0-brake-heat)
- [v1.2.0 · Tyre pressure](https://sunwood-ai-labs.github.io/RallyDynamics/guide/releases/v1.2.0) — [Separate temperature effects from pressure effects](https://sunwood-ai-labs.github.io/RallyDynamics/guide/articles/v1.2.0-tyre-pressure)
- [v1.1.0 · Split-grip braking](https://sunwood-ai-labs.github.io/RallyDynamics/guide/releases/v1.1.0) — [Measure braking on a half-wet straight](https://sunwood-ai-labs.github.io/RallyDynamics/guide/articles/v1.1.0-split-grip)

## 📸 Showcase (Unreal Engine 5.9)

Extracted from the **Atami Ghost 6-Car AI Rally** project (13.44 km public-road circuit in Unreal Engine 5.9), `RallyDynamics` drives all six cars with unscripted physics, thermal/wear telemetry, slipstream wake effects, and LiDAR-based racing AI.

<table>
  <tr>
    <td width="50%">
      <img src="assets/screenshots/showcase-chase-hud.jpg" alt="6-car AI rally chase camera with live telemetry HUD in Unreal Engine 5.9" />
      <p align="center"><b>6-Car AI Battle &amp; Live Telemetry</b> — Coastal straight at 146 km/h with G-circle, 4-wheel temps/wear, and draft telemetry.</p>
    </td>
    <td width="50%">
      <img src="assets/screenshots/showcase-wet-thermal.jpg" alt="Wet section and tyre thermal buildup at 0.99G cornering in Unreal Engine 5.9" />
      <p align="center"><b>Wet Section &amp; 2-Layer Tyre Thermal</b> — Dynamic wetness zone with surface/core heating (73–83 °C), wear (50–72%), and 0.99G load.</p>
    </td>
  </tr>
  <tr>
    <td width="50%">
      <img src="assets/screenshots/showcase-duob-course.jpg" alt="High-speed 166 km/h run along palm-lined street with 6-car leaderboard" />
      <p align="center"><b>High-Speed Street Section</b> — 166 km/h pack run with curb-step height queries and real-time suspension compression.</p>
    </td>
    <td width="50%">
      <img src="assets/screenshots/showcase-race-result.jpg" alt="Full 13.44 km 6-car race finish results with slipstream drag reduction telemetry" />
      <p align="center"><b>Full 13.44 km Race Finish</b> — Unscripted 6-car finish results showing slipstream drag reduction (-9%) at the line.</p>
    </td>
  </tr>
</table>

The screenshots show roads adapted from [© OpenStreetMap contributors](https://www.openstreetmap.org/copyright) (ODbL), terrain and distant scenery derived from [elevation data and aerial photographs by the Geospatial Information Authority of Japan](https://maps.gsi.go.jp/development/ichiran.html), and buildings and some road widths adapted from [2023 3D City Model of Atami (City of Atami, MLIT Project PLATEAU)](https://www.geospatial.jp/ckan/dataset/plateau-22205-atami-shi-2023). See the [PLATEAU terms of use](https://www.mlit.go.jp/plateau/site-policy/). The plugin release ZIP excludes the game and geographic data.

## ✨ Features

- **6-DOF Rigid Body & 4-Wheel Suspension**: Unsprung wheel dynamics, spring/damper curves, anti-roll bars (ARB), bump/droop stops, camber gain, and dynamic weight transfer.
- **Combined-Slip Tyre Model with 2-Layer Thermal & Wear**: Friction circle with load sensitivity, independent surface (`SurfaceTemp`) and core (`CoreTemp`) temperatures, and configurable wear scaling (`WearRate`).
- **Aerodynamics & Slipstream Wake**: Front/rear downforce (`DownFront`, `DownRear`) plus wake-induced drag reduction (`WakeDrag`) and front downforce loss (`WakeFront`) when trailing another car.
- **Data-Driven Track & Surface Grip Map**: Binary track grid (`ATK1` format) storing centerline, road width, sharp curb steps, elevation grid, surface friction map, shade map, and runtime wet zones (`SetWetness`).
- **Unscripted LiDAR Racing AI**: Autonomous racing line planner (`plan.inl`), LiDAR obstacle/opponent sensing (`lidar.h`), and persona-driven overtaking/defending state machine (`driver.h`).
- **UE-Independent Standard C++17 Core**: The entire simulation engine under `Source/RallyDynamics/Public/Rally/` uses zero Unreal Engine types—making it portable to headless C++ test harnesses while `URallySim` exposes clean Blueprint & C++ bindings with frame interpolation.

> [!NOTE]
> All dynamics are physics-based calculations, and many vehicle/tyre constants are engineering assumptions rather than empirical measurements of real production cars.

## 🏗️ Architecture

```mermaid
flowchart LR
  subgraph Data["Data Files"]
    C["cars.txt\n(Vehicle Specs & AI Personas)"]
    T["track.bin (ATK1)\n(Height, Width, Grip, Shade)"]
  end

  subgraph Core["Standard C++17 Core (Public/Rally/*.h)"]
    S["spec.h / track.h"]
    V["vehicle.h\n6-DOF, Suspension, Tyre, Aero"]
    L["lidar.h + plan.inl + driver.h\nLiDAR & Racing AI"]
    R["race.h\nFixed-Step Race Loop"]
  end

  subgraph UE["Unreal Engine Runtime Module"]
    U["URallySim (RallySim.h / .cpp)\nCoordinate Conversion & Pose Interpolation"]
    BP["Blueprint / C++ Actors & HUD"]
  end

  C --> S
  T --> S
  S --> R
  V <--> R
  L <--> R
  R --> U
  U --> BP
```

### Repository Layout

```text
RallyDynamics/
├── RallyDynamics.uplugin                  # Runtime UE plugin descriptor
├── Source/
│   └── RallyDynamics/
│       ├── RallyDynamics.Build.cs         # Module rules (Core, CoreUObject, Engine)
│       ├── Private/
│       │   └── RallySim.cpp               # UE coordinate conversion & frame interpolation
│       └── Public/
│           ├── RallySim.h                 # URallySim, FRallyCar, FRallyWheel (BlueprintType)
│           └── Rally/                     # Zero-UE-dependency C++17 simulation core
│               ├── driver.h               # Persona-driven racing AI controller
│               ├── lidar.h                # Ray/sector opponent & boundary sensing
│               ├── plan.inl               # Racing line & braking speed planner
│               ├── race.h                 # Multi-car fixed-timestep simulation loop
│               ├── spec.h                 # cars.txt parser
│               ├── track.h                # track.bin (ATK1) loader & surface queries
│               └── vehicle.h              # 6-DOF body, tyres, suspension, aero
├── assets/                                # README header, logo, and UE 5.9 screenshots
├── docs/                                  # Bilingual VitePress documentation site
└── scripts/                               # README polish linter
```

## 🚀 Installation

Clone directly into your Unreal Engine C++ project's `Plugins/` directory (or add it as a Git submodule):

```bash
cd <YourUEProject>/Plugins
git clone https://github.com/Sunwood-ai-labs/RallyDynamics.git
```

Enable the plugin in your `.uproject` file:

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

If you call `URallySim` from C++, add `"RallyDynamics"` to `PublicDependencyModuleNames` in your game module's `*.Build.cs`, then regenerate project files and build.

- **Verified Engine Version**: Unreal Engine 5.9 (Windows / MSVC)

## 💻 Quick Start (Blueprint & C++)

`URallySim` is a `UObject` that loads `cars.txt` and `track.bin` from a directory, advances physics at a fixed timestep, and provides interpolated UE-space transforms (`FTransform`) and full telemetry (`FRallyCar` / `FRallyWheel`).

```cpp
#include "RallySim.h"

// 1. Create and initialize
URallySim* Sim = NewObject<URallySim>(this);
if (Sim->Load(FPaths::ProjectDir() / TEXT("Data")))
{
    // Seed = 1, PlayerCar = 0 (-1 for all-AI spectator race), WearRate = 4.0x
    Sim->Start(1, 0, 4.0f);
    Sim->SetWetness(11200.0f, 11500.0f, 0.8f); // Optional wet road section (meters)
}

// 2. Step inside Tick(float DeltaTime)
Sim->SetPlayerInput(Throttle, Brake, Steer, bHandbrake);
Sim->Advance(DeltaTime);

// 3. Read interpolated poses and telemetry
for (int32 i = 0; i < Sim->NumCars(); ++i)
{
    const FRallyCar Car = Sim->GetCar(i);
    const FTransform BodyTransform = Sim->BodyPose(i);
    const FTransform WheelFL = Sim->WheelPose(i, 0, true);
}
```

For full API tables (`URallySim`, `FRallyCar`, `FRallyWheel`) and data file specifications (`cars.txt` & `track.bin`), see the [online documentation](https://sunwood-ai-labs.github.io/RallyDynamics/guide/api).

## 🧪 Local Verification

Because the physics core has no Unreal Engine dependencies, CI compiles and smoke-tests `Source/RallyDynamics/Public/Rally/race.h` directly with standard C++17 (`g++`) on every push. You can also run the local README polish gate:

```bash
python scripts/lint_readme_polish.py --repo .
python scripts/package_source.py
g++ -std=c++17 -O2 -I Source/RallyDynamics/Public tests/wet_strips.cpp -o wet_strips
./wet_strips
```

## 📄 License

Released under the [MIT License](LICENSE).
