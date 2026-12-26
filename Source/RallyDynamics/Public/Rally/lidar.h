// LiDAR: 屋根の上の360度・水平1面の距離センサー（20 Hz）と、その点群だけから相手の車を見つけて追う処理。
// 近似: 1面だけ（起伏や高さは見ない）。当たる物は左右の壁と車の箱だけ（建物や観客は無い）。自分の位置・向き・コース地図は分かっている前提。
#pragma once
#include "vehicle.h"
#include <random>
namespace ag{
struct Obj{double s=0,n=0,vs=0,vn=0;int hits=0,miss=0,truth=-1;};   // truth は記録と表示の照合用（AIの判断には使わない）
struct Lidar{
 static constexpr int NR=720;static constexpr double HALF=.95,LEN=4.1,NOISE=.03,DROP=.01;
 std::mt19937 rg;float r[NR]={},bg[NR]={};double h=0,last=-1;V3 o;std::vector<Obj>obj;std::vector<V3>pts;
 void reset(unsigned sd){rg.seed(sd);obj.clear();pts.clear();last=-1;for(int k=0;k<NR;k++)r[k]=bg[k]=0;}
 double uni(){return (rg()>>5)/134217728.;}
 V3 ray(int k)const{double a=h+3.14159265358979+k*6.28318530717959/NR;return{std::cos(a),std::sin(a),0};}   // 0番は真後ろ
 // 線分 A-B に当たる光線だけを調べる
 void seg(float*d,V3 A,V3 B)const{const double pi_=3.14159265358979,st=2*pi_/NR;double ax=A.x-o.x,ay=A.y-o.y,bx=B.x-o.x,by=B.y-o.y,a0=std::atan2(ay,ax),da=std::atan2(ax*by-ay*bx,ax*bx+ay*by);if(da<0){a0+=da;da=-da;}double u0=a0-h-pi_;u0-=std::floor(u0/(2*pi_))*2*pi_;
  for(int k=int(std::ceil(u0/st));k*st<=u0+da;k++){V3 u=ray(k%NR);double ex=bx-ax,ey=by-ay,den=u.x*ey-u.y*ex;if(std::fabs(den)<1e-9)continue;double t=(ax*ey-ay*ex)/den,w=(ax*u.y-ay*u.x)/den;if(w>=-1e-3&&w<=1.001&&t>0&&t<d[k%NR])d[k%NR]=float(t);}}
 void scan(const Track&t,const std::vector<Car>&c,int me,double now,double range){const Car&k=c[me];o=k.p;V3 f=k.fwd();h=std::atan2(f.y,f.x);double s0=k.loc.s;
  for(int i=0;i<NR;i++)bg[i]=float(range);
  if(range>0){auto wall=[&](double s,int sd){V3 p=t.center(s),d=t.dir(s);double l=t.limit(s,sd)*sd;return V3(p.x-d.y*l,p.y+d.x*l,0);};double a=std::max(0.,s0-range),b=std::min(t.n-1.,s0+range);for(int sd=-1;sd<=1;sd+=2){V3 A=wall(a,sd);for(double s=a+2;s<=b;s+=2){V3 B=wall(s,sd);seg(bg,A,B);A=B;}}}   // 地図から分かる壁
  for(int i=0;i<NR;i++)r[i]=bg[i];
  if(range>0)for(int j=0;j<int(c.size());j++)if(j!=me){const Car&q=c[j];V3 d=q.p-o;if(std::fabs(d.z)>1.7||d.x*d.x+d.y*d.y>(range+4)*(range+4))continue;V3 u=q.fwd();u.z=0;u=u.unit();V3 n(-u.y,u.x,0),m=q.p+u*((q.sp.front-q.sp.rear)/2-q.sp.cgx);double hx=(q.sp.front+q.sp.rear)/2,hy=q.sp.half;V3 P[4]={m+u*hx+n*hy,m+u*hx-n*hy,m-u*hx-n*hy,m-u*hx+n*hy};for(int e=0;e<4;e++)seg(r,P[e],P[(e+1)%4]);}
  for(int i=0;i<NR;i++)if(r[i]<range){if(uni()<DROP){r[i]=float(range);continue;}double g=0;for(int z=0;z<6;z++)g+=uni();r[i]+=float((g-3)*1.414*NOISE);}
  detect(t,now,range,s0,k.speed());}
 void detect(const Track&t,double now,double range,double s0,double v0){
  struct P{V3 p;double r;};std::vector<std::vector<P>>cl;pts.clear();
  for(int i=0;i<NR;i++){if(r[i]>=range-.05)continue;V3 p=o+ray(i)*r[i];pts.push_back(p);if(r[i]>bg[i]-.5)continue;   // 壁は地図と同じ距離なので除く
   if(cl.empty()||(p-cl.back().back().p).len()>.9+.012*r[i])cl.push_back({});cl.back().push_back({p,r[i]});}
  if(cl.size()>1&&(cl.front().front().p-cl.back().back().p).len()<.9){cl.front().insert(cl.front().end(),cl.back().begin(),cl.back().end());cl.pop_back();}
  V3 d0=t.dir(s0);Loc me=t.locate(o.x,o.y,s0);std::vector<Obj>det;
  for(auto&c:cl){if(c.size()<2&&c[0].r<50)continue;double sa=1e9,sb=-1e9,na=1e9,nb=-1e9;for(auto&q:c){V3 d=q.p-o;Loc l=t.locate(q.p.x,q.p.y,s0+d.x*d0.x+d.y*d0.y);sa=std::min(sa,l.s);sb=std::max(sb,l.s);na=std::min(na,l.lat);nb=std::max(nb,l.lat);}
   Obj z;z.s=sb-sa>2.5?(sa+sb)/2:sa>s0?sa+LEN/2:sb-LEN/2;   // 見えている面から車の中心を推定
   z.n=nb-na>1.5?(na+nb)/2:na>me.lat?na+HALF:nb-HALF;det.push_back(z);}
  double dt=last<0?0:now-last;last=now;std::vector<char>used(det.size(),0);
  for(auto&q:obj){q.s+=q.vs*dt;q.n+=q.vn*dt;int best=-1;double bd=1;for(size_t i=0;i<det.size();i++)if(!used[i]){double a=(det[i].s-q.s)/4.,b=(det[i].n-q.n)/1.8,e=a*a+b*b;if(e<bd){bd=e;best=int(i);}}
   if(best<0){q.miss++;q.vn*=.8;continue;}used[best]=1;double es=det[best].s-q.s,en=det[best].n-q.n;q.s+=.5*es;q.n+=.5*en;if(dt>0){q.vs+=.2*es/dt;q.vn+=.1*en/dt;q.vn=clampd(q.vn,-4,4);}q.hits++;q.miss=0;}
  obj.erase(std::remove_if(obj.begin(),obj.end(),[](const Obj&q){return q.miss>(q.hits>3?16:2);}),obj.end());   // 陰に入っても0.8秒は覚えている
  for(size_t i=0;i<det.size();i++)if(!used[i]){bool near=false;for(auto&q:obj)if(std::fabs(q.s-det[i].s)<3.5&&std::fabs(q.n-det[i].n)<1.6)near=true;if(near)continue;Obj z=det[i];z.vs=std::max(v0,0.);z.hits=1;obj.push_back(z);}}
};
}
