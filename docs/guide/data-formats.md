# Data Formats (`cars.txt` & `track.bin`)

`RallyDynamics` is completely data-driven. Pass a folder containing `cars.txt` and `track.bin` to `URallySim::Load(Directory)`.

## `cars.txt`

Plain-text key-value records parsed by `Source/RallyDynamics/Public/Rally/spec.h`. Lines starting with `#` are ignored. Every `car` entry must be paired with a `driver` entry (equal count).

```text
car SHIRANAMI mass=1240 cgx=0.05 cgz=0.45 wb=2.62 trF=1.58 trR=1.60 rF=0.33 rR=0.33 kW=280 Nm=420 redline=8200 gears=3.4,2.3,1.7,1.3,1.0,0.82 fd=4.1 driveF=0.0 cd=0.36 clF=0.55 clR=0.95 mu=1.22
driver SHIRANAMI aggr=0.72 defend=0.65 nerve=0.97 precise=0.88 patience=5.5 smooth=0.78
```

### Key Parameter Groups (`car`)

- **Mass & Geometry**: `mass`, `cgx`, `cgz`, `Iz`, `wb`, `trF`, `trR`, `rF`, `rR`, `front`, `rear`, `half`, `top`
- **Powertrain**: `kW`, `rpmP`, `Nm`, `rpmT0`, `rpmT1`, `redline`, `gears` (comma-separated), `fd`, `eff`, `shift`, `lag`, `driveF`, `lock`
- **Aerodynamics**: `area`, `cd`, `clF`, `clR`, `hcp`, `ride`, `hGain`
- **Tyres & Brakes**: `mu`, `muF`, `muR`, `brakeF`, `brakeG`, `maxSteer`
- **Suspension**: `hzF`, `hzR`, `zb`, `zr`, `arbF`, `arbR`, `bump`, `droop`, `mus`, `kt`, `camGain`, `cam0`

### AI Persona Parameters (`driver`)

`aggr`, `defend`, `nerve`, `precise`, `patience`, `smooth`.

## `track.bin` (`ATK1` Binary Format)

Parsed by `Source/RallyDynamics/Public/Rally/track.h`:

1. **Header**:
   - Magic bytes: `"ATK1"` (4 bytes)
   - `int32 n, m` — longitudinal samples `n` (1 m spacing) and lateral grid samples `m`
   - `float off0, doff` — lateral start offset (m) and step (m)
2. **Centerline Records** (`n` entries):
   - 9 floats: `P.x, P.y, P.z, tx, ty, W, limL, limR, SW`
   - 1 `int32`: `st`
   - 4 `uint8`: `kind[0], kind[1]` (plus 2 reserved bytes)
3. **2D Grids** (`n * m` elements each):
   - `float H[n * m]` — elevation grid (m)
   - `uint8 G[n * m]` — friction multiplier encoded as `0..200` (`grip = G / 200.0`)
   - `uint8 Sh[n * m]` *(optional)* — shade mask (`> 127` indicates shaded road)
