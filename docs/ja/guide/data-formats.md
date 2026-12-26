# データ形式（`cars.txt` & `track.bin`）

`RallyDynamics` は完全にデータ駆動です。`cars.txt` と `track.bin` を格納したフォルダパスを `URallySim::Load(Directory)` に渡して初期化します。

## `cars.txt`

`Source/RallyDynamics/Public/Rally/spec.h` で読み込まれる `key=value` 形式のテキストファイルです。`#` 始まりの行はコメントとして無視されます。`car` 行と `driver` 行は同じ台数分ペアで定義します。

```text
car SHIRANAMI mass=1240 cgx=0.05 cgz=0.45 wb=2.62 trF=1.58 trR=1.60 rF=0.33 rR=0.33 kW=280 Nm=420 redline=8200 gears=3.4,2.3,1.7,1.3,1.0,0.82 fd=4.1 driveF=0.0 cd=0.36 clF=0.55 clR=0.95 mu=1.22
driver SHIRANAMI aggr=0.72 defend=0.65 nerve=0.97 precise=0.88 patience=5.5 smooth=0.78
```

### 主なパラメータ群（`car`）

- **質量・ジオメトリ**: `mass`, `cgx`, `cgz`, `Iz`, `wb`, `trF`, `trR`, `rF`, `rR`, `front`, `rear`, `half`, `top`
- **パワートレイン**: `kW`, `rpmP`, `Nm`, `rpmT0`, `rpmT1`, `redline`, `gears`（カンマ区切り）, `fd`, `eff`, `shift`, `lag`, `driveF`, `lock`
- **空力**: `area`, `cd`, `clF`, `clR`, `hcp`, `ride`, `hGain`
- **タイヤ・ブレーキ**: `mu`, `muF`, `muR`, `brakeF`, `brakeG`, `maxSteer`
- **サスペンション**: `hzF`, `hzR`, `zb`, `zr`, `arbF`, `arbR`, `bump`, `droop`, `mus`, `kt`, `camGain`, `cam0`

### AI 性格パラメータ（`driver`）

`aggr`, `defend`, `nerve`, `precise`, `patience`, `smooth`

## `track.bin`（`ATK1` バイナリ形式）

`Source/RallyDynamics/Public/Rally/track.h` で読み込まれます：

1. **ヘッダ**:
   - マジックバイト: `"ATK1"`（4バイト）
   - `int32 n, m` — 進行方向サンプル数 `n`（1m 間隔）と横方向グリッド数 `m`
   - `float off0, doff` — 横方向開始オフセット（m）とグリッド刻み（m）
2. **中心線レコード**（`n` 件）:
   - `float` × 9: `P.x, P.y, P.z, tx, ty, W, limL, limR, SW`
   - `int32` × 1: `st`
   - `uint8` × 4: `kind[0], kind[1]`（＋予約2バイト）
3. **2次元グリッド**（各 `n * m` 要素）:
   - `float H[n * m]` — 標高グリッド（m）
   - `uint8 G[n * m]` — 摩擦係数マップ（`0..200`、実効値 `grip = G / 200.0`）
   - `uint8 Sh[n * m]` *（任意）* — 日陰マップ（`> 127` を日陰として判定）
