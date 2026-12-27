#include "Rally/spec.h"
#include <cstdlib>
#include <iomanip>
#include <filesystem>

using namespace ag;

static void check(bool ok,const char* expr,int line){
 if(!ok){std::fprintf(stderr,"FAIL line %d: %s\n",line,expr);std::exit(1);}
}
#define CHECK(expr) check((expr),#expr,__LINE__)

constexpr double dt=.002, radius=50;
static Track flat(){
 Track t;
 t.n=768;t.m=201;t.off0=-200;t.doff=2;
 for(int i=0;i<t.n;++i)t.P.emplace_back(i,0,0);
 t.tx.assign(t.n,1);t.ty.assign(t.n,0);t.K=t.Kv=t.ty;
 t.W.assign(t.n,360);t.limL=t.limR=t.W;
 t.H.assign(t.n*t.m,0);t.G.assign(t.n*t.m,200);
 return t;
}

static std::vector<Spec> fixtures(){
 // Synthetic cases. No external vehicle file is needed for CI.
 struct Case{double mass,wb,driveF,mu,r;};
 const Case cases[]={
  {1050,2.40,0,1.32,.30},{1200,2.50,0,1.40,.33},
  {1290,2.56,1,1.38,.32},{1380,2.64,1,1.44,.34},
  {1500,2.72,.45,1.42,.35},{1650,2.80,.50,1.36,.36}
 };
 std::vector<Spec> out;
 for(auto a:cases){
  Spec s;
  s.mass=a.mass;s.wb=a.wb;s.driveF=a.driveF;s.mu=a.mu;s.rF=s.rR=a.r;
  out.push_back(s);
 }
 return out;
}

static double bound(const Wheel& w){
 const double cap=w.mu*w.fz;
 CHECK(std::isfinite(cap) && cap>=0);
 const double force=std::hypot(w.fx,w.fy);
 CHECK(force<=cap+1e-7);
 return cap>0 ? force/cap : 0;
}

struct Logs{
 std::ofstream path,stages,slip,brakes;
 explicit Logs(bool csv){
  if(!csv)return;
  for (const auto* name:{"circle.csv","stages.csv","slip.csv","braking.csv"}) {
   CHECK(!std::filesystem::exists(name));
  }
  brakes.open("braking.csv");
  brakes<<std::setprecision(15)<<"id,brake,step,time_s,wheel,fx_N,fy_N,fz_N,force_N,cap_N,kap,alp\n";
  path.open("circle.csv");stages.open("stages.csv");slip.open("slip.csv");
  CHECK(path && stages && slip && brakes);
  path<<std::setprecision(12)<<"id,dir,step,time_s,target_mps,x_m,y_m,speed_mps,ax_mps2,ay_mps2,a_lat_mps2,radius_m,steer_rad";
  for(auto w:{"fl","fr","rl","rr"})
   for(auto field:{"fx_N","fy_N","fz_N","cap_N"})path<<','<<w<<'_'<<field;
  path<<'\n';
  stages<<std::setprecision(12)<<"id,dir,target_mps,step_end,speed_mps,radius_m,max_dr_m,max_dv_mps,steer_rad,a_lat_mps2,max_ratio,held\n";
  slip<<std::setprecision(15)<<"test,id,index,angle_rad,alp,kap,use,fx_N,fy_N,fz_N,cap_N,force_N\n";
 }
 void close(){
  if(!path.is_open())return;
  path.close();stages.close();slip.close();brakes.close();
  CHECK(path && stages && slip && brakes);
 }
};

struct Stage{
 double speed=0,r=0,dr=0,dv=0,steer=0,ay=0,ratio=0;
};

static std::vector<Stage> run(const Track& t,const Spec& spec,int id,int dir,Logs& logs){
 Car c;c.sp=spec;c.place(t,100,0);c.v={10,0,0};
 for(int i=0;i<4;++i)c.wh[i].om=10/(i<2?spec.rF:spec.rR);
 double integral=0,trim=0;
 int step=0;
 std::vector<Stage> held;
 for(int target=10;target<=32;target+=2){
  Stage s;
  constexpr int duration=5000,window=1000;
  for(int k=0;k<duration;++k){
   const double x=c.p.x-100,y=c.p.y-dir*radius;
   const double speed=std::hypot(c.v.x,c.v.y);
   const double e=target-speed;
   integral=clampd(integral+e*dt*.25,-.1,.8);
   const double drive=.35*e+integral;
   c.in.throttle=clampd(drive,0,1);
   c.in.brake=clampd(-drive,0,1);
   if(dir){
    const double r=std::hypot(x,y),radial=(x*c.v.x+y*c.v.y)/r;
    trim=clampd(trim+.006*(r-radius)*dt,-.04,.08);
    c.in.steer=dir*(std::atan(spec.wb/radius)+.018*(r-radius)+.017*radial+trim);
   }
   c.step(t,dt);++step;
   for(const auto& w:c.wh)s.ratio=std::max(s.ratio,bound(w));
   const double v=std::hypot(c.v.x,c.v.y);
   const double r=dir?std::hypot(c.p.x-100,c.p.y-dir*radius):0;
   const double ay=(c.v.x*c.acc.y-c.v.y*c.acc.x)/v;
   CHECK(std::isfinite(r+v+ay+c.steer));
   if(k>=duration-window){
    s.speed+=v/window;s.r+=r/window;s.ay+=ay/window;s.steer+=c.steer/window;
    s.dr=std::max(s.dr,dir?std::abs(r-radius):std::abs(c.p.y));
    s.dv=std::max(s.dv,std::abs(v-target));
   }
   if(logs.path.is_open() && step%10==0){
    logs.path<<id<<','<<dir<<','<<step<<','<<step*dt<<','<<target<<','<<c.p.x-100<<','<<c.p.y
             <<','<<v<<','<<c.acc.x<<','<<c.acc.y<<','<<ay<<','<<r<<','<<c.steer;
    for(const auto& w:c.wh)logs.path<<','<<w.fx<<','<<w.fy<<','<<w.fz<<','<<w.mu*w.fz;
    logs.path<<'\n';
   }
  }
  const bool pass=s.dr<=.5 && s.dv<=.3;
  if(logs.stages.is_open())logs.stages<<id<<','<<dir<<','<<target<<','<<step<<','<<s.speed<<','<<s.r
    <<','<<s.dr<<','<<s.dv<<','<<s.steer<<','<<s.ay<<','<<s.ratio<<','<<pass<<'\n';
  if(!pass)break;
  held.push_back(s);
  if(!dir)break;
 }
 return held;
}

// One fresh, level rig per sample. Set camber gain to zero to isolate load.
// Solve backwards for the initial wheel speed that gives the requested
// post-step slip. All force evaluations come from Car::step.
static Wheel rig(const Track& t,const Spec& spec,double load,double alp,double kap){
 Car base;base.sp=spec;base.sp.camGain=0;
 base.place(t,100,0);
 CHECK(base.ty.fz0==4000 && base.ty.loadSens==.12);
 base.p.z+=(base.statF()-load)/base.sp.kt;
 base.v={20,-20*alp,0};
 for(int i=0;i<4;++i)base.wh[i].om=20/(i<2?spec.rF:spec.rR);
 double lo=0,hi=40/spec.rF;
 Wheel w;
 for(int k=0;k<48;++k){
  Car c=base;
  const double om=(lo+hi)/2;
  c.wh[0].om=om;
  c.step(t,dt);
  w=c.wh[0];
  if(w.kap<kap)lo=om;else hi=om;
 }
 CHECK(w.hit && std::abs(w.fz-load)<1e-7 && std::abs(w.alp-alp)<1e-10);
 CHECK(std::abs(w.kap-kap)<1e-10 && w.camber==spec.cam0);
 bound(w);
 return w;
}

static void record(Logs& out,const char* test,int id,int index,const Wheel& w){
 if(out.slip.is_open())out.slip<<test<<','<<id<<','<<index<<','<<std::atan(w.alp)<<','
   <<w.alp<<','<<w.kap<<','<<w.use<<','<<w.fx<<','<<w.fy<<','<<w.fz<<','
   <<w.mu*w.fz<<','<<std::hypot(w.fx,w.fy)<<'\n';
}

static void loads(const Track& t,Logs& out){
 const Spec ref;
 double peak[2]={},slope[2]={};
 for(int j=0;j<2;++j){
  const double load=j?8000:4000;
  const double h=.001;
  const Wheel minus=rig(t,ref,load,-std::tan(h),0);
  const Wheel plus=rig(t,ref,load,std::tan(h),0);
  record(out,"slope",0,-1,minus);record(out,"slope",0,1,plus);
  slope[j]=(plus.fy-minus.fy)/(2*h);
  CHECK(slope[j]>0);
  int best=0;
  for(int k=0;k<=300;++k){
   const Wheel w=rig(t,ref,load,k*.001,0);
   record(out,"peak",0,k,w);
   if(w.fy>peak[j]){peak[j]=w.fy;best=k;}
  }
  CHECK(best>0 && best<300);
 }
 CHECK(std::abs(peak[1]/peak[0]-1.76)<1e-6);
 std::printf("P06 4/8 kN peak %.3f/%.3f N ratio %.8f, slope %.3f/%.3f N/rad\n",
   peak[0],peak[1],peak[1]/peak[0],slope[0],slope[1]);
}

// Let all four wheels respond to the same brake pedal and steering input.
static void pedalSweep(const Track& t,const Spec& spec,int id,Logs& out){
 const char* wheels[]={"FL","FR","RL","RR"};
 for(int k=0;k<5;++k){
  Car c;c.sp=spec;c.place(t,100,0);c.v={20,0,0};
  for(int i=0;i<4;++i)c.wh[i].om=20/(i<2?spec.rF:spec.rR);
  c.in.brake=k*.2;c.in.steer=.06;
  for(int step=1;step<=120;++step){
   c.step(t,dt);
   for(const auto& w:c.wh)bound(w);
  }
  for(int i=0;i<4;++i){
   const Wheel& w=c.wh[i];
   CHECK(w.hit);
   if(out.brakes.is_open())out.brakes<<id<<','<<k*.2<<",120,0.240,"<<wheels[i]<<','
     <<w.fx<<','<<w.fy<<','<<w.fz<<','<<std::hypot(w.fx,w.fy)<<','<<w.mu*w.fz<<','<<w.kap<<','<<w.alp<<'\n';
  }
 }
}

static void braking(const Track& t,const Spec& spec,int id,Logs& out){
 double first=0,prev=0,fx=0;
 for(int k=0;k<5;++k){
  const Wheel w=rig(t,spec,4000,.15,-.04*k);
  record(out,"brake",id,k,w);
  CHECK(w.use>=1 && w.fy>0);
  if(k==0)first=std::abs(w.fy);
  else CHECK(std::abs(w.fy)<=prev && w.fx<fx);
  prev=std::abs(w.fy);fx=w.fx;
 }
 std::printf("P08 ID %d 5 points |Fy| %.2f -> %.2f N\n",id,first,prev);
}

int main(int argc,char** argv){
 bool csv=false;
 auto cars=fixtures();
 for(int i=1;i<argc;++i){
  const std::string arg=argv[i];
  if(arg=="--csv")csv=true;
  else if(arg=="--cars" && i+1<argc){
   std::vector<Persona> drivers;cars.clear();
   CHECK(loadCars(argv[++i],cars,drivers) && cars.size()==6);
  }else return 2;
 }
 Logs logs(csv);
 const auto t=flat();
 loads(t,logs);
 int id=0;
 for(const auto& spec:cars){
  ++id;
  const auto direct=run(t,spec,id,0,logs);
  const auto left=run(t,spec,id,1,logs),right=run(t,spec,id,-1,logs);
  CHECK(direct.size()==1 && std::abs(direct[0].ay)<.01);
  CHECK(left.size()==right.size() && left.size()>=2 && left.size()<12);
  double worst=0,maxRatio=0;
  for(size_t k=0;k<left.size();++k){
   const auto& l=left[k];const auto& r=right[k];
   CHECK(l.ay>0 && r.ay<0 && l.steer>0 && r.steer<0);
   const double diff=2*std::abs(l.ay+r.ay)/(l.ay-r.ay);
   worst=std::max(diff,worst);
   maxRatio=std::max({maxRatio,l.ratio,r.ratio});
   CHECK(diff<=.01);
  }
  std::printf("P01 ID %d held %zu stages to %zu m/s, ay %.5f/%.5f m/s2, worst %.6f%%, max force/cap %.9f\n",
   id,left.size(),8+2*left.size(),left.back().ay,right.back().ay,100*worst,maxRatio);
  braking(t,spec,id,logs);
  pedalSweep(t,spec,id,logs);
 }
 logs.close();
}
