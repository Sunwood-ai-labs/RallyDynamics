#include "RallySim.h"
#include "Modules/ModuleManager.h"
#include <cfloat>
#include <cmath>
THIRD_PARTY_INCLUDES_START
#pragma warning(push)
#pragma warning(disable:4244 4267 4305 4456 4457 4458 4459 4996 4834 4702 4701 4703)
#include "Rally/race.h"
#pragma warning(pop)
THIRD_PARTY_INCLUDES_END
IMPLEMENT_MODULE(FDefaultModuleImpl,RallyDynamics)
static FVector V(ag::V3 p){return FVector(p.x,-p.y,p.z)*100;}static FVector D(ag::V3 p){return FVector(p.x,-p.y,p.z);}
static FQuat Q(const ag::Quat&q){return FQuat(-q.x,q.y,-q.z,q.w);}      // y を反転した座標系へ
URallySim::URallySim(){if(!HasAnyFlags(RF_ClassDefaultObject))R=new ag::Race;}URallySim::~URallySim(){delete R;}
bool URallySim::Load(const FString&Dir){return R&&R->load(TCHAR_TO_UTF8(*Dir));}
void URallySim::SetBrakeThermalsEnabled(bool bEnabled){
 bBrakeThermalsEnabled=bEnabled;
 if(R) for(auto& car:R->c) car.setBrakeThermals(bEnabled);
}
void URallySim::Start(int32 Seed,int32 P,float W){R->player=P;R->wearRate=W;R->reset(Seed,R->gridFor(Seed));SetBrakeThermalsEnabled(bBrakeThermalsEnabled);Acc=0;A.SetNum(NumCars());B.SetNum(NumCars());for(int32 i=0;i<NumCars();i++)A[i]=B[i]=Take(i);}
URallySim::FPose URallySim::Take(int32 i)const{const auto&c=R->c[i];FPose p;p.P=V(c.origin());p.Q=Q(c.q);for(int w=0;w<4;w++){p.x[w]=c.wh[w].x;p.spin[w]=c.wh[w].spin;}p.steer=c.steer;return p;}
void URallySim::Snap(){for(int32 i=0;i<NumCars();i++)A[i]=Take(i);}
void URallySim::Advance(float S){Acc+=S;int n=int(Acc/R->dt);for(int k=0;k<n&&!R->over;k++){if(k==n-1)Snap();R->step();}if(n>0){Acc-=n*R->dt;for(int32 i=0;i<NumCars();i++)B[i]=Take(i);}}
void URallySim::SetPlayerInput(float T,float K,float S,bool H){R->human.throttle=T;R->human.brake=K;R->human.steer=S;R->human.hand=H;}
bool URallySim::SetWindMps(FVector2D W){return R&&R->setWindMps(W.X,-W.Y);}
FVector2D URallySim::GetWindMps()const{
 const auto W=R?R->windMps():ag::V3{};
 return FVector2D(W.x,-W.y);
}
bool URallySim::SetTyrePressure(int32 CarIndex,int32 WheelIndex,bool bEnabled,float ColdGaugeKPa,float ReferenceTempC){
 if(CarIndex<0 || CarIndex>=NumCars() || WheelIndex<0 || WheelIndex>=4) return false;
 return R->c[CarIndex].pressure[WheelIndex].configure(bEnabled,ColdGaugeKPa,ReferenceTempC);
}
bool URallySim::SetTyreRelaxation(int32 CarIndex,bool bEnabled,float LongitudinalM,float LateralM){
 if(CarIndex<0||CarIndex>=NumCars())return false;
 return R->c[CarIndex].setTyreRelaxation(bEnabled,LongitudinalM,LateralM);
}
void URallySim::SetWetness(float a,float b,float w){
 if(R&&ag::Track::validZone(a,b,w))R->t.wet.push_back({double(a),double(b),double(w)});
}
bool URallySim::AddWetStrip(float a,float b,float center,float halfWidth,float amount){
 return R&&R->t.addWetStrip(a,b,center,halfWidth,amount);
}
void URallySim::ClearWetness(){if(R)R->t.wet.clear();}
int32 URallySim::NumCars()const{return R?int32(R->c.size()):0;}bool URallySim::IsOver()const{return R->over;}
FTransform URallySim::BodyPose(int32 i)const{double u=FMath::Clamp(Acc/R->dt,0.,1.);const FPose&a=A[i],&b=B[i];return FTransform(FQuat::Slerp(a.Q,b.Q,u),FMath::Lerp(a.P,b.P,u));}
FTransform URallySim::WheelPose(int32 i,int32 w,bool bSpin)const{double u=FMath::Clamp(Acc/R->dt,0.,1.);const FPose&a=A[i],&b=B[i];const auto&s=R->spec[i];double x=FMath::Lerp(a.x[w],b.x[w],u),ds=b.spin[w]-a.spin[w];if(FMath::Abs(ds)>100)ds=0;double sp=bSpin?a.spin[w]+ds*u:0,st=w<2?FMath::Lerp(a.steer,b.steer,u):0;
 FVector o((w<2?1:-1)*s.wb/2*100,-(w%2?-1:1)*(w<2?s.trF:s.trR)/2*100,((w<2?s.rF:s.rR)+x)*100);double cam=(s.cam0-s.camGain*x*.9)*(w%2?-1:1);
 return FTransform(FQuat(FVector(0,0,1),-st)*FQuat(FVector(1,0,0),-cam)*FQuat(FVector(0,1,0),-sp),o);}
FRallyCar URallySim::GetCar(int32 i)const{const auto&c=R->c[i];FRallyCar o;o.Body=BodyPose(i);
 o.bTyreRelaxationEnabled=c.relaxationEnabled;
 o.LongitudinalRelaxationM=static_cast<float>(c.longitudinalM);
 o.LateralRelaxationM=static_cast<float>(c.lateralM);
 o.RelativeAirVelocityMps=D(c.airVelocity);
 o.DragNewtons=c.dragN;
 o.WakeShiftRightM=-c.wakeShift;
 o.Name=UTF8_TO_TCHAR(c.sp.name.c_str());o.G=FVector(c.gx,c.gy,c.gz);o.SpeedKmh=c.speed()*3.6;o.Rpm=c.rpm;o.Gear=c.gear;o.Progress=c.loc.s;o.Place=int32(std::find(R->order.begin(),R->order.end(),i)-R->order.begin())+1;o.Throttle=c.thr;o.Brake=c.brk;o.Steer=c.steer;o.WakeDrag=c.wk.drag;o.WakeFront=c.wk.front;o.DownFront=c.dfF;o.DownRear=c.dfR;o.State=ag::StateName[R->d[i].state];
 for(int w=0;w<4;w++){const auto&a=c.wh[w];FRallyWheel q;
 q.LongitudinalForceN=static_cast<float>(a.fx);
 q.LateralForceN=static_cast<float>(a.fy);
 // Use the final physics sample, including relaxation and static hold.
 if(a.hit && a.fz>0 && a.mu>=0 && FMath::IsFinite(a.fz) && FMath::IsFinite(a.mu) &&
    FMath::IsFinite(a.fx) && FMath::IsFinite(a.fy)){
  const double Limit=a.mu*a.fz;
  const double Combined=std::hypot(a.fx,a.fy);
  const double Utilization=Limit>0?Combined/Limit:0.;
  if(a.mu<=FLT_MAX && Limit<=FLT_MAX && Combined<=FLT_MAX && Utilization<=FLT_MAX){
   q.FrictionCoefficient=static_cast<float>(a.mu);
   q.ForceLimitN=static_cast<float>(Limit);
   q.CombinedForceN=static_cast<float>(Combined);
   q.ForceUtilization=static_cast<float>(Utilization);
  }
 }
 q.LongitudinalSlipRatio=static_cast<float>(a.kap);
 q.LateralSlipRatio=static_cast<float>(a.alp);
 q.BrakeTempC=static_cast<float>(c.rotors[w].tempC);
 q.BrakeTorqueScale=static_cast<float>(c.rotors[w].torqueScale());
 const auto& pressure=c.pressure[w];
 q.bPressureEnabled=pressure.enabled;
 q.ColdGaugeKPa=float(pressure.coldGaugeKPa);
 q.ReferenceTempC=float(pressure.referenceC);
 q.GaugeKPa=float(pressure.gaugeKPa(a.tc));
 q.PressureGripScale=float(pressure.gripScale(a.tc));
 q.Pose=WheelPose(i,w);q.Load=a.fz;q.Slip=a.use;q.SurfaceTemp=a.ts;q.CoreTemp=a.tc;q.Wetness=a.wetness;q.Wear=a.wear;q.Compression=a.x;q.Grip=a.grip;q.SlipPower=a.slipP;q.Contact=V(a.cp);q.Normal=D(a.nrm);q.bGrounded=a.hit;o.Wheels.Add(q);}return o;}
