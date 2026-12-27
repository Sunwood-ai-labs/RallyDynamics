#pragma once
#include <algorithm>
#include <cmath>

namespace ag {
struct TyrePressure {
 bool enabled=false;
 double coldGaugeKPa=200;
 double referenceC=20;

 bool configure(bool on,double cold,double ref){
  if(!on){ enabled=false; return true; }
  if(!std::isfinite(cold) || cold<80 || cold>350 ||
     !std::isfinite(ref) || ref< -40 || ref>80) return false;
  coldGaugeKPa=cold;
  referenceC=ref;
  enabled=true;
  return true;
 }

 // Sealed, constant volume. Gas follows core temperature; atmosphere is fixed.
 double gaugeKPa(double coreC)const{
  constexpr double atmosphere=101.325;
  const double gasC=std::isfinite(coreC)?std::clamp(coreC,-60.,200.):referenceC;
  const double absolute=(coldGaugeKPa+atmosphere)*(gasC+273.15)/(referenceC+273.15);
  return std::clamp(absolute-atmosphere,20.,600.);
 }

 // Synthetic tuning envelope, not measured tyre data. Peak at 240 kPa gauge.
 double gripScale(double coreC)const{
  if(!enabled) return 1.;
  const double error=(gaugeKPa(coreC)-240.)/100.;
  return std::max(.75,1.-.15*error*error);
 }
};
}
