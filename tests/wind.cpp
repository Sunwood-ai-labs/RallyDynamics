#include "Rally/race.h"
#include <cstdio>
#include <cstdlib>
#include <limits>

using namespace ag;
static void check(bool ok,int line){
 if(!ok){std::fprintf(stderr,"failed at line %d\n",line);std::exit(1);}
}
#define CHECK(expr) check((expr),__LINE__)
static Track straight(){
 Track t;
 t.n=512;t.m=81;t.off0=-10;t.doff=.25;
 for(int i=0;i<t.n;++i)t.P.emplace_back(i,0,0);
 t.tx.assign(t.n,1);t.ty.assign(t.n,0);
 t.K.assign(t.n,0);t.Kv.assign(t.n,0);t.W.assign(t.n,12);
 t.H.assign(t.n*t.m,0);t.G.assign(t.n*t.m,200);
 return t;
}
static Race pairOnStraight(){
 Race r;
 r.t=straight();r.c.resize(2);r.tr.resize(2);
 for(int i=0;i<2;++i){
  Car& c=r.c[i];
  c.place(r.t,50+i*(15+c.sp.front+c.sp.rear),0);
  c.v={30,0,0};r.tr[i].init(r.t.n);
  r.tr[i].head=75;r.tr[i].vel.assign(r.t.n,30);
 }
 return r;
}
int main(){
 Race r=pairOnStraight();
 r.wake(0);
 Car car=r.c[0];
 car.in.throttle=.4;
 for(int i=0;i<1000;++i){
  car.step(r.t,.002);
  CHECK(std::isfinite(car.p.x)&&std::isfinite(car.dragN));
  #ifdef RALLY_DUMP_STEPS
  std::printf("%d %a %a %a %a %a %a %a %a %a\n",i,car.p.x,car.p.y,car.p.z,
              car.v.x,car.v.y,car.v.z,car.dragN,car.dfF,car.wk.drag);
  #endif
 }
#ifndef WIND_BASELINE
 CHECK(r.windMps().len()==0);
 CHECK(r.c[0].wk.drag>0 && r.c[0].wakeShift==0);
 auto sample=[&](double x,double y){
  CHECK(r.setWindMps(x,y));
  Car c=r.c[0];c.wk={};c.step(r.t,.002,r.windMps());return c;
 };
 const Car calm=sample(0,0),head=sample(-10,0),tail=sample(10,0);
 CHECK(head.airVelocity.x==40 && tail.airVelocity.x==20);
 CHECK(std::abs(head.dragN-4*tail.dragN)<1e-9);
 CHECK(head.dfF>calm.dfF && calm.dfF>tail.dfF);
 CHECK(sample(30,0).dragN==0);
 const Car left=sample(0,6),right=sample(0,-6);
 CHECK(left.airVelocity.y==-6 && right.airVelocity.y==6);
 CHECK(left.dragN==right.dragN && left.acc.y>0 && right.acc.y<0);
 CHECK(std::abs(left.acc.y+right.acc.y)<1e-9);
 auto wake=[&](double y,double lat){
  CHECK(r.setWindMps(0,y));r.c[0].loc.lat=lat;r.wake(0);return r.c[0];
 };
 const Car a=wake(6,3),b=wake(-6,-3),edge=wake(6,0),center=wake(0,0);
 CHECK(std::abs(a.wakeShift-3)<1e-9 && a.wakeShift==-b.wakeShift);
 CHECK(a.wk.drag==b.wk.drag && a.wk.drag==center.wk.drag && a.wk.drag>edge.wk.drag);
 CHECK(r.setWindMps(35,0));r.wake(0);
 CHECK(r.c[0].wk.drag==0 && r.c[0].wakeShift==0);
 CHECK(r.setWindMps(3,4));
 CHECK(!r.setWindMps(std::numeric_limits<double>::quiet_NaN(),0));
 CHECK(!r.setWindMps(0,std::numeric_limits<double>::infinity()));
 CHECK(!r.setWindMps(80,80));
 CHECK(r.windMps().x==3 && r.windMps().y==4);
 std::fprintf(stderr,"PASS drag N (head/calm/tail) %.6f %.6f %.6f; lateral m/s2 %.6f %.6f; shift m %.6f %.6f; wake fraction (peak/edge) %.9f %.9f; invalid 3/3\n",
 head.dragN,calm.dragN,tail.dragN,left.acc.y,right.acc.y,a.wakeShift,b.wakeShift,a.wk.drag,edge.wk.drag);
#endif
}
