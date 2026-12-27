#include "Rally/vehicle.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>

using namespace ag;
#define CHECK(expr) do { if(!(expr)){std::fprintf(stderr,"line %d: %s\n",__LINE__,#expr);std::exit(1);} } while(false)

static Track flat(){
 Track t;
 t.n=256;t.m=81;t.off0=-10;t.doff=.25;
 for(int i=0;i<t.n;++i)t.P.emplace_back(i,0,0);
 t.tx.assign(t.n,1);t.ty.assign(t.n,0);t.K=t.Kv=t.ty;
 t.W.assign(t.n,10);t.limL=t.limR=t.W;
 t.H.assign(t.n*t.m,0);t.G.assign(t.n*t.m,200);
 return t;
}

static V3 sample(const Car& car){
 V3 sum;
 for(const Wheel& a:car.wh){
  CHECK(std::isfinite(a.fx)&&std::isfinite(a.fy)&&std::isfinite(a.fz));
  CHECK(std::isfinite(a.kap)&&std::isfinite(a.alp)&&std::isfinite(a.use));
  CHECK(a.use>=0 && a.fz>=0 && a.hit==(a.fz>0));
  if(!a.hit) CHECK(a.fx==0 && a.fy==0 && a.fz==0);
  sum+=V3(a.fx,a.fy,a.fz);
 }
 return sum;
}

static bool same(V3 a,V3 b){return a.x==b.x && a.y==b.y && a.z==b.z;}

int main(){
 const Track t=flat();
 constexpr double dt=.002;
 Car start;
 start.place(t,50,0);
 start.v={15,0,0}; // Below the first upshift at the start of the sample.
 for(int i=0;i<4;++i)start.wh[i].om=start.v.x/(i<2?start.sp.rF:start.sp.rR);
 auto drive=[&](Input input){
  Car c=start;
  c.in=input;
  for(int i=0;i<120;++i)c.step(t,dt);
  for(const Wheel& a:c.wh)CHECK(a.hit);
  return c;
 };
 const Car straight=drive({.5,0,0}),brake=drive({0,.6,0});
 const Car left=drive({0,0,.06}),right=drive({0,0,-.06});
 const V3 s=sample(straight),b=sample(brake),l=sample(left),r=sample(right);
 // Sequential suspension updates introduce small left/right differences.
 constexpr double toleranceN=1;
 CHECK(s.x>0 && std::abs(s.y)<toleranceN);
 CHECK(std::abs(s.z-start.sp.mass*9.81)<.1*start.sp.mass*9.81);
 for(const Wheel& a:straight.wh)CHECK(std::abs(a.fy)<toleranceN);
 for(const Wheel& a:brake.wh)CHECK(a.fx<0 && a.kap<0 && a.use>0);
 CHECK(b.x<0 && brake.v.x<start.v.x);
 CHECK(l.y>0 && r.y<0 && std::abs(l.y+r.y)<toleranceN);
 for(int i=0;i<4;++i){
  const Wheel& a=left.wh[i];
  const Wheel& mirror=right.wh[i^1];
  CHECK(std::abs(a.fy+mirror.fy)<toleranceN && std::abs(a.alp+mirror.alp)<1e-4);
  CHECK(std::abs(a.fz-mirror.fz)<toleranceN);
 }

 Car airborne=left;
 airborne.p.z+=1;
 for(int i=0;i<50;++i){
  airborne.step(t,dt);
  sample(airborne);
  for(const Wheel& a:airborne.wh)CHECK(!a.hit);
 }

 Car measured=start,control=start;
 for(int i=0;i<1000;++i){
  measured.in=control.in={i<500?.4:0.,i<500?0.:.3,i<500?.02:-.02};
  measured.step(t,dt);
  sample(measured);
  control.step(t,dt);
  CHECK(same(measured.p,control.p) && same(measured.v,control.v) && same(measured.w,control.w));
  CHECK(measured.q.w==control.q.w && measured.q.x==control.q.x &&
        measured.q.y==control.q.y && measured.q.z==control.q.z);
  for(int j=0;j<4;++j)CHECK(measured.wh[j].om==control.wh[j].om && measured.wh[j].spin==control.wh[j].spin);
 }
 std::printf("PASS 120 steps @ 2 ms, wheel sums N: straight Fx/Fy/Fz %.2f/%.2f/%.2f, brake Fx %.2f, turn Fy L/R %.2f/%.2f; airborne 4x50 zero; read/control 1000 identical\n",s.x,s.y,s.z,b.x,l.y,r.y);
}
