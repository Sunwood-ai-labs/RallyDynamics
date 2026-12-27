// Include after RallySim.h in a host test module.
// Use tests/ue/fixture.py to generate the two-car flat track.
#include "UObject/UnrealType.h"
static bool CheckTyreRelaxation(const FString& Fixture)
{
    const auto* Function=URallySim::StaticClass()->FindFunctionByName(TEXT("SetTyreRelaxation"));
    if (!Function || !Function->HasAnyFunctionFlags(FUNC_BlueprintCallable)) return false;
    const auto* Enabled=FindFProperty<FBoolProperty>(FRallyCar::StaticStruct(),TEXT("bTyreRelaxationEnabled"));
    if (!Enabled || !Enabled->HasAllPropertyFlags(CPF_BlueprintVisible|CPF_BlueprintReadOnly)) return false;
    for (const TCHAR* Name : {TEXT("LongitudinalRelaxationM"),TEXT("LateralRelaxationM")}) {
        const auto* Field=FindFProperty<FFloatProperty>(FRallyCar::StaticStruct(),FName(Name));
        if (!Field || !Field->HasAllPropertyFlags(CPF_BlueprintVisible|CPF_BlueprintReadOnly)) return false;
    }
    auto* Sim=NewObject<URallySim>();
    auto* Baseline=NewObject<URallySim>();
    for (auto* Test : {Sim,Baseline}) {
        if (!Test->Load(Fixture)) return false;
        Test->Start(47,0,1);
        if (Test->NumCars()!=2 || Test->GetCar(0).bTyreRelaxationEnabled) return false;
    }
    if (Sim->SetTyreRelaxation(-1,true) || Sim->SetTyreRelaxation(2,true)) return false;
    if (!Sim->SetTyreRelaxation(0,true,.35f,.6f) || Sim->SetTyreRelaxation(0,true,0.f,.4f)) return false;
    const auto Readback=Sim->GetCar(0);
    if (!Readback.bTyreRelaxationEnabled || Readback.LongitudinalRelaxationM!=.35f ||
        Readback.LateralRelaxationM!=.6f || Sim->GetCar(1).bTyreRelaxationEnabled) return false;
    bool DifferentForce=false;
    for (int K=1; K<=5000; ++K) {
        for (auto* Test : {Sim,Baseline}) {
            Test->SetPlayerInput(K<4000?.8f:0.f,K<4000?0.f:.5f,K<3200?0.f:K<3500?.045f:K<3800?-.045f:0.f,false);
            Test->Advance(.002f);
        }
        const auto A=Sim->GetCar(0),B=Baseline->GetCar(0);
        if (A.Wheels.Num()!=4 || B.Wheels.Num()!=4) return false;
        if (!FMath::IsFinite(A.Wheels[0].LateralForceN)) return false;
        DifferentForce|=FMath::Abs(A.Wheels[0].LateralForceN-B.Wheels[0].LateralForceN)>.01f;
    }
    if (!DifferentForce || !Sim->SetTyreRelaxation(0,false) || Sim->GetCar(0).bTyreRelaxationEnabled) return false;
    if (!Sim->SetTyreRelaxation(0,true)) return false;
    Sim->Start(47,0,1);
    return !Sim->GetCar(0).bTyreRelaxationEnabled;
}
