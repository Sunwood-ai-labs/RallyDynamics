// AIドライバー: 走行ラインの事前計算と、その場の判断（横位置の候補を先読みして費用で選ぶ）。台本や軌跡の再生はしない。
#pragma once
#include "spec.h"
#include <random>
namespace ag{
enum State{PACE,FOLLOW,DRAFT,ATTACK,DEFEND,YIELD,RECOVER,DONE,NSTATE};
static const char*const StateName[]={"PACE","FOLLOW","DRAFT","ATTACK","DEFEND","YIELD","RECOVER","DONE"};
// 1台ぶんの走行ライン: 通れる幅の中で曲率の2乗和を最小にする（五重対角の連立＋射影）
struct Line{std::vector<double>n,k,bl,br,v,dn,ln[8],lk[8];   // 横位置, 曲率, 左右の端, 速さの上限, 横位置の傾き, 候補レーンの位置と曲率
 void build(const Track&t,const Spec&s){int N=t.n;bl.resize(N);br.resize(N);for(int i=0;i<N;i++){double R=std::fabs(t.K[i]),sw=R*s.front*s.front*.55,tr=t.st[i]==2?.35:0;double hw=s.half+.12;double L=std::min(t.W[i]/2+.10-tr,t.limL[i]-.30),Q=std::min(t.W[i]/2+.10-tr,t.limR[i]-.30);bl[i]=L-hw-(t.K[i]<0?sw:0);br[i]=-(Q-hw-(t.K[i]>0?sw:0));if(bl[i]<br[i]+.1){double m=(bl[i]+br[i])/2;bl[i]=m+.05;br[i]=m-.05;}}
  {auto a=bl,b=br;for(int i=0;i<N;i++)for(int j=std::max(0,i-4);j<=std::min(N-1,i+4);j++){a[i]=std::min(a[i],bl[j]);b[i]=std::max(b[i],br[j]);}bl=Track::gauss(a,2);br=Track::gauss(b,2);for(int i=0;i<N;i++)if(bl[i]<br[i]+.1){double m=(bl[i]+br[i])/2;bl[i]=m+.05;br[i]=m-.05;}}
  // A=Dx'Dx+Dy'Dy+eps  (帯幅2)
  std::vector<double>d0(N),d1(N),d2(N),b(N);const double c[3]={1,-2,1};for(int r=0;r<N-2;r++){double X=0,Y=0;for(int j=0;j<3;j++){X+=c[j]*t.P[r+j].x;Y+=c[j]*t.P[r+j].y;}for(int j=0;j<3;j++){double nx=-t.ty[r+j],ny=t.tx[r+j];b[r+j]-=c[j]*(nx*X+ny*Y);for(int l=j;l<3;l++){double q=c[j]*c[l]*(nx*-t.ty[r+l]+ny*t.tx[r+l]);(l==j?d0:l==j+1?d1:d2)[r+j]+=q;}}}
  const double rho=2e-3;for(auto&x:d0)x+=1e-6+rho;std::vector<double>D(N),l1(N),l2(N);for(int i=0;i<N;i++){D[i]=d0[i]-(i>0?l1[i-1]*l1[i-1]*D[i-1]:0)-(i>1?l2[i-2]*l2[i-2]*D[i-2]:0);if(i<N-1)l1[i]=(d1[i]-(i>0?l1[i-1]*l2[i-1]*D[i-1]:0))/D[i];if(i<N-2)l2[i]=d2[i]/D[i];}
  std::vector<double>z(N),la(N),e(N);for(int it=0;it<1200;it++){for(int i=0;i<N;i++){e[i]=b[i]+rho*(z[i]-la[i])-(i>0?l1[i-1]*e[i-1]:0)-(i>1?l2[i-2]*e[i-2]:0);}for(int i=0;i<N;i++)e[i]/=D[i];for(int i=N-1;i>=0;i--)e[i]-=(i<N-1?l1[i]*e[i+1]:0)+(i<N-2?l2[i]*e[i+2]:0);for(int i=0;i<N;i++){z[i]=clampd(e[i]+la[i],br[i],bl[i]);la[i]+=e[i]-z[i];}}
  n=Track::gauss(z,2.5);for(int i=0;i<N;i++)n[i]=clampd(n[i],br[i],bl[i]);std::vector<double>X(N),Y(N);for(int i=0;i<N;i++){X[i]=t.P[i].x-t.ty[i]*n[i];Y[i]=t.P[i].y+t.tx[i]*n[i];}k.assign(N,0);dn.assign(N,0);for(int i=2;i<N-2;i++){double x1=(X[i+2]-X[i-2]),y1=(Y[i+2]-Y[i-2]),x2=(X[i+2]-2*X[i]+X[i-2]),y2=(Y[i+2]-2*Y[i]+Y[i-2]),q=std::pow(x1*x1+y1*y1,1.5)/8;k[i]=(x1/2*y2-y1/2*x2)/std::max(q,1e-6);dn[i]=(n[i+1]-n[i-1])*.5;}k=Track::gauss(k,1.5);v.assign(N,30);
  // 候補レーンも走行ラインと同じく、ならした形から曲がりを計算する（切り替えで舵が暴れないように）
  static const double Qs[8]={0,-1,-.62,-.25,.1,.45,.72,1};for(int m=1;m<8;m++){std::vector<double>q(N);for(int i=0;i<N;i++)q[i]=lerpd(br[i],bl[i],(Qs[m]+1)/2);q=Track::gauss(q,8);for(int i=0;i<N;i++)q[i]=clampd(q[i],br[i],bl[i]);q=Track::gauss(q,2.5);ln[m]=q;lk[m]=curvature(t,q);}}
 static std::vector<double>curvature(const Track&t,const std::vector<double>&n){int N=t.n;std::vector<double>X(N),Y(N),k(N,0);for(int i=0;i<N;i++){X[i]=t.P[i].x-t.ty[i]*n[i];Y[i]=t.P[i].y+t.tx[i]*n[i];}for(int i=2;i<N-2;i++){double x1=(X[i+2]-X[i-2]),y1=(Y[i+2]-Y[i-2]),x2=(X[i+2]-2*X[i]+X[i-2]),y2=(Y[i+2]-2*Y[i]+Y[i-2]),q=std::pow(x1*x1+y1*y1,1.5)/8;k[i]=(x1/2*y2-y1/2*x2)/std::max(q,1e-6);}return Track::gauss(k,1.5);}
};
inline double brakeTrust(double mass){return 1-.2*clampd((mass-1300)/1000,0.,1.);}   // 重い車ほど手前から止まる
struct Grip{double muF=1.2,muR=1.2,df=0,drag=.8,pw=1.5e5,mass=1200,vmax=60,tr=1.;;double roll=1e9;};   // ドライバーの見積もり
struct Driver{
 Persona me;Line ln;std::mt19937 rg;int id=0,mode=0,state=PACE,target=-1,rival=-1;double q=0,modeT=0,follow=0,stuck=0,recT=0,errT=-1,errK=0,noise=0,nextErr=30,est=1,save=0,defT=-9,held=0,dirty=0;bool braking=false;std::string why;
 static constexpr int NP=30;double ps=0,pd=3,pn[NP]={},pv[NP]={};int pc=0;double nowLat=0;int resets=0,recovers=0,errors=0,offs=0;bool off=false;double offT=0,errD=0,rec=0,chg=0,lastEv=-9,gapF=99,gapB=99;int lim=0;
 // いまの計画 = 目標の横位置(mode) + ずれの5次式。引き直すときは前の計画の位置・傾き・曲がりを引き継ぐ
 double e0=0,e1=0,e2=0,eD=30,eS=-1;int eM=0;struct Pt{double n,d1,d2,k;};
 Pt goal(const Track&t,double s,int m)const{auto f=[&](double x){return t.at(m==0?ln.n:ln.ln[m],x);};double a=f(s-2),b=f(s),c=f(s+2);Pt p{b,(c-a)/4,(a-2*b+c)/4,0};p.k=t.at(m==0?ln.k:ln.lk[m],s);return p;}
 static Pt dev(double x,double a0,double a1,double a2,double D){double u=clampd(x/D,0,1),u2=u*u,u3=u2*u;if(u>=1)return{0,0,0,0};double b=a1*D,c=a2*D*D;
  return{a0*(1-10*u3+15*u3*u-6*u3*u2)+b*(u-6*u3+8*u3*u-3*u3*u2)+c*(.5*u2-1.5*u3+1.5*u3*u-.5*u3*u2),(a0*(-30*u2+60*u3-30*u3*u)+b*(1-18*u2+32*u3-15*u3*u)+c*(u-4.5*u2+6*u3-2.5*u3*u))/D,(a0*(-60*u+180*u2-120*u3)+b*(-36*u+96*u2-60*u3)+c*(1-9*u+18*u2-10*u3))/(D*D),0};}
 Pt path(const Track&t,double s)const{Pt g=goal(t,s,eM),d=dev(s-eS,e0,e1,e2,eD);return{g.n+d.n,g.d1+d.d1,g.d2+d.d2,g.k+d.d2};}
 double uni(){return (rg()>>5)/134217728.;}double nrm(){double s=0;for(int i=0;i<6;i++)s+=uni();return(s-3)*1.414;}
 // いまのタイヤ・空力から、出せる横と縦の見積もりを作る（温度・摩耗は計器で見える値）
 static Grip feel(const Car&c){Grip g;const Spec&s=c.sp;double W=s.mass*9.81,F=c.statF()*2,R=c.statR()*2;double tF=std::min(c.wh[0].thermal,c.wh[1].thermal),tR=std::min(c.wh[2].thermal,c.wh[3].thermal);
  auto ax=[&](double N,double track,double m){double lt=.5*std::min(N*.85,N*1.15*s.cgz/(track/2)),o=N/2+lt,i=N/2-lt;return m*(c.ty.load(o)*o+c.ty.load(i)*i)/N;};g.muF=ax(F,s.trF,s.mu*s.muF)*tF;g.muR=ax(R,s.trR,s.mu*s.muR)*tR;double q=.5*1.225*s.area;g.df=q*(s.clF+s.clR)/s.mass;g.drag=q*s.cd/s.mass;g.pw=s.kW*1000*s.eff*.94/s.mass;g.mass=s.mass;g.roll=9.81*std::min(s.trF,s.trR)/(2*s.cgz)*.82;g.vmax=s.redline/9.5493/(s.gear.back()*s.fd)*s.rR*.985;g.tr=s.driveF>0?.92:(.5-s.cgx/s.wb+.12);(void)W;return g;}
 // 横に使える加速度（m/s2）。kv は路面の縦の曲がり
 static double alat(const Grip&g,double road,double v2,double kv,double dfk){return std::max(1.5,std::min(g.roll,std::min(g.muF,g.muR*1.04)*road*(9.81+clampd(kv,-.02,.02)*v2+g.df*dfk*v2)));}   // 横転しない範囲に抑える
 double roadAt(const Track&t,double s,double la)const{return std::min(t.grip(s,la-.7),t.grip(s,la+.7))*(1-.36*t.wetness(s,la))*(t.shaded(s,la)?.995:1);}
 // 全コースの速さの上限（後ろから止まれる速さ）
 void profile(const Track&t,const Car&c,double margin){Grip g=feel(c);int N=t.n;auto&V=ln.v;static thread_local std::vector<double>gr;gr.resize(N);for(int i=0;i<N;i++){double r=roadAt(t,i,ln.n[i]);gr[i]=r;double k=std::fabs(ln.k[i]),v=70;for(int j=0;j<4;j++)v=std::min(g.vmax,std::sqrt(alat(g,r,v*v,t.Kv[i],1)*margin/std::max(k,1e-4)));V[i]=v;}
  for(int i=N-2;i>=0;i--){double gz=(t.P[i+1].z-t.P[i].z)*9.81,v2=V[i+1]*V[i+1],al=alat(g,gr[i],v2,t.Kv[i],1),u=clampd(v2*std::fabs(ln.k[i])/al,0,1),ab=al*.72*brakeTrust(g.mass)*std::sqrt(std::max(0.,1-u*u*.92))*margin+g.drag*v2+gz;V[i]=std::min(V[i],std::sqrt(v2+2*std::max(ab,.8)));}}
 void init(const Track&t,const Car&c,const Persona&p,int i,unsigned seed){me=p;id=i;rg.seed(seed*7919u+i*104729u+17u);ln.build(t,c.sp);nextErr=15+uni()*50;est=1+nrm()*.016;for(int k=0;k<20;k++)rg();}
};
}
