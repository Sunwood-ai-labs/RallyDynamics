// Include in a UE test module after RallySim.h. Define RD_PRE15 for the v1.4.0 ZIP.
THIRD_PARTY_INCLUDES_START
#pragma warning(push)
#pragma warning(disable:4244 4267 4305 4456 4457 4458 4459 4996 4834 4702 4701 4703)
#include "Rally/race.h"
#pragma warning(pop)
THIRD_PARTY_INCLUDES_END
#include "Misc/FileHelper.h"

static bool CheckWheelSamples(const FString& Fixture, const FString& Output)
{
    auto* Sim = NewObject<URallySim>();
    auto* Control = NewObject<URallySim>();
    if (!Sim->Load(Fixture) || !Control->Load(Fixture)) return false;
#ifndef RD_PRE15
    for (const TCHAR* Name : {TEXT("LongitudinalForceN"), TEXT("LateralForceN"),
                              TEXT("LongitudinalSlipRatio"), TEXT("LateralSlipRatio")}) {
        const auto* Field = FindFProperty<FFloatProperty>(FRallyWheel::StaticStruct(), FName(Name));
        if (!Field || !Field->HasAllPropertyFlags(CPF_BlueprintVisible | CPF_BlueprintReadOnly)) return false;
    }
#endif
    Sim->Start(47,0,1);
    Control->Start(47,0,1);
    Sim->Advance(4.f);
    Control->Advance(4.f);
    for (int K=1; K<=1000; ++K) {
        for (auto* Test : {Sim, Control}) {
            Test->SetPlayerInput(K<800 ? 1.f : 0.f, K<800 ? 0.f : .5f, K<500 ? .1f : -.1f, false);
            Test->Advance(.002f);
            if (Test->R->tick!=2000+K) return false;
        }
        if (Sim->GetCar(0).Wheels.Num()!=4) return false;
        const auto& A=Sim->R->c[0];
        const auto& B=Control->R->c[0];
        if (A.p.x!=B.p.x || A.p.y!=B.p.y || A.p.z!=B.p.z ||
            A.v.x!=B.v.x || A.v.y!=B.v.y || A.v.z!=B.v.z) return false;
        for (int I=0; I<4; ++I) {
            if (A.wh[I].om!=B.wh[I].om || A.wh[I].spin!=B.wh[I].spin) return false;
        }
    }
    if (Sim->R->c[0].speed()<1.) return false;
    UE_LOG(LogTemp, Display, TEXT("RD_PROBE wheel read/control 1000 steps exact; final speed %.6f m/s"),Sim->R->c[0].speed());

    // Drive one vehicle directly to impose a constant road-wheel angle without steering assistance.
    FString Rows=TEXT("case,step,time_s,wheel,grounded,fx_n,fy_n,fz_n,kappa,lateral,slip,speed_kmh,core_fx,core_fy,core_fz,core_k,core_a,core_s,x,y,z,vx,vy,vz,omega,spin\n");
    const TCHAR* Wheels[]={TEXT("FL"),TEXT("FR"),TEXT("RL"),TEXT("RR")};
    const TCHAR* Cases[]={TEXT("straight"),TEXT("brake"),TEXT("left"),TEXT("right"),TEXT("lift")};
    for (int Test=0; Test<5; ++Test) {
        Sim->Start(47,0,1);
        auto& C=Sim->R->c[0];
        C.place(Sim->R->t,100.,0.);
        C.v={25.,0.,0.};
        for (int I=0; I<4; ++I) C.wh[I].om=25./(I<2 ? C.sp.rF : C.sp.rR);
        C.in.throttle=Test==0 ? .6 : 0.;
        C.in.brake=Test==1 ? .8 : 0.;
        C.in.steer=Test==2 ? .03 : Test==3 ? -.03 : 0.;
        for (int K=1; K<=1000; ++K) {
            if (Test==4 && K==251) C.p.z+=.20;
            C.step(Sim->R->t,Sim->R->dt);
            const auto Sample=Sim->GetCar(0);
            if (Sample.Wheels.Num()!=4) return false;
            for (int I=0; I<4; ++I) {
                const auto& W=Sample.Wheels[I];
                const auto& Ref=C.wh[I];
                if (W.Load!=float(Ref.fz) || W.bGrounded!=Ref.hit || W.Slip!=float(Ref.use)) return false;
                Rows+=FString::Printf(TEXT("%s,%d,%.3f,%s,%d,"),Cases[Test],K,K*Sim->R->dt,Wheels[I],int(W.bGrounded));
#ifdef RD_PRE15
                Rows+=FString::Printf(TEXT(",,%.17g,,,"),double(W.Load));
#else
                if (W.LongitudinalForceN!=float(Ref.fx) || W.LateralForceN!=float(Ref.fy) ||
                    W.LongitudinalSlipRatio!=float(Ref.kap) || W.LateralSlipRatio!=float(Ref.alp)) return false;
                if (!W.bGrounded && (W.LongitudinalForceN!=0 || W.LateralForceN!=0)) return false;
                Rows+=FString::Printf(TEXT("%.17g,%.17g,%.17g,%.17g,%.17g,"),double(W.LongitudinalForceN),
                    double(W.LateralForceN),double(W.Load),double(W.LongitudinalSlipRatio),double(W.LateralSlipRatio));
#endif
                Rows+=FString::Printf(TEXT("%.17g,%.17g,%.17g,%.17g,%.17g,%.17g,%.17g,%.17g,"),
                    double(W.Slip),double(Sample.SpeedKmh),Ref.fx,Ref.fy,Ref.fz,Ref.kap,Ref.alp,Ref.use);
                Rows+=FString::Printf(TEXT("%.17g,%.17g,%.17g,%.17g,%.17g,%.17g,%.17g,%.17g\n"),
                    C.p.x,C.p.y,C.p.z,C.v.x,C.v.y,C.v.z,Ref.om,Ref.spin);
            }
        }
    }
    return FFileHelper::SaveStringToFile(Rows,*Output,FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM);
}
