// 熱海ゴースト: コース。座標は m, +Z上, 横は左が正。UEの型は使わない（UEモジュールと sim/run.cpp が同じ物を使う）
#pragma once
#include <vector>
#include <string>
#include <cmath>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <algorithm>
namespace ag{
struct V3{double x=0,y=0,z=0;V3(){}V3(double a,double b,double c):x(a),y(b),z(c){}
 V3 operator+(V3 o)const{return{x+o.x,y+o.y,z+o.z};}V3 operator-(V3 o)const{return{x-o.x,y-o.y,z-o.z};}V3 operator*(double k)const{return{x*k,y*k,z*k};}V3 operator-()const{return{-x,-y,-z};}
 V3&operator+=(V3 o){x+=o.x;y+=o.y;z+=o.z;return*this;}V3&operator-=(V3 o){x-=o.x;y-=o.y;z-=o.z;return*this;}
 double dot(V3 o)const{return x*o.x+y*o.y+z*o.z;}V3 cross(V3 o)const{return{y*o.z-z*o.y,z*o.x-x*o.z,x*o.y-y*o.x};}
 double len()const{return std::sqrt(dot(*this));}V3 unit()const{double l=len();return l>1e-12?*this*(1/l):V3(0,0,1);}};
inline double clampd(double x,double a,double b){return x<a?a:x>b?b:x;}
inline double lerpd(double a,double b,double t){return a+(b-a)*t;}
inline double sgn(double x){return x<0?-1.:1.;}
inline double smooth01(double x){x=clampd(x,0,1);return x*x*(3-2*x);}
struct Loc{double s=0,lat=0;};
struct Track{
 int n=0,m=0;double off0=0,doff=.25;std::vector<V3>P;std::vector<double>tx,ty,W,limL,limR,SW,K,Kv;std::vector<int>st;std::vector<uint8_t>kind;std::vector<float>H;std::vector<uint8_t>G;
 double finish=0;
 bool load(const std::string&f){
  FILE*q=nullptr;
#ifdef _MSC_VER
  if(fopen_s(&q,f.c_str(),"rb"))return false;
#else
  q=fopen(f.c_str(),"rb");
#endif
  if(!q)return false;char mg[4];int h[2];float o[2];bool ok=fread(mg,1,4,q)==4&&!memcmp(mg,"ATK1",4)&&fread(h,4,2,q)==2&&fread(o,4,2,q)==2;if(!ok){fclose(q);return false;}
  n=h[0];m=h[1];off0=o[0];doff=o[1];P.resize(n);tx.resize(n);ty=W=limL=limR=SW=K=Kv=tx;st.resize(n);kind.resize(n*2);
  for(int i=0;i<n;i++){float a[9];int s;uint8_t k[4];ok&=fread(a,4,9,q)==9&&fread(&s,4,1,q)==1&&fread(k,1,4,q)==4;P[i]={a[0],a[1],a[2]};tx[i]=a[3];ty[i]=a[4];W[i]=a[5];limL[i]=a[6];limR[i]=a[7];SW[i]=a[8];st[i]=s;kind[i*2]=k[0];kind[i*2+1]=k[1];}
  H.resize(size_t(n)*m);G.resize(size_t(n)*m);ok&=fread(H.data(),4,H.size(),q)==H.size()&&fread(G.data(),1,G.size(),q)==G.size();Sh.resize(G.size());if(fread(Sh.data(),1,Sh.size(),q)!=Sh.size())Sh.clear();fclose(q);
  std::vector<double>h0(n);double prev=std::atan2(ty[0],tx[0]);h0[0]=prev;for(int i=1;i<n;i++){double a=std::atan2(ty[i],tx[i]);while(a-prev>3.14159265358979)a-=6.28318530717959;while(a-prev<-3.14159265358979)a+=6.28318530717959;h0[i]=prev=a;}
  for(int i=0;i<n;i++){int a=std::max(i-2,0),b=std::min(i+2,n-1);K[i]=(h0[b]-h0[a])/(b-a);int c=std::max(i-8,0),d=std::min(i+8,n-1);Kv[i]=(P[d].z-2*P[i].z+P[c].z)/64.;if(d-c<16)Kv[i]=0;}
  K=gauss(K,1.5);finish=n-90;return ok;}
 static std::vector<double>gauss(const std::vector<double>&a,double sg){int r=int(3*sg+.5),n=int(a.size());std::vector<double>k(2*r+1),o(n);double t=0;for(int i=-r;i<=r;i++)t+=k[i+r]=std::exp(-.5*i*i/sg/sg);for(int i=0;i<n;i++){double x=0;for(int j=-r;j<=r;j++)x+=k[j+r]*a[size_t(clampd(i+j,0,n-1))];o[i]=x/t;}return o;}
 double at(const std::vector<double>&a,double s)const{s=clampd(s,0,n-1.001);int i=int(s);return lerpd(a[i],a[i+1],s-i);}
 V3 center(double s)const{double c=clampd(s,0,n-1.001);int i=int(c);V3 p=P[i]+(P[i+1]-P[i])*(c-i);double e=s-c;if(e!=0){p.x+=tx[i]*e;p.y+=ty[i]*e;}return p;}
 V3 dir(double s)const{s=clampd(s,0,n-1.001);int i=int(s);double f=s-i,x=lerpd(tx[i],tx[i+1],f),y=lerpd(ty[i],ty[i+1],f),l=std::hypot(x,y);return{x/l,y/l,0};}
 // 近い s を手掛かりに、平面上の点を (s,横) に直す
 Loc locate(double x,double y,double hint)const{double s=hint;for(int k=0;k<4;k++){V3 c=center(s),t=dir(s);double dx=x-c.x,dy=y-c.y,ds=dx*t.x+dy*t.y,la=dy*t.x-dx*t.y;double q=1-at(K,s)*la;ds/=clampd(q,.3,3);s+=clampd(ds,-6,6);s=clampd(s,0,n-1.001);if(std::fabs(ds)<1e-4)break;}
  V3 c=center(s),t=dir(s);return{s,(y-c.y)*t.x-(x-c.x)*t.y};}
 V3 point(double s,double lat,double dz=0)const{V3 c=center(s),t=dir(s);return{c.x-t.y*lat,c.y+t.x*lat,height(s,lat)+dz};}
 double height(double s,double lat)const{s=clampd(s,0,n-1.001);double u=clampd((lat-off0)/doff,0,m-1.001);int i=int(s),j=int(u);double a=s-i,b=u-j;const float*p=&H[size_t(i)*m+j],*q=p+m;// 車道の端の縁石（8 cmを超える差）は、傾斜にせずコース幅の位置（端）で段にする。傾斜にすると車輪が縁石に埋まる
  double he=at(W,s)/2,la=std::fabs(lat);if(std::fabs(la-he)<doff+.012){int side=lat<0?-1:1;double c=(side*he-off0)/doff;int in=int(side>0?std::floor(c-.2):std::ceil(c+.2)),out=int(side>0?std::ceil(c+.2):std::floor(c-.2));
   if(in>=0&&in<m&&out>=0&&out<m&&std::fabs(p[out-j]-p[in-j])>.08&&std::fabs(q[out-j]-q[in-j])>.08){int k=la<=he?in:out;if((la<=he&&la>std::fabs(off0+in*doff))||(la>he&&la<std::fabs(off0+out*doff)))return lerpd(p[k-j],q[k-j],a);}}
  return lerpd(lerpd(p[0],p[1],b),lerpd(q[0],q[1],b),a);}
 // 1マスの値: 0-200 = 摩擦の倍率*200
 std::vector<uint8_t>Sh;struct Wet{double s0,s1,amount; double center=0,halfWidth=0;};std::vector<Wet>wet;   // 日陰の地図、濡れた区間
 bool shaded(double s,double lat)const{if(Sh.empty())return false;int i=int(clampd(s+.5,0,n-1.)),j=int(clampd((lat-off0)/doff+.5,0,m-1.));return Sh[size_t(i)*m+j]>127;}
 // Positive lateral offsets point to the left. A zero half-width is reserved
 // for full-width entries written by the original three-field API.
 static bool validZone(double from,double to,double amount){
  return std::isfinite(from)&&std::isfinite(to)&&from<to&&amount>=0&&amount<=1;
 }
 bool addWetStrip(double from,double to,double centerM,double halfWidthM,double amount){
  if(!validZone(from,to,amount)||!std::isfinite(centerM)||
     !std::isfinite(halfWidthM)||halfWidthM<=0)return false;
  wet.push_back({from,to,amount,centerM,halfWidthM});
  return true;
 }
 double wetness(double s,double lat)const{
  double w=0;
  for(const auto&a:wet){
   if(s<=a.s0||s>=a.s1)continue;
   double local=a.amount*smooth01((s-a.s0)/5)*smooth01((a.s1-s)/5);
   if(a.halfWidth>0){
    const double inside=a.halfWidth-std::fabs(lat-a.center);
    local*=smooth01(inside/std::min(.25,a.halfWidth));
   }
   w=std::max(w,local);
  }
  return w;
 }
 double surfaceGrip(double s,double lat)const{return grip(s,lat)*(1-.36*wetness(s,lat));}
 double grip(double s,double lat)const{int i=int(clampd(s,0,n-1.)+.5),j=int(clampd((lat-off0)/doff+.5,0,m-1.));i=std::min(i,n-1);return G[size_t(i)*m+j]/200.;}
 V3 normal(double s,double lat)const{const double e=.35;double c=clampd(s,e,n-1.4-e),a=(height(c+e,lat)-height(c-e,lat))/(2*e),b=(height(s,lat+e)-height(s,lat-e))/(2*e);V3 t=dir(s);double q=1-at(K,s)*lat;a/=clampd(q,.3,3);return V3(-(t.x*a-t.y*b),-(t.y*a+t.x*b),1).unit();}
 double limit(double s,int side)const{return at(side>0?limL:limR,s);}
};
}
