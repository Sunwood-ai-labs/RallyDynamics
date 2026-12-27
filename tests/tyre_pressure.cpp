#include "Rally/vehicle.h"
#include <cassert>
#include <limits>
#include <cstdio>

static ag::Track flat(){
 ag::Track t;
 t.n=128; t.m=81; t.off0=-10;
 for(int i=0;i<t.n;++i) t.P.emplace_back(double(i),0.,0.);
 t.tx.assign(t.n,1); t.ty.assign(t.n,0); t.K=t.Kv=t.ty;
 t.W.assign(t.n,6); t.limL=t.limR=t.W;
 t.H.assign(t.n*t.m,0); t.G.assign(t.n*t.m,200);
 return t;
}

int main(){
 const auto t=flat();
 ag::Car car;
 car.place(t,40,0);
 car.v={12,1,0};
 for(auto& w:car.wh) w.om=28;
 auto stock=car;
 stock.step(t,.001);
 assert(stock.wh[0].hit && stock.wh[0].mu>0 && stock.wh[0].fy!=0);
 auto run=car;
 for(int i=0;i<500;++i) run.step(t,.001);
 std::printf("stock500 x=%.17g y=%.17g vx=%.17g mu=%.17g core=%.17g\n",
             run.p.x,run.p.y,run.v.x,run.wh[0].mu,run.wh[0].tc);
#ifndef PRESSURE_BASELINE
 ag::TyrePressure p;
 assert(!p.enabled && p.gripScale(180)==1);
 assert(p.configure(true,200,20));
 const double hot=p.gaugeKPa(80),cold=p.gaugeKPa(0);
 assert(std::abs(p.gaugeKPa(20)-200)<1e-10);
 assert(std::abs(hot-(200+301.325*60/293.15))<1e-10);
 assert(cold<200 && hot>200 && p.gaugeKPa(20)<hot);
 std::printf("gauge kPa at 0/20/80 C = %.6f / 200 / %.6f\n",cold,hot);
 const double nan=std::numeric_limits<double>::quiet_NaN();
 const double inf=std::numeric_limits<double>::infinity();
 for(double x:{nan,inf,-inf,79.,351.}) assert(!p.configure(true,x,20));
 for(double x:{nan,inf,-inf,-41.,81.}) assert(!p.configure(true,220,x));
 assert(p.enabled && p.coldGaugeKPa==200 && p.referenceC==20);
 assert(p.gaugeKPa(nan)==p.gaugeKPa(20) && p.gaugeKPa(inf)==p.gaugeKPa(20));
 assert(p.configure(true,80,80) && p.gaugeKPa(-1000)==20);
 assert(p.configure(true,350,-40) && p.gaugeKPa(1000)==600 && p.gripScale(200)==.75);
 auto tuned=car;
 assert(tuned.pressure[0].configure(true,140,64));
 assert(tuned.pressure[1].configure(true,240,64));
 assert(tuned.pressure[2].configure(true,340,64));
 tuned.step(t,.001);
 for(int i=0;i<4;++i){
  const double ratio=tuned.wh[i].mu/stock.wh[i].mu;
  assert(std::abs(ratio-((i==0||i==2)?.85:1.))<1e-12);
  std::printf("wheel %d mu ratio %.6f\n",i,ratio);
 }
 assert(std::abs(tuned.wh[0].fy)<std::abs(stock.wh[0].fy));
 assert(std::abs(tuned.wh[0].fx)<std::abs(stock.wh[0].fx));
 tuned.place(t,40,0);
 assert(tuned.pressure[0].coldGaugeKPa==140);
 auto off=car;
 assert(off.pressure[0].configure(true,100,0));
 assert(off.pressure[0].configure(false,nan,nan));
 for(int i=0;i<500;++i) off.step(t,.001);
 assert(off.p.x==run.p.x && off.v.y==run.v.y && off.wh[0].mu==run.wh[0].mu);
 std::puts("PASS");
#endif
}
