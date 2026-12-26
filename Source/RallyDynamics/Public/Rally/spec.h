// cars.txt の読み込み（車と運転手）
#pragma once
#include "vehicle.h"
#include <fstream>
#include <sstream>
#include <map>
namespace ag{
struct Persona{std::string name;double aggr=.6,defend=.6,nerve=.97,precise=.8,patience=6,smooth=.7;};
inline bool loadCars(const std::string&f,std::vector<Spec>&S,std::vector<Persona>&D){std::ifstream q(f);if(!q)return false;std::string ln;while(std::getline(q,ln)){std::istringstream i(ln);std::string k,n,w;if(!(i>>k)||k[0]=='#'||!(i>>n))continue;std::map<std::string,std::string>m;while(i>>w){auto e=w.find('=');if(e!=std::string::npos)m[w.substr(0,e)]=w.substr(e+1);}auto g=[&](const char*a,double&x){auto e=m.find(a);if(e!=m.end())x=std::stod(e->second);};
  if(k=="car"){Spec s;s.name=n;s.basis=m["basis"];
#define F(a) g(#a,s.a);
  F(mass)F(cgx)F(cgz)F(Iz)F(wb)F(trF)F(trR)F(rF)F(rR)F(front)F(rear)F(half)F(top)F(kW)F(rpmP)F(Nm)F(rpmT0)F(rpmT1)F(redline)F(fd)F(eff)F(shift)F(lag)F(driveF)F(lock)F(area)F(cd)F(clF)F(clR)F(hcp)F(ride)F(hGain)F(mu)F(muF)F(muR)F(brakeF)F(brakeG)F(maxSteer)F(hzF)F(hzR)F(zb)F(zr)F(arbF)F(arbR)F(bump)F(droop)F(mus)F(kt)F(camGain)F(cam0)
#undef F
  if(m.count("gears")){s.gear.clear();std::istringstream z(m["gears"]);std::string x;while(std::getline(z,x,','))s.gear.push_back(std::stod(x));}S.push_back(s);}
  else if(k=="driver"){Persona p;p.name=n;g("aggr",p.aggr);g("defend",p.defend);g("nerve",p.nerve);g("precise",p.precise);g("patience",p.patience);g("smooth",p.smooth);D.push_back(p);}}return !S.empty()&&S.size()==D.size();}
}
