# Blueprint & C++ API Reference

All Unreal-facing symbols are declared in `Source/RallyDynamics/Public/RallySim.h`.

## `URallySim` (`UObject`, `BlueprintType`)

| Method | Exposure | Description |
| --- | --- | --- |
| `bool Load(const FString& Directory)` | `BlueprintCallable` | Loads `cars.txt` and `track.bin` from `Directory`. |
| `void Start(int32 Seed, int32 PlayerCar = -1, float WearRate = 4)` | `BlueprintCallable` | Resets the race with random seed `Seed`. Set `PlayerCar = -1` for an all-AI race. `WearRate` scales tyre wear speed. |
| `void Advance(float Seconds)` | `BlueprintCallable` | Accumulates `Seconds` and advances fixed-timestep physics steps; keeps remainder for smooth pose interpolation. |
| `void SetPlayerInput(float Throttle, float Brake, float Steer, bool bHand)` | `BlueprintCallable` | Updates human driver inputs for the active `PlayerCar`. |
| `void SetWetness(float FromM, float ToM, float Amount)` | `BlueprintCallable` | Registers a wet road zone between `FromM` and `ToM` meters along the track (`Amount` in `0..1`). |
| `bool AddWetStrip(float FromM, float ToM, float CenterM, float HalfWidthM, float Amount)` | `BlueprintCallable` | Left-positive centre and half-width in metres. Requires finite inputs, increasing distances, positive half-width and an amount in 0–1. Returns false without changes for invalid input. |
| `void ClearWetness()` | `BlueprintCallable` | Clears full-width and partial zones. Wheel readings update on the next physics step. |
| `bool SetTyrePressure(int32 CarIndex, int32 WheelIndex, bool bEnabled, float ColdGaugeKPa = 200, float ReferenceTempC = 20)` | `BlueprintCallable` | Call after Start. Wheels 0–3 are FL, FR, RL, RR. Enable with 80–350 kPa and −40 to 80°C. Disabling preserves settings until restart. |
| `void SetBrakeThermalsEnabled(bool bEnabled)` | `BlueprintCallable` | All cars, off by default. Call before or after Start. Restart retains the switch. Disabling or restarting resets rotors to 20°C. |
| `bool SetWindMps(FVector2D WindMps)` | `BlueprintCallable` | Wind towards UE world XY, m/s. Rejects nonfinite values and magnitudes over 100 m/s. Defaults to zero and persists across Start. |
| `FVector2D GetWindMps() const` | `BlueprintPure` | Returns the configured horizontal wind in the same axes and units. |
| `bool SetTyreRelaxation(int32 CarIndex, bool bEnabled, float LongitudinalM = 0.35, float LateralM = 0.60)` | `BlueprintCallable` | Configure one car after `Start`. Invalid car indices, nonpositive lengths and nonfinite lengths return `false` and leave the previous configuration intact. |
| `int32 NumCars() const` | `BlueprintPure` | Returns total number of loaded cars. |
| `FRallyCar GetCar(int32 Index) const` | `BlueprintPure` | Returns interpolated pose and full telemetry for car `Index`. |
| `bool IsOver() const` | `BlueprintPure` | Returns `true` when the race has finished. |
| `FTransform BodyPose(int32 Index) const` | C++ | Returns interpolated body transform in UE coordinates. |
| `FTransform WheelPose(int32 Index, int32 Wheel, bool bSpin = true) const` | C++ | Returns interpolated wheel transform relative to body (`0=FL, 1=FR, 2=RL, 3=RR`). |

## `FRallyCar` (`BlueprintType`)

| Property | Type | Description |
| --- | --- | --- |
| `Body` | `FTransform` | Interpolated world transform of the car body |
| `Wheels` | `TArray<FRallyWheel>` | 4-element wheel telemetry array (`FL, FR, RL, RR`) |
| `RelativeAirVelocityMps` | `FVector` | Last physics sample of ground velocity minus wind, world axes, m/s. |
| `DragNewtons` | `float` | Drag magnitude in N at the last physics step. |
| `WakeShiftRightM` | `float` | Offset of the strongest contributing wake at the last wake update, positive to track right in m. Zero if none. |
| `bTyreRelaxationEnabled` | `bool` | Whether this car uses distance-based tyre response in the current race |
| `LongitudinalRelaxationM` | `float` | Longitudinal relaxation length (m) |
| `LateralRelaxationM` | `float` | Lateral relaxation length (m) |
| `Name` | `FString` | Car identifier from `cars.txt` |
| `G` | `FVector` | Longitudinal, lateral, and vertical acceleration in G |
| `SpeedKmh` | `float` | Vehicle speed in km/h |
| `Rpm` / `Gear` | `float` / `int32` | Engine RPM and current gear |
| `Progress` / `Place` | `float` / `int32` | Distance along track (m) and 1-based race rank |
| `Throttle` / `Brake` / `Steer` | `float` | Active control inputs |
| `WakeDrag` / `WakeFront` | `float` | Slipstream drag reduction and front downforce wake factor |
| `DownFront` / `DownRear` | `float` | Front and rear aerodynamic downforce |
| `State` | `FString` | Current AI state label |

## `FRallyWheel` (`BlueprintType`)

| Property | Type | Description |
| --- | --- | --- |
| `Pose` | `FTransform` | Wheel transform relative to car body |
| `Load` | `float` | Vertical tyre load (N) |
| `Slip` | `float` | Combined slip utilization |
| `SurfaceTemp` / `CoreTemp` | `float` | Two-layer tyre surface and core temperatures (°C) |
| `Wetness` | `float` | Wetness at the wheel sample, 0–1. Overlaps take the maximum. |
| `bPressureEnabled` | `bool` | Pressure correction flag, off by default. |
| `ColdGaugeKPa` | `float` | Cold gauge pressure in kPa. |
| `ReferenceTempC` | `float` | Reference temperature in °C. |
| `GaugeKPa` | `float` | Gauge pressure estimate at the current core temperature in kPa. |
| `PressureGripScale` | `float` | Tyre friction multiplier. Equals 1 when disabled. |
| `BrakeTempC` | `float` | Rotor temperature in °C. |
| `BrakeTorqueScale` | `float` | Next-step brake torque multiplier, 0.5–1. Equals 1 when off. |
| `LongitudinalForceN` | `float` | Tyre force in N along the wheel heading projected onto the road. Forward positive. |
| `LateralForceN` | `float` | Contact-plane lateral tyre force in N. Left positive. |
| `LongitudinalSlipRatio` | `float` | Tread speed minus forward speed, divided by the speed reference. Dimensionless. |
| `LateralSlipRatio` | `float` | Negative leftward speed divided by the speed reference. Dimensionless. |
| `FrictionCoefficient` | `float` | Effective friction coefficient at the contact. |
| `ForceLimitN` | `float` | Coefficient times wheel load, in N. |
| `CombinedForceN` | `float` | Magnitude of the longitudinal and lateral forces, in N. |
| `ForceUtilization` | `float` | Force magnitude divided by the limit. Zero for a zero limit. Values above one remain visible. |
| `Wear` | `float` | Tyre wear state |
| `Compression` | `float` | Suspension compression (m) |
| `Grip` / `SlipPower` | `float` | Effective surface grip and slip heat generation |
| `Contact` / `Normal` / `bGrounded` | `FVector` / `FVector` / `bool` | World contact point, surface normal, and ground contact flag |
