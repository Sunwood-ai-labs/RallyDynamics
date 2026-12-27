// Rally Dynamics の入口。計算の中身は Rally/*.h（UEの型を使わない。sim/ のコンソール版と同じソース）
#pragma once
#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "RallySim.generated.h"
namespace ag{struct Race;}
USTRUCT(BlueprintType) struct FRallyWheel{GENERATED_BODY()
 UPROPERTY(BlueprintReadOnly,Category=Rally)FTransform Pose;          // 車体からの相対
 /** Normal load in newtons at the last physics step. */
 UPROPERTY(BlueprintReadOnly,Category=Rally)float Load=0;
 /** Combined slip normalized by the peak ratios. Not a fraction of available force. */
 UPROPERTY(BlueprintReadOnly,Category=Rally)float Slip=0;
 /** Contact-plane tyre force in newtons, positive along the projected wheel heading. Zero when airborne. */
 UPROPERTY(BlueprintReadOnly,Category=Rally)float LongitudinalForceN=0;
 /** Contact-plane tyre force in newtons, positive to wheel left (normal cross forward in the core). Zero when airborne. */
 UPROPERTY(BlueprintReadOnly,Category=Rally)float LateralForceN=0;
 /** (Tread speed - forward speed) / max(abs(forward speed), 2.5 m/s). Dimensionless. */
 UPROPERTY(BlueprintReadOnly,Category=Rally)float LongitudinalSlipRatio=0;
 /** Negative leftward speed / max(abs(forward speed), 2.5 m/s). Dimensionless, not an angle. */
 UPROPERTY(BlueprintReadOnly,Category=Rally)float LateralSlipRatio=0;
 UPROPERTY(BlueprintReadOnly,Category=Rally)float SurfaceTemp=0;UPROPERTY(BlueprintReadOnly,Category=Rally)float CoreTemp=0;
 UPROPERTY(BlueprintReadOnly,Category=Rally)float BrakeTempC=20;
 UPROPERTY(BlueprintReadOnly,Category=Rally)float BrakeTorqueScale=1;
 UPROPERTY(BlueprintReadOnly,Category=Rally)float Wetness=0;
 UPROPERTY(BlueprintReadOnly,Category=Rally)bool bPressureEnabled=false;
 UPROPERTY(BlueprintReadOnly,Category=Rally)float ColdGaugeKPa=0;
 UPROPERTY(BlueprintReadOnly,Category=Rally)float ReferenceTempC=0;
 UPROPERTY(BlueprintReadOnly,Category=Rally)float GaugeKPa=0;
 UPROPERTY(BlueprintReadOnly,Category=Rally)float PressureGripScale=1;
 UPROPERTY(BlueprintReadOnly,Category=Rally)float Wear=0;UPROPERTY(BlueprintReadOnly,Category=Rally)float Compression=0;UPROPERTY(BlueprintReadOnly,Category=Rally)float Grip=0;UPROPERTY(BlueprintReadOnly,Category=Rally)float SlipPower=0;UPROPERTY(BlueprintReadOnly,Category=Rally)FVector Contact=FVector::ZeroVector;UPROPERTY(BlueprintReadOnly,Category=Rally)FVector Normal=FVector::UpVector;UPROPERTY(BlueprintReadOnly,Category=Rally)bool bGrounded=false;
 /** Effective tyre friction coefficient at the last physics step. All four force-budget outputs are zero without a valid loaded contact. */
 UPROPERTY(BlueprintReadOnly,Category=Rally)float FrictionCoefficient=0;
 /** Available contact-plane force in newtons (effective coefficient times normal load). */
 UPROPERTY(BlueprintReadOnly,Category=Rally)float ForceLimitN=0;
 /** Magnitude of the final longitudinal and lateral tyre forces in newtons. */
 UPROPERTY(BlueprintReadOnly,Category=Rally)float CombinedForceN=0;
 /** Combined force divided by the limit. Unclamped. Zero if the limit is zero. */
 UPROPERTY(BlueprintReadOnly,Category=Rally)float ForceUtilization=0;
};
USTRUCT(BlueprintType) struct FRallyCar{GENERATED_BODY()
 /** Optional per-car tyre response, in metres of contact travel. */
 UPROPERTY(BlueprintReadOnly,Category=Rally)bool bTyreRelaxationEnabled=false;
 UPROPERTY(BlueprintReadOnly,Category=Rally)float LongitudinalRelaxationM=.35f;
 UPROPERTY(BlueprintReadOnly,Category=Rally)float LateralRelaxationM=.60f;
 /** World velocity relative to air, in UE axes and metres per second. */
 UPROPERTY(BlueprintReadOnly,Category=Rally)FVector RelativeAirVelocityMps=FVector::ZeroVector;
 UPROPERTY(BlueprintReadOnly,Category=Rally)float DragNewtons=0;
 /** Positive towards track right, measured at the most recent wake update. */
 UPROPERTY(BlueprintReadOnly,Category=Rally)float WakeShiftRightM=0;
 UPROPERTY(BlueprintReadOnly,Category=Rally)FTransform Body;
 /** FL, FR, RL, RR. Forces and slip are sampled together, independent of render interpolation. */
 UPROPERTY(BlueprintReadOnly,Category=Rally)TArray<FRallyWheel> Wheels;
 UPROPERTY(BlueprintReadOnly,Category=Rally)FString Name;UPROPERTY(BlueprintReadOnly,Category=Rally)FVector G=FVector::ZeroVector;
 UPROPERTY(BlueprintReadOnly,Category=Rally)float SpeedKmh=0;UPROPERTY(BlueprintReadOnly,Category=Rally)float Rpm=0;UPROPERTY(BlueprintReadOnly,Category=Rally)int32 Gear=1;UPROPERTY(BlueprintReadOnly,Category=Rally)float Progress=0;UPROPERTY(BlueprintReadOnly,Category=Rally)int32 Place=0;
 UPROPERTY(BlueprintReadOnly,Category=Rally)float Throttle=0;UPROPERTY(BlueprintReadOnly,Category=Rally)float Brake=0;UPROPERTY(BlueprintReadOnly,Category=Rally)float Steer=0;UPROPERTY(BlueprintReadOnly,Category=Rally)float WakeDrag=0;UPROPERTY(BlueprintReadOnly,Category=Rally)float WakeFront=0;UPROPERTY(BlueprintReadOnly,Category=Rally)float DownFront=0;UPROPERTY(BlueprintReadOnly,Category=Rally)float DownRear=0;UPROPERTY(BlueprintReadOnly,Category=Rally)FString State;};
UCLASS(BlueprintType) class RALLYDYNAMICS_API URallySim:public UObject{GENERATED_BODY()
public:
 URallySim();virtual ~URallySim();
 UFUNCTION(BlueprintCallable,Category=Rally)bool Load(const FString&Directory);                 // cars.txt と track.bin のフォルダ
 UFUNCTION(BlueprintCallable,Category=Rally)void Start(int32 Seed,int32 PlayerCar=-1,float WearRate=4);
 /** Horizontal wind towards world XY (m/s). Rejects nonfinite values and speeds over 100 m/s. */
 UFUNCTION(BlueprintCallable,Category=Rally)bool SetWindMps(FVector2D WindMps);
 UFUNCTION(BlueprintPure,Category=Rally)FVector2D GetWindMps()const;
 /** Off by default. Disabling resets all rotor temperatures to 20 degrees C. */
 UFUNCTION(BlueprintCallable,Category=Rally)void SetBrakeThermalsEnabled(bool bEnabled);
 /** Call after Start. Wheel indices are FL, FR, RL, RR. Invalid settings leave the wheel unchanged. */
 UFUNCTION(BlueprintCallable,Category=Rally)
 bool SetTyrePressure(int32 CarIndex,int32 WheelIndex,bool bEnabled,float ColdGaugeKPa=200.f,float ReferenceTempC=20.f);
 /** After Start, configure all four tyres of one car. Both lengths must be finite and positive.
  * Repositioning clears force history. A new Start restores the disabled default. */
 UFUNCTION(BlueprintCallable,Category=Rally)
 bool SetTyreRelaxation(int32 CarIndex,bool bEnabled,float LongitudinalM=0.35f,float LateralM=0.60f);
 UFUNCTION(BlueprintCallable,Category=Rally)void Advance(float Seconds);                         // 固定刻み。余りは次へ持ち越す
 UFUNCTION(BlueprintCallable,Category=Rally)void SetPlayerInput(float Throttle,float Brake,float Steer,bool bHand);
 UFUNCTION(BlueprintCallable,Category=Rally)void SetWetness(float FromM,float ToM,float Amount);
 /** Road coordinates in metres, left positive. Amount ranges from 0 to 1. */
 UFUNCTION(BlueprintCallable,Category=Rally)bool AddWetStrip(float FromM,float ToM,float CenterM,float HalfWidthM,float Amount);
 UFUNCTION(BlueprintCallable,Category=Rally)void ClearWetness();
 UFUNCTION(BlueprintPure,Category=Rally)int32 NumCars()const;UFUNCTION(BlueprintPure,Category=Rally)FRallyCar GetCar(int32 Index)const;UFUNCTION(BlueprintPure,Category=Rally)bool IsOver()const;
 void Snap();              // 1刻み前の姿勢を残す（描画は2つの間をつなぐ）
 FTransform BodyPose(int32 i)const;FTransform WheelPose(int32 i,int32 w,bool bSpin=true)const;   // 描画用（補間済み、UEの単位）
 ag::Race*R=nullptr;double Acc=0;
private:
 bool bBrakeThermalsEnabled=false;
 struct FPose{FVector P;FQuat Q;double x[4],spin[4],steer;};TArray<FPose>A,B;FPose Take(int32 i)const;
};
