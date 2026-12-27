# Blueprint / C++ API リファレンス

Unreal Engine 向けの公開シンボルはすべて `Source/RallyDynamics/Public/RallySim.h` に定義されています。

## `URallySim`（`UObject`, `BlueprintType`）

| メソッド | 公開範囲 | 概要 |
| --- | --- | --- |
| `bool Load(const FString& Directory)` | `BlueprintCallable` | 指定ディレクトリから `cars.txt` と `track.bin` を読み込みます。 |
| `void Start(int32 Seed, int32 PlayerCar = -1, float WearRate = 4)` | `BlueprintCallable` | 乱数シード `Seed` でレースを初期化。`PlayerCar = -1` で全車 AI 観戦モード、`WearRate` で摩耗倍率を指定します。 |
| `void Advance(float Seconds)` | `BlueprintCallable` | `Seconds` を蓄積して固定刻みで物理を進行させ、端数をフレーム間補間に保持します。 |
| `void SetPlayerInput(float Throttle, float Brake, float Steer, bool bHand)` | `BlueprintCallable` | `PlayerCar` に対するプレイヤー操作入力を更新します。 |
| `void SetWetness(float FromM, float ToM, float Amount)` | `BlueprintCallable` | コース上の `FromM`〜`ToM`（m）区間にウェット量（`0..1`）を登録します。 |
| `bool AddWetStrip(float FromM, float ToM, float CenterM, float HalfWidthM, float Amount)` | `BlueprintCallable` | 左を正とする横位置と半幅（m）を使います。有限値、始点 < 終点、半幅 > 0、濡れ具合0〜1が条件です。不正なら変更せずに false を返します。 |
| `void ClearWetness()` | `BlueprintCallable` | 全幅と部分幅の両方の設定を消します。接地点の値は次の物理計算で更新されます。 |
| `bool SetTyrePressure(int32 CarIndex, int32 WheelIndex, bool bEnabled, float ColdGaugeKPa = 200, float ReferenceTempC = 20)` | `BlueprintCallable` | Start後に1輪を選択。左前、右前、左後、右後の順に0〜3。オンにする場合は80〜350 kPa、−40〜80°C。オフにしても値を保持。再スタートでリセット。 |
| `void SetBrakeThermalsEnabled(bool bEnabled)` | `BlueprintCallable` | 全車に適用。既定はオフ。Startの前後で変更でき、再スタート時も有効状態を維持します。オフにするか再スタートすると20°Cに戻ります。 |
| `bool SetWindMps(FVector2D WindMps)` | `BlueprintCallable` | 空気が向かうUEワールドXY方向をm/sで指定。非有限値、長さが100 m/sを超えるベクトルは拒否します。初期値はゼロで、Start後も保持します。 |
| `FVector2D GetWindMps() const` | `BlueprintPure` | 設定した水平風を同じ軸・単位で返します。 |
| `bool SetTyreRelaxation(int32 CarIndex, bool bEnabled, float LongitudinalM = 0.35, float LateralM = 0.60)` | `BlueprintCallable` | `Start` の後に車ごとの応答を設定します。車両番号が無効、緩和長が非正または非有限の場合は設定を維持して `false` を返します。 |
| `int32 NumCars() const` | `BlueprintPure` | 読み込まれている車両台数を返します。 |
| `FRallyCar GetCar(int32 Index) const` | `BlueprintPure` | 指定車両の補間済み姿勢と全テレメトリを返します。 |
| `bool IsOver() const` | `BlueprintPure` | レース終了時に `true` を返します。 |
| `FTransform BodyPose(int32 Index) const` | C++ | UE 座標系での補間済み車体トランスフォームを返します。 |
| `FTransform WheelPose(int32 Index, int32 Wheel, bool bSpin = true) const` | C++ | 車体相対の補間済みホイールトランスフォームを返します（`0=FL, 1=FR, 2=RL, 3=RR`）。 |

## `FRallyCar`（`BlueprintType`）

| プロパティ | 型 | 概要 |
| --- | --- | --- |
| `Body` | `FTransform` | 補間済み車体ワールドトランスフォーム |
| `Wheels` | `TArray<FRallyWheel>` | 4輪分のホイールテレメトリ（`FL, FR, RL, RR`） |
| `RelativeAirVelocityMps` | `FVector` | 直近の物理計算時の車両速度から風速を引いたベクトル。UEワールド軸、m/s。 |
| `DragNewtons` | `float` | 直近の物理計算時の抗力の大きさ（N）。 |
| `WakeShiftRightM` | `float` | 直近の後流計算で最も強く作用した後流の横ずれ。コース右が正、単位はm。影響がなければ0。 |
| `bTyreRelaxationEnabled` | `bool` | 現在のレースでその車の応答遅れが有効かどうか |
| `LongitudinalRelaxationM` | `float` | 縦方向の緩和長（m） |
| `LateralRelaxationM` | `float` | 横方向の緩和長（m） |
| `Name` | `FString` | `cars.txt` に定義された車両名 |
| `G` | `FVector` | 前後・横・上下の加速度（G） |
| `SpeedKmh` | `float` | 車速（km/h） |
| `Rpm` / `Gear` | `float` / `int32` | エンジン回転数・現在ギア |
| `Progress` / `Place` | `float` / `int32` | コース進行距離（m）・順位（1始まり） |
| `Throttle` / `Brake` / `Steer` | `float` | 現在の操作入力 |
| `WakeDrag` / `WakeFront` | `float` | 後流による空気抵抗低減・フロントダウンフォース変化 |
| `DownFront` / `DownRear` | `float` | 前後ダウンフォース |
| `State` | `FString` | 現在の AI 状態ラベル |

## `FRallyWheel`（`BlueprintType`）

| プロパティ | 型 | 概要 |
| --- | --- | --- |
| `Pose` | `FTransform` | 車体相対のホイールトランスフォーム |
| `Load` | `float` | 接地垂直荷重（N） |
| `Slip` | `float` | 複合スリップ使用率 |
| `SurfaceTemp` / `CoreTemp` | `float` | 2層タイヤ表面温度・内部温度（°C） |
| `Wetness` | `float` | 接地点の濡れ具合（0〜1）。重なったときは最大値。 |
| `bPressureEnabled` | `bool` | 内圧による摩擦補正の有効状態。既定は無効。 |
| `ColdGaugeKPa` | `float` | 冷間ゲージ圧（kPa）。 |
| `ReferenceTempC` | `float` | 冷間内圧の基準温度（°C）。 |
| `GaugeKPa` | `float` | コア温度に基づく推定ゲージ圧（kPa）。 |
| `PressureGripScale` | `float` | タイヤ摩擦係数の補正倍率。無効時は1。 |
| `BrakeTempC` | `float` | 各ローターの温度（°C）。 |
| `BrakeTorqueScale` | `float` | 次の制動計算に使うトルク倍率。0.5〜1、無効時は1。 |
| `LongitudinalForceN` | `float` | 接地面のタイヤ縦力（N）。車輪の前方が正。 |
| `LateralForceN` | `float` | 接地面のタイヤ横力（N）。車輪の左方が正。 |
| `LongitudinalSlipRatio` | `float` | 周速と前進速度の差を速度基準で割った値。無次元。 |
| `LateralSlipRatio` | `float` | 左向き速度の符号を反転し、速度基準で割った値。無次元。 |
| `FrictionCoefficient` | `float` | 接地中の実効摩擦係数。 |
| `ForceLimitN` | `float` | 摩擦係数と荷重の積（N）。 |
| `CombinedForceN` | `float` | 前後力と横力の合力の大きさ（N）。 |
| `ForceUtilization` | `float` | 合力を上限で割った比。上限ゼロでは0。1を超えた値もそのまま返します。 |
| `Wear` | `float` | タイヤ摩耗状態 |
| `Compression` | `float` | サスペンション伸縮量（m） |
| `Grip` / `SlipPower` | `float` | 実効路面グリップ・スリップ発熱仕事率 |
| `Contact` / `Normal` / `bGrounded` | `FVector` / `FVector` / `bool` | 接地点ワールド座標・路面法線・接地フラグ |
