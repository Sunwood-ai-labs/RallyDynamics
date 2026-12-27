#include "Rally/race.h"
#include <cassert>
#include <iostream>
#include <limits>

static ag::Track straight()
{
    ag::Track t;
    t.n=512; t.m=81; t.off0=-10; t.doff=.25; t.finish=t.n-90;
    for (int i=0; i<t.n; ++i) t.P.emplace_back(i,0,0);
    t.tx.assign(t.n,1); t.ty.assign(t.n,0); t.W.assign(t.n,16);
    t.limL.assign(t.n,8); t.limR=t.limL; t.SW=t.W;
    t.K.assign(t.n,0); t.Kv=t.K; t.st.assign(t.n,0);
    t.kind.assign(2*t.n,0); t.H.assign(t.n*t.m,0); t.G.assign(t.n*t.m,200);
    return t;
}

struct Stop { double distance, drift; };
static Stop stop(int side)
{
    auto t=straight();
    if (side==2) t.wet.push_back({0,300,1});
    else if (side!=0) assert(t.addWetStrip(0,300,side*2.0,2,1));
    ag::Car c;
    c.place(t,100,0);
    c.v={25,0,0};
    for (auto& w:c.wh) w.om=25/c.sp.rF;
    c.in.brake=1;
    for (int tick=0; tick<3000 && c.speed()>.5; ++tick) {
        c.step(t,.002);
        if (tick==0) {
            for (int i=0; i<4; ++i) {
                const bool wet=side==2 || ((i%2==0) ? side==1 : side==-1);
                assert(c.wh[i].wetness==(wet ? 1. : 0.));
                assert(std::abs(c.wh[i].grip-(wet ? .64 : 1.))<1e-9);
            }
        }
    }
    assert(std::abs(c.speed())<=.5 && std::isfinite(c.p.y));
    return {c.p.x-100,c.p.y};
}

int main()
{
    auto t=straight();
    const double inf=std::numeric_limits<double>::infinity();
    assert(!t.addWetStrip(30,30,0,1,1));
    assert(!t.addWetStrip(30,20,0,1,1));
    assert(!t.addWetStrip(10,30,0,0,1));
    assert(!t.addWetStrip(10,30,0,1,1.1));
    assert(!t.addWetStrip(10,30,inf,1,1));
    assert(!t.addWetStrip(10,30,0,1,std::nan("")));
    assert(t.wet.empty());
    t.wet.push_back({10,40,.4});
    assert(t.wetness(12.5,3)==.2 && t.wetness(20,-3)==.4);
    assert(t.addWetStrip(10,40,1,1,.8));
    assert(t.wetness(20,-1)==.4 && t.wetness(20,1)==.8);
    assert(t.wetness(20,0)==.4 && t.wetness(20,2)==.4);
    assert(t.wetness(10,1)==0 && t.wetness(40,1)==0);
    t.wet.clear();
    assert(t.wetness(20,1)==0);
    assert(t.addWetStrip(10,40,.7,.2,1));
    ag::Driver driver;
    assert(driver.roadAt(t,20,0)<driver.roadAt(t,20,-2));
    const auto dry=stop(0), left=stop(1), right=stop(-1), full=stop(2);
    std::cout<<"25 to 0.5 m/s, distance (m) dry="<<dry.distance<<" left="<<left.distance
             <<" right="<<right.distance<<" full="<<full.distance
             <<" drift (m) L="<<left.drift<<" R="<<right.drift<<std::endl;
    assert(dry.distance<left.distance && left.distance<full.distance);
    assert(std::abs(left.distance-right.distance)<.001);
    assert(left.drift*right.drift<0 && std::abs(left.drift+right.drift)<.001);
}
