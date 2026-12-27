// P05. Synthetic, instrumented wheel rig. Compile with C++17 and the public include path.
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <string>
#include "Rally/vehicle.h"
using namespace ag;
namespace {
constexpr double dt=.002,ux=20,load=4000;
const char* labels[]={"FL","FR","RL","RR"};
static Track surface(){
 Track t;t.n=256;t.finish=240;t.m=41;t.off0=-40;t.doff=2;
 for(int i=0;i<t.n;i++)t.P.emplace_back(i,0,0);
 t.tx.assign(t.n,1);t.ty.assign(t.n,0);t.K=t.Kv=t.ty;
 t.W.assign(t.n,70);t.limL=t.limR=t.W;
 t.H.assign(t.n*t.m,0);t.G.assign(t.n*t.m,200);
 return t;
}
struct Rig{
 Car fixed;int i;double radius;
 Rig(const Track&t,int wheel,int C,bool lag):i(wheel){
  fixed.sp.camGain=0;fixed.sp.lock=0;
  fixed.place(t,100,0);fixed.gear=3;
  fixed.p.z+=(fixed.statF()-load)/fixed.sp.kt;
  for(auto& w:fixed.wh){w.ts=w.tc=C;w.om=ux/fixed.sp.rF;}
  radius=i<2?fixed.sp.rF:fixed.sp.rR;
  if(lag&&!fixed.setTyreRelaxation(true,.35,.60))std::exit(3);
 }
 // As in combined_slip.cpp, invert the wheel integration, not the tyre curve.
 // Torque probes do not advance the history. Commit the accepted contact only.
 Wheel sample(const Track&t,double kap,double alp){
  fixed.v={ux,-ux*alp,0};double lo=0,hi=2*ux/radius;Wheel out;
  for(int n=0;n<44;n++){
   Car c=fixed;double om=(lo+hi)*.5;c.wh[i].om=om;c.step(t,dt);out=c.wh[i];
   if(out.kap<kap)lo=om;else hi=om;
  }
  fixed.wh[i].memory=out.memory;
  return out;
 }
};
struct Logs{
 std::ofstream samples,summary;
 explicit Logs(bool csv){
  if(!csv)return;
  if(std::filesystem::exists("samples.csv")||std::filesystem::exists("results.csv"))std::exit(5);
  samples.open("samples.csv");summary.open("results.csv");
  if(!samples||!summary)std::exit(6);
  samples<<std::setprecision(17)<<"wheel,temp_C,lag,sx,sy,step,time_s,phase,target_S,kap,alp,S,fx_N,fy_N,fz_N,mu,cap_N,force_N,ux_mps,uy_mps,omega_radps\n";
  summary<<std::setprecision(17)<<"wheel,temp_C,lag,sx,sy,peak_S,peak_N,limit_N,loss_percent,return_peak_N,released_N,reapply_N,max_budget_fraction,pass\n";
 }
};
bool sweep(Logs& logs,const Track&t,int i,int C,bool lag,int sx,int sy){
 Rig r(t,i,C,lag);int step=0;bool ok=true;
 const double norm=std::hypot(sx,sy);
 double highest=0,peakS=0,maxUse=0;
 auto measure=[&](const char* phase,double S,bool rising=false){
  const double k=sx/norm*r.fixed.ty.kPeak*S,al=sy/norm*r.fixed.ty.aPeak*S;
  auto w=r.sample(t,k,al);step++;
  const double force=std::hypot(w.fx,w.fy),cap=w.mu*w.fz;
  ok&=w.hit&&std::abs(w.fz-load)<1e-6&&std::abs(w.kap-k)<1e-9&&std::abs(w.alp-al)<1e-9&&std::abs(w.use-S)<1e-8;
  ok&=cap>0&&std::isfinite(force)&&force<=cap+1e-7;
  if(S>0)ok&=(sx?sx*w.fx>0:std::abs(w.fx)<1e-5)&&(sy?sy*w.fy>0:std::abs(w.fy)<1e-5);
  if(rising&&force>highest){highest=force;peakS=w.use;}
  maxUse=std::max(maxUse,force/cap);
  if(logs.samples.is_open())logs.samples<<labels[i]<<','<<C<<','<<lag<<','<<sx<<','<<sy<<','<<step<<','<<dt*step<<','<<phase<<','<<S<<','<<w.kap<<','<<w.alp<<','<<w.use<<','<<w.fx<<','<<w.fy<<','<<w.fz<<','<<w.mu<<','<<cap<<','<<force<<','<<ux<<','<<-ux*al<<','<<w.om<<'\n';
  return force;
 };
 auto hold=[&](const char* phase,double v,bool rising=false){
  double f=0;for(int j=0;j<(lag?180:1);j++)f=measure(phase,v,rising);return f;
 };
 for(int n=0;n<=20;n++)measure("up",n*.05,true);
 hold("peak",1,true);
 for(int n=21;n<=100;n++)measure("up",n*.05,true);
 double end=hold("limit",5);
 for(int n=99;n>=20;n--)measure("down",n*.05);
 double back=hold("return",1);
 for(int n=19;n>=0;n--)measure("down",n*.05);
 double zero=hold("released",0),recheck=hold("reapply",1);
 ok&=std::abs(peakS-1)<.001&&highest>0&&end/highest>.83&&end/highest<.85;
 ok&=std::abs(back/highest-1)<.001&&zero<.1&&std::abs(recheck/highest-1)<.001;
 if(logs.summary.is_open())logs.summary<<labels[i]<<','<<C<<','<<lag<<','<<sx<<','<<sy<<','<<peakS<<','<<highest<<','<<end<<','<<100*(1-end/highest)<<','<<back<<','<<zero<<','<<recheck<<','<<maxUse<<','<<ok<<'\n';
 std::printf("P05 %s %dC lag=%d dir=%d/%d peak_N=%.17g limit_N=%.17g return_N=%.17g "
             "zero_N=%.17g reapply_N=%.17g cap_ratio=%.17g\n",
             labels[i],C,int(lag),sx,sy,highest,end,back,zero,recheck,maxUse);
 if(!ok)std::fprintf(stderr,"FAIL %s %d C lag=%d x=%d y=%d S=%g peak=%g end=%g back=%g zero=%g recheck=%g\n",labels[i],C,int(lag),sx,sy,peakS,highest,end,back,zero,recheck);
 return ok;
}
}
int main(int argc,char**argv){
 bool csv=argc==2&&std::string(argv[1])=="--csv";if(argc!=1&&!csv)return 2;
 Logs logs(csv);const auto t=surface();int passed=0,total=0;
 for(int i=0;i<4;i++)for(int C:{20,90})for(bool lag:{false,true})
  for(int x:{-1,0,1})for(int y:{-1,0,1})if(x||y){passed+=sweep(logs,t,i,C,lag,x,y);total++;}
 if(csv){logs.samples.close();logs.summary.close();if(!logs.samples||!logs.summary)return 7;}
 std::printf("P05 %d/%d sweeps passed\n",passed,total);return passed==total?0:1;
}
