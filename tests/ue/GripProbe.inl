// Include after RallySim.h in a UE test module. Use the fixture.py directory.
#include "UObject/UnrealType.h"
#include <cmath>
#include <limits>
THIRD_PARTY_INCLUDES_START
#pragma warning(push)
#pragma warning(disable:4244 4267 4305 4456 4457 4458 4459 4996 4834 4702 4701 4703)
#include "Rally/race.h"
#pragma warning(pop)
THIRD_PARTY_INCLUDES_END

static bool CheckWheelGrip(const FString& Folder)
{
    for (const TCHAR* Name : {TEXT("FrictionCoefficient"),TEXT("ForceLimitN"),
                              TEXT("CombinedForceN"),TEXT("ForceUtilization")}) {
        const auto* Field=FindFProperty<FFloatProperty>(FRallyWheel::StaticStruct(),FName(Name));
        if (!Field || !Field->HasAllPropertyFlags(CPF_BlueprintVisible|CPF_BlueprintReadOnly)) return false;
    }
    auto* Sim=NewObject<URallySim>();
    if (!Sim->Load(Folder)) return false;
    const auto Zero=[](const FRallyWheel& W) {
        return W.FrictionCoefficient==0 && W.ForceLimitN==0 && W.CombinedForceN==0 && W.ForceUtilization==0;
    };
    for (bool Enabled : {false,true}) {
        Sim->Start(47,0,1);
        if (Sim->NumCars()!=2 || !Sim->SetTyreRelaxation(0,Enabled,.35f,.6f)) return false;
        auto& Car=Sim->R->c[0];
        Car.place(Sim->R->t,100.,0.);
        Car.v={25.,0.,0.};
        const auto Initial=Sim->GetCar(0);
        if (Initial.Wheels.Num()!=4 || Initial.bTyreRelaxationEnabled!=Enabled) return false;
        for (int I=0; I<4; ++I) {
            if (!Zero(Initial.Wheels[I])) return false;
            Car.wh[I].om=25./(I<2?Car.sp.rF:Car.sp.rR);
        }
        int Mixed=0, Air=0, Landed=0, Released=0;
        float Peak=0, Coast=0;
        for (int K=1; K<=1000; ++K) {
            Car.in.brake=K<=250?.65:0.;
            Car.in.steer=K<=250?.065:0.;
            if (K==651) Car.p.z+=.30;
            Car.step(Sim->R->t,Sim->R->dt);
            const auto Sample=Sim->GetCar(0);
            if (Sample.Wheels.Num()!=4) return false;
            for (int I=0; I<4; ++I) {
                const auto& A=Car.wh[I];
                const auto& W=Sample.Wheels[I];
                if (W.bGrounded!=A.hit || W.Load!=float(A.fz) || W.Slip!=float(A.use) ||
                    W.Grip!=float(A.grip) || W.LongitudinalForceN!=float(A.fx) ||
                    W.LateralForceN!=float(A.fy)) return false;
                if (!A.hit || A.fz<=0) {
                    if (!Zero(W)) return false;
                    if (K>=651) ++Air;
                    continue;
                }
                const double Limit=A.mu*A.fz, Force=std::hypot(A.fx,A.fy);
                if (!(Limit>0) || !FMath::IsFinite(Force) || Force>Limit*1.00001 ||
                    W.FrictionCoefficient!=float(A.mu) || W.ForceLimitN!=float(Limit) ||
                    W.CombinedForceN!=float(Force) || W.ForceUtilization!=float(Force/Limit)) return false;
                if (K<=250) {
                    if (std::abs(A.fx)>100 && std::abs(A.fy)>100) ++Mixed;
                    if (W.ForceUtilization>Peak) Peak=W.ForceUtilization;
                }
                if (K>=500 && K<=620) {
                    ++Released;
                    if (W.ForceUtilization>Coast) Coast=W.ForceUtilization;
                }
                if (K>651 && Air>0) ++Landed;
            }
        }
        UE_LOG(LogTemp,Display,TEXT("RD_GRIP relaxation=%d mixed=%d peak=%.8f released=%d coastMax=%.8f air=%d landed=%d"),
               int(Enabled),Mixed,Peak,Released,Coast,Air,Landed);
        if (!Mixed || Peak<.7f || Released!=484 || Coast>=Peak || !Air || !Landed) return false;
    }
    // Inject readback-only edge cases after the driving trials. Never step these values.
    auto& Wheel=Sim->R->c[0].wh[0];
    const auto Saved=Wheel;
    const auto Read=[&]() { return Sim->GetCar(0).Wheels[0]; };
    Wheel.hit=true; Wheel.fz=5000; Wheel.mu=.8; Wheel.fx=3000; Wheel.fy=4000;
    const auto Over=Read();
    bool Ok=Over.FrictionCoefficient==.8f && Over.ForceLimitN==4000 &&
            Over.CombinedForceN==5000 && Over.ForceUtilization==1.25f;
    Wheel.hit=false; Ok&=Zero(Read());
    Wheel.hit=true; Wheel.fz=0; Ok&=Zero(Read());
    Wheel.fz=5000; Wheel.mu=0; Wheel.fx=Wheel.fy=0; Ok&=Zero(Read());
    Wheel.mu=std::numeric_limits<double>::quiet_NaN(); Ok&=Zero(Read());
    Wheel.mu=1.e39; Ok&=Zero(Read());
    Wheel.mu=.8; Wheel.fx=std::numeric_limits<double>::infinity(); Ok&=Zero(Read());
    Wheel=Saved;
    return Ok;
}
