#include "Rally/vehicle.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <string>
#include <filesystem>

using namespace ag;
static void check(bool ok,const char* expr,int line){
 if(!ok){std::fprintf(stderr,"FAIL at line %d: %s\n",line,expr);std::exit(1);}
}
#define CHECK(expr) check((expr),#expr,__LINE__)
static Track ramp(double grade){
 Track t;
 t.n=256;t.m=81;t.off0=-10;t.doff=.25;
 t.tx.assign(t.n,1);t.ty.assign(t.n,0);t.K=t.Kv=t.ty;
 t.W.assign(t.n,20);t.limL=t.limR=t.W;
 t.H.resize(t.n*t.m);t.G.assign(t.n*t.m,200);
 for(int i=0;i<t.n;++i){
  const double z=grade*(i-100);
  t.P.emplace_back(i,0,z);
  for(int j=0;j<t.m;++j)t.H[i*t.m+j]=float(z);
 }
 return t;
}
struct Signs{
 int last=0,flips=0;
 void add(double v,double eps){
  const int s=v>eps?1:v<-eps?-1:0;
  if(s){if(last && s!=last)++flips;last=s;}
 }
};
static bool run(int grade,bool reverse,std::ofstream& csv,bool thermal){
 const Track t=ramp(.01*grade);
 constexpr double dt=.002;
 const V3 tangent=V3(1,0,.01*grade).unit();
 Car c;c.setBrakeThermals(thermal);c.place(t,100,0);
 for(int k=0;k<500;k++)c.step(t,dt);
 c.v=tangent*8;
 for(int i=0;i<4;i++)c.wh[i].om=8/(i<2?c.sp.rF:c.sp.rR);
 double minV=8,maxHold=0,maxTravel=0,maxWheel=0,maxKap=0;
 double anchor=0;bool low=false;
 int lockStep=0,stopStep=0;
 double brakeJ=0,holdJ=0,peakTyre=0,peakRotor=0,holdHeat=0,prevFx[4]={},maxLowDelta=0;
 double upFx[4]={},downFx[4]={},maxRebound=0;
 Signs vSign,slips[4],wheels[4];
 const char* scenario=reverse?"reverse":"release";
 for(int step=1;step<=2700;step++){
  const bool start=step<=200,brake=step>200&&step<=1700,hold=step>950&&brake;
  const char* phase=start?"forward":hold?"hold":brake?"brake":scenario;
  c.in=start?Input{.2,0,0}:brake?Input{0,1,0}:reverse?Input{.35,0,0,true}:Input{};
  const V3 p=c.p,v=c.v,w=c.w,forward=c.fwd();
  double priorRotor[4];
  for(int i=0;i<4;++i)priorRotor[i]=c.rotors[i].tempC;
  c.step(t,dt);
  const double speed=c.v.dot(tangent),s=c.p.dot(tangent);
  CHECK(std::isfinite(speed+s+c.speed()));
  vSign.add(speed,1e-4);
  // Exclude the deliberate rear slip reversal as throttle gives way to braking.
  const bool wasLow=low;
  if(brake){minV=std::min(minV,speed);low=low||speed<1;}
  if(brake){
   bool locked=true;
   for(const Wheel& a:c.wh)locked=locked&&a.om==0;
   if(locked&&!lockStep)lockStep=step;
   if(std::abs(speed)>=1e-4)stopStep=0;
   else if(!stopStep)stopStep=step;
  }
  if(step==950)anchor=s;
  if(hold){maxHold=std::max(maxHold,std::abs(speed));maxTravel=std::max(maxTravel,std::abs(s-anchor));}
  for(int i=0;i<4;i++){
   const Wheel& a=c.wh[i];
   const V3 axis=(forward-a.nrm*forward.dot(a.nrm)).unit();
   const double raw=(v+w.cross(a.cp-p)).dot(axis);
   const double surface=a.om*(i<2?c.sp.rF:c.sp.rR);
   // In the low-speed branch the denominator is fixed at 2.5 m/s.
   // Export both effective rolling speed and the geometric contact velocity.
   const double ux=std::abs(raw)<2.5?surface-2.5*a.kap:raw;
   CHECK(std::isfinite(ux+surface+a.kap+a.fx+a.fz+raw) && a.hit);
   CHECK(std::abs(a.kap)<2 && std::abs(surface)<20);
   CHECK(std::hypot(a.fx,a.fy)<=a.mu*a.fz+1e-6);
   CHECK(std::isfinite(a.slipP+a.ts+a.tc+a.wear+c.rotors[i].tempC) && a.slipP>=0);
   if(brake){
    if(hold){
     holdJ+=dt*a.slipP;
     holdHeat=std::max(holdHeat,c.rotors[i].tempC-priorRotor[i]);
    }else brakeJ+=dt*a.slipP;
    peakTyre=std::max(peakTyre,a.ts);
    peakRotor=std::max(peakRotor,c.rotors[i].tempC);
    // Sum motion against the net force trend. A steep monotone fall
    // is not a rebound. The smaller directional total counts every return.
    if(wasLow){
     upFx[i]+=std::max(0.,a.fx-prevFx[i]);
     downFx[i]+=std::max(0.,prevFx[i]-a.fx);
     maxRebound=std::max(maxRebound,std::min(upFx[i],downFx[i]));
    }
    if(std::abs(speed)<.1)maxLowDelta=std::max(maxLowDelta,std::abs(a.fx-prevFx[i]));
   }
   prevFx[i]=a.fx;
   if(brake&&low){slips[i].add(a.kap,1e-4);wheels[i].add(surface,1e-4);}
   if(hold){maxWheel=std::max(maxWheel,std::abs(surface));maxKap=std::max(maxKap,std::abs(a.kap));}
   if(csv.is_open())csv<<grade<<','<<scenario<<','<<phase<<','<<step<<','<<step*dt<<','<<i<<','
     <<c.in.throttle<<','<<c.in.brake<<','<<c.thr<<','<<c.brk<<','<<(c.in.reverse?-1:c.gear)<<','
     <<s<<','<<speed<<','<<c.speed()<<','<<ux<<','<<a.om<<','<<surface<<','<<a.kap<<','
     <<a.fx<<','<<a.fz<<','<<a.mu<<','<<raw<<'\n';
  }
 }
 int sf=0,wf=0;
 for(int i=0;i<4;i++){sf+=slips[i].flips;wf+=wheels[i].flips;}
 const double end=c.v.dot(tangent);
 const bool pass=minV>=-1e-4 && maxHold<1e-4 && maxTravel<1e-4 && maxWheel<1e-4 && maxKap<1e-4
  && lockStep>0 && stopStep>lockStep && stopStep<=950
  && holdJ<1e-4 && holdHeat<=1e-9 && (!thermal||peakRotor>20)
  // Regression budget per wheel: 1% of mean static wheel load.
  && maxRebound<.01*c.sp.mass*9.81/4 && sf==0 && wf==0 && vSign.flips==(reverse||grade>0?1:0)
  && (reverse?end<-.5:grade==0?std::abs(end)<1e-3:grade*end<-.1);
 std::printf("%s %+d%% %s min=%.8g hold=%.8g drift=%.8g wheel=%.8g kap=%.8g flips(v/k/w)=%d/%d/%d end=%.6f\n",
             pass?"PASS":"FAIL",grade,scenario,minV,maxHold,maxTravel,maxWheel,maxKap,vSign.flips,sf,wf,end);
 std::printf("  lock=%d stop=%d deltaFx_below_0.1mps_N=%.6g rebound_N=%.6g brakeSlip_J=%.9g holdSlip_J=%.9g tyre_C=%.9g rotor_C=%.9g holdRotorRise_C=%.9g\n",
             lockStep,stopStep,maxLowDelta,maxRebound,brakeJ,holdJ,peakTyre,peakRotor,holdHeat);
 return pass;
}
static void limitedGrip(){
 // Insufficient friction must not pin a braked car to a hill.
 const Track t=ramp(.05);
 Car c;c.place(t,100,0);c.in.brake=c.brk=1;c.gripScale=.01;
 for(int i=0;i<500;i++)c.step(t,.002);
 CHECK(c.speed()<-.1);
 // A brake command alone cannot arrest a car in the air.
 c.place(t,100,0);c.p.z+=2;c.v={.01,0,0};c.in.brake=c.brk=1;
 Car free=c;free.in.brake=free.brk=0;free.step(t,.002);c.step(t,.002);
 for(const Wheel& a:c.wh)CHECK(!a.hit && a.fx==0);
 CHECK((c.v-free.v).len()<1e-10);
}
int main(int argc,char** argv){
 std::ofstream csv;
 const bool thermal=argc==2 && std::string(argv[1])=="--thermal";
 if(argc==2 && std::string(argv[1])=="--csv"){
  CHECK(!std::filesystem::exists("low_speed.csv"));
  csv.open("low_speed.csv");CHECK(csv.good());
  csv<<std::setprecision(14)<<"grade_pct,scenario,phase,step,time_s,wheel,throttle,brake,applied_throttle,applied_brake,gear,s_m,speed_mps,body_speed_mps,ux_mps,omega_rad_s,surface_mps,kappa,fx_N,fz_N,mu,raw_ux_mps\n";
 }else if(argc!=1&&!thermal)return 2;
 limitedGrip();
 int failures=0;
 for(int grade:{0,5,-5})for(bool reverse:{true,false})if(!run(grade,reverse,csv,thermal))failures++;
 if(csv.is_open()){csv.close();CHECK(csv.good());}
 return failures?1:0;
}
