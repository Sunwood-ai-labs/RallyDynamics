# Architecture & Physics

`RallyDynamics` separates its physics and AI simulation core from Unreal Engine so the simulation remains deterministic, easy to test headlessly, and portable across engine versions.

## Two-Layer Design

| Layer | Location | Responsibility |
| --- | --- | --- |
| **Standard C++17 Core** | `Source/RallyDynamics/Public/Rally/*.h` | 6-DOF vehicle body, 4-wheel suspension, 2-layer tyre thermal/wear, aero/wake, track queries, LiDAR, racing AI, fixed-step race loop. Zero UE types. |
| **UE Runtime Wrapper** | `RallySim.h`, `RallySim.cpp` | `URallySim` (`UObject`), Blueprint structs (`FRallyCar`, `FRallyWheel`), coordinate conversion (meters right-handed to UE centimeters left-handed), and sub-step pose interpolation. |

## Core Headers

- **`vehicle.h`**: 6-DOF rigid body integration, 4 unsprung wheel assemblies, spring/damper/ARB/camber forces, combined-slip friction circle, two-layer tyre heat (`ts` surface / `tc` core) & wear, aerodynamic downforce & slipstream wake.
- **`track.h`**: Loads `track.bin` (`ATK1`), provides spline projection `(s, lat)`, bilinear height with sharp curb-step handling (> 8 cm), surface normal, friction grip map, shade map, and dynamic wetness zones.
- **`spec.h`**: Parses `cars.txt` into `ag::Spec` (vehicle physical parameters) and `ag::Persona` (AI traits).
- **`lidar.h`**: Computes forward/side clearance and opponent relative positions for each car.
- **`plan.inl`**: Computes racing line offsets and corner speed targets from track curvature and vertical crest/dip curvature.
- **`driver.h`**: Persona-driven racing AI controller managing pace, overtaking, defending, and recovery states.
- **`race.h`**: Orchestrates multi-car fixed-timestep simulation (`ag::Race`), starting grid generation, race ordering, and finish detection.

## Coordinate Conversion & Interpolation

The C++17 core operates in meters (`+Z` up, left-positive lateral). `RallySim.cpp` converts positions to Unreal Engine centimeters with flipped `Y` (`V(p) = FVector(p.x, -p.y, p.z) * 100`) and interpolates between the previous physics step (`A`) and current step (`B`) using the leftover accumulator fraction `Acc / dt`, ensuring jitter-free rendering at arbitrary display frame rates.

## Split-grip braking

Local road grip is multiplied by `1 − 0.36 × Wetness` at each tyre. AI speed planning uses the lower grip at offsets of ±0.7 m from each candidate line.

[Measure braking on a half-wet straight](/guide/articles/v1.1.0-split-grip)

## Tyre pressure

The constant-volume gas estimate uses 101.325 kPa atmospheric pressure. Core temperature is bounded to −60 to 200°C and the result to 20–600 kPa. The assumed friction multiplier is `max(0.75, 1 − 0.15 × ((GaugeKPa − 240) / 100)²)`. Forces use the core temperature before each step’s thermal update, while telemetry uses the updated value.

[Separate temperature effects from pressure effects](/guide/articles/v1.2.0-tyre-pressure)

## Brake heat and fade

Braking work uses the torque and angular displacement until lock. Assumptions include 4,000 J/K per rotor, 20°C ambient and cooling conductance `18 + 2 × min(|forward speed|, 100)` W/K for speed in m/s. The torque multiplier drops linearly from 1 to 0.5 between 450 and 750°C.

[Test brake heating and cooling independently](/guide/articles/v1.3.0-brake-heat)

## Wind and wake drift

Horizontal wind is uniform. The wake model projects velocity onto the local tangent. No downstream wake contributes at a leader air-relative speed of 6 m/s or less along the track. Offset equals crosswind times the nonnegative gap divided by the along-track air speed. Aerodynamic forces update at 500 Hz and wakes at 100 Hz.

[Measure where the wake moves in a crosswind](/guide/articles/v1.4.0-wind-and-wake)

## Wheel forces and slip

GetCar casts the last solved fx, fy, kap and alp to float alongside normal load. The speed reference is the larger of absolute forward speed and 2.5 m/s. Forces use each wheel’s projected forward and left directions.

[Read individual tyre forces under braking and steering](/guide/articles/v1.5.0-wheel-forces)

## Cornering and braking tests

The standalone test drives six synthetic setups on a flat surface and separately samples one tyre at a fixed load. Optional CSV capture runs entirely inside the test executable.

[Measure lateral force under braking](/guide/articles/v1.6.0-combined-grip)

## Stopping and reversing on slopes

Below 0.5 m/s under braking the solver progressively discounts pitch and roll in the longitudinal contact velocity. Below 0.1 m/s it estimates the spare capacity of each grounded, locked wheel and blends a longitudinal reaction within grip and brake limits to balance gravity along the slope.

[Measuring slip at rest and movement after brake release](/guide/articles/v1.7.0-braking-to-rest)

## Tyre response by distance

Each wheel retains its previous longitudinal and lateral forces in wheel coordinates. For contact travel Δs and relaxation length L, each component closes the fraction `1 − exp(−Δs/L)` of its gap to the steady target. Distance is positive in both directions. The resultant is capped at the current friction budget. Intermediate torque evaluations do not advance the saved state. Losing contact, reaching an absolute body speed of 0.5 m/s or less along the forward axis, re-placement, changing settings or disabling relaxation clears history. A new `Start` restores the disabled default.

[Measure the distance that tyre force takes to build at two speeds](/guide/articles/v1.8.0-tyre-response-distance)

## Wheel grip limits

`GetCar` derives the magnitude from the final force sample after tyre relaxation and static hold. The limit is the coefficient times wheel load. All four values default to zero for absent contact, nonpositive load or invalid input. A zero limit gives a zero fraction. The fraction remains unclamped so an overrun is visible.

[Measure how tyre force recovers after sliding](/guide/articles/v1.9.0-wheel-grip-limits)
