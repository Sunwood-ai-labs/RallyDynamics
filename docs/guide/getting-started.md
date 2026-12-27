# Getting Started

`RallyDynamics` is structured as a standalone Unreal Engine runtime plugin so you can drop it directly into any UE C++ project's `Plugins/` directory.

Extract the source ZIP named `RallyDynamics-vX.Y.Z.zip` from GitHub Releases into `Plugins/` and rebuild the C++ project. Supply your own vehicle and track inputs. [GitHub Releases](https://github.com/Sunwood-ai-labs/RallyDynamics/releases)

## 1. Install the Plugin

Clone or add as a Git submodule under `<YourUEProject>/Plugins`:

```bash
cd <YourUEProject>/Plugins
git clone https://github.com/Sunwood-ai-labs/RallyDynamics.git
```

## 2. Enable in `.uproject`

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

## 3. Add Module Dependency (C++)

If you reference `URallySim`, `FRallyCar`, or `FRallyWheel` from C++, add `"RallyDynamics"` to your module's `*.Build.cs`:

```csharp
PublicDependencyModuleNames.AddRange(new string[] {
    "Core", "CoreUObject", "Engine", "RallyDynamics"
});
```

Regenerate Visual Studio / Rider project files and compile.

- Verified with **Unreal Engine 5.9** (Windows / MSVC).

## 4. Prepare Data Directory

`URallySim::Load(Directory)` expects two files in the specified directory:

- `cars.txt` — vehicle specs and AI driver personas
- `track.bin` — binary track geometry, elevation, friction, and shade map (`ATK1` format)

See [Data Formats](/guide/data-formats) for details.

## 5. Run the Simulation

```cpp
#include "RallySim.h"

URallySim* Sim = NewObject<URallySim>(this);
if (Sim->Load(FPaths::ProjectDir() / TEXT("Data")))
{
    Sim->Start(/*Seed=*/1, /*PlayerCar=*/0, /*WearRate=*/4.0f);
}
```

Each frame in `Tick(float DeltaTime)`:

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
