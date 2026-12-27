#include "Rally/vehicle.h"
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <limits>
#include <string>
using namespace ag;

static void verify(bool ok,const char* expr,int line){
 if(!ok){std::fprintf(stderr,"FAIL line %d: %s\n",line,expr);std::exit(1);}
}
#define CHECK(x) verify(bool(x),#x,__LINE__)
static constexpr double dt=.002;
static Track flat(){
 Track t;
 t.n=512;t.m=161;t.off0=-40;t.doff=.5;
 t.tx.assign(t.n,1);t.ty.assign(t.n,0);t.K=t.Kv=t.ty;
 t.W.assign(t.n,80);t.limL=t.limR=t.W;
 t.H.assign(t.n*t.m,0);t.G.assign(t.n*t.m,200);
 for(int i=0;i<t.n;++i)t.P.emplace_back(i,0,0);
 return t;
}
static double maxRatio=0;
static void budget(const Car& c){
 for(const auto& a:c.wh){
  const double mag=std::hypot(a.fx,a.fy),cap=a.mu*a.fz;
  CHECK(std::isfinite(mag+cap+a.slipP+a.om)&&mag<=cap+1e-7);
  if(!a.hit)CHECK(a.fx==0&&a.fy==0);
  if(cap>0)maxRatio=std::max(maxRatio,mag/cap);
 }
}
struct Response{double d63,peak,residual;};
// Constant-load flat-belt fixture. Constrain the hub, suspension, temperature,
// entry rotation and control position each step. Only contact memory carries
// across samples. The full production wheel torque and body solver still run.
static Response bench(const Track& t,int speed,bool braking,double lx,double ly,std::ofstream* csv){
 Car fixture;
 fixture.place(t,100,0);
#ifndef RELAX_BASELINE
 CHECK(fixture.setTyreRelaxation(true,lx,ly));
#endif
 Car c=fixture;
 const int perM=500/speed,hold=12*perM;
 std::vector<double> force;
 double zero=0,peak=0,last=0;
 for(int k=1-perM;k<=2*hold;k++){
  const bool on=k>0&&k<=hold;
  const double angle=on&&!braking?.055:0,brake=on&&braking?.45:0;
  const double slip=on&&braking?-.05:0;
#ifndef RELAX_BASELINE
  std::array<TyreForceMemory,4> memory;
  for(int w=0;w<4;w++)memory[w]=c.wh[w].memory;
#endif
  c=fixture;
  c.v=V3(speed,0,0);
  c.in.steer=c.steer=angle;c.in.brake=c.brk=brake;
  for(int w=0;w<4;w++){
#ifndef RELAX_BASELINE
   c.wh[w].memory=memory[w];
#endif
   c.wh[w].om=speed*(1+slip)*std::cos(w<2?angle:0)/(w<2?c.sp.rF:c.sp.rR);
  }
  // A spindle controller holds the measured FL slip ratio constant.
  // Solve for the entrance angular velocity on disposable copies, so all
  // accepted force samples are direct Car::step results at the requested slip.
  const Car before=c;
  double lo=-.16,hi=.16,entry=0;
  for(int j=0;j<42;++j){
   entry=(lo+hi)*.5;
   c=before;
   c.wh[0].om=speed*(1+entry)*std::cos(angle)/c.sp.rF;
   c.step(t,dt);
   if(c.wh[0].kap<slip)lo=entry;else hi=entry;
  }
  budget(c);
  const auto& a=c.wh[0];
  CHECK(a.hit&&std::abs(a.fz-2943)<1e-6);
  if(std::abs(a.kap-slip)>1e-8)std::fprintf(stderr,"k=%d speed=%d target=%.9g measured=%.9g entry=%.9g\n",k,speed,slip,a.kap,entry);
  CHECK(std::abs(a.kap-slip)<1e-8);
  const double value=braking?-a.fx:a.fy;
  if(k==0)zero=value;
  if(on)force.push_back(value-zero);
  if(k==hold)peak=value-zero;
  last=value-zero;
  if(csv){
   *csv<<(braking?"brake":"steer")<<','<<speed<<",FL,"<<(k<=0?"pre":on?"step":"release")
       <<','<<k<<','<<k*dt<<','<<k*dt*speed<<','<<angle<<','<<brake<<','<<slip<<','<<entry<<','
       <<a.kap<<','<<a.alp<<','<<a.fx<<','<<a.fy<<','<<a.fz<<','<<a.mu<<',';
#ifdef RELAX_BASELINE
   *csv<<",,";
#else
   *csv<<"1,"<<lx<<','<<ly;
#endif
   *csv<<'\n';
  }
 }
 CHECK(peak>100);
 CHECK(std::abs(last)<.001*peak);
 CHECK(std::abs(force[hold-1]-force[hold-10])<1e-4*peak);
 double prev=0,d=0;
 for(int i=0;i<hold;i++){
  if(force[i]>=.63*peak){
   d=(i+(.63*peak-prev)/(force[i]-prev))*speed*dt;
   break;
  }
  prev=force[i];
 }
 CHECK(d>0);
#ifndef RELAX_BASELINE
 const double nominal=-std::log(.37)*(braking?lx:ly);
 CHECK(std::abs(d-nominal)<.025*nominal);
#endif
 std::printf("%s speed=%d Lx=%.3f Ly=%.3f D63=%.9f steady_delta=%.8f residual_delta=%.9g\n",
             braking?"brake":"steer",speed,lx,ly,d,peak,last);
 return {d,peak,last};
}

static void trajectory(const Track& t,std::ofstream* dump,bool enabled){
 Car c;c.place(t,100,0);
#ifndef RELAX_BASELINE
 CHECK(!c.relaxationEnabled);
 if(enabled)CHECK(c.setTyreRelaxation(true,.35,.60));
#endif
 c.v=V3(18,0,0);
 for(auto& a:c.wh)a.om=18/c.sp.rF;
 for(int k=1;k<=4500;k++){
  c.in.steer=k<=250?0:k<=520?.042:k<=890?-.055:0;
  c.in.throttle=k<430?.35:k>2900?.25:0;
  c.in.brake=k>730&&k<2800?.85:0;c.in.reverse=k>2850;
  if(k==530)c.gripScale=.2;
  if(k==650)c.gripScale=1.;
  c.step(t,dt);
  budget(c);
  CHECK(std::isfinite(c.p.x+c.p.y+c.p.z+c.speed()));
  if(dump){
   const double record[]={c.p.x,c.p.y,c.p.z,c.v.x,c.v.y,c.v.z,c.q.w,c.q.x,c.q.y,c.q.z,c.w.x,c.w.y,c.w.z,
                          c.rpm,double(c.gear),c.steer,c.thr,c.brk};
   dump->write(reinterpret_cast<const char*>(record),sizeof(record));
   for(const auto& a:c.wh){
    const double wheel[]={a.fx,a.fy,a.fz,a.om,a.kap,a.alp,a.ts,a.tc,a.wear};
    dump->write(reinterpret_cast<const char*>(wheel),sizeof(wheel));
   }
  }
 }
 std::printf("free enabled=%d final_xyz=%.9f,%.9f,%.9f speed=%.9f\n",int(enabled),c.p.x,c.p.y,c.p.z,c.speed());
}
#ifndef RELAX_BASELINE
static void transitions(const Track& t){
 Car c;c.place(t,100,0);
 CHECK(c.setTyreRelaxation(true,.35,.60));
 auto prime=[&](){
  c.place(t,100,0);c.v=V3(15,0,0);c.steer=c.in.steer=.06;
  for(auto& a:c.wh)a.om=40;
  c.step(t,dt);budget(c);
  CHECK(c.wh[0].memory.x!=0&&c.wh[0].memory.y>0);
 };
 auto empty=[&](){for(auto& a:c.wh)CHECK(a.memory.x==0&&a.memory.y==0);};
 prime();
 auto initial=c.wh[0].memory;
 CHECK(c.setTyreRelaxation(true,.35,.60)&&c.wh[0].memory.y==initial.y);
 for(double bad:{0.,-1.,std::numeric_limits<double>::infinity(),std::numeric_limits<double>::quiet_NaN()}){
  CHECK(!c.setTyreRelaxation(true,bad,.6)&&!c.setTyreRelaxation(true,.35,bad));
  CHECK(c.longitudinalM==.35&&c.lateralM==.6&&c.wh[0].memory.y==initial.y);
 }
 c.p.z+=1;c.step(t,dt);budget(c);empty();
 for(auto& a:c.wh)CHECK(!a.hit);
 prime();c.v=c.w=V3();for(auto& a:c.wh)a.om=0;c.step(t,dt);empty();budget(c);
 prime();c.place(t,105,0);empty();CHECK(c.relaxationEnabled);
 prime();CHECK(c.setTyreRelaxation(false,.35,.60));empty();
 CHECK(c.setTyreRelaxation(true,.35,.60));empty();
 prime();CHECK(c.setTyreRelaxation(true,.7,.6));empty();
 // Unequal gains can combine two individually admissible targets outside the circle.
 TyreForceMemory prior{3000,0};double x=0,y=3000;
 prior.approach(x,y,.01,.99,1200);
 CHECK(std::abs(std::hypot(x,y)-1200)<1e-7);
}
#endif
int main(int argc,char** argv){
 std::setvbuf(stdout,nullptr,_IONBF,0);
 const auto track=flat();
 std::ofstream csv,bin;
 if(argc==2){
  const std::filesystem::path dir(argv[1]);
  csv.open(dir/"relaxation.csv");bin.open(dir/"default.bin",std::ios::binary);
  CHECK(csv&&bin);
  csv<<std::setprecision(17)<<"scenario,speed_mps,wheel,phase,step,time_s,distance_m,steer_rad,brake,target_kappa,entry_slip,kappa,lateral,fx_N,fy_N,fz_N,mu,enabled,longitudinal_m,lateral_m\n";
 }
 for(bool braking:{false,true}){
  const auto a=bench(track,10,braking,.35,.60,csv.is_open()?&csv:nullptr);
  const auto b=bench(track,20,braking,.35,.60,csv.is_open()?&csv:nullptr);
#ifndef RELAX_BASELINE
  CHECK(std::abs(a.d63-b.d63)<=.05*a.d63);
  const auto changed=bench(track,10,braking,braking?.7:.35,braking?.6:1.2,nullptr);
  CHECK(std::abs(changed.d63/a.d63-2)<.05);
  const auto unchanged=bench(track,10,braking,braking?.35:.7,braking?1.2:.60,nullptr);
  CHECK(std::abs(unchanged.d63/a.d63-1)<.01);
#endif
 }
 trajectory(track,bin.is_open()?&bin:nullptr,false);
#ifndef RELAX_BASELINE
 transitions(track);
 trajectory(track,nullptr,true);
#endif
 if(csv.is_open()){csv.close();bin.close();CHECK(csv&&bin);}
 std::printf("PASS max_force_ratio=%.15g\n",maxRatio);
}
