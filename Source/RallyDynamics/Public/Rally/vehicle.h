// 車両の計算: 車体6自由度＋4輪それぞれの上下（ばね下）＋回転。縦横のすべりを合わせたタイヤ、2層の温度、摩耗、空力。
// 車体座標 +X前 +Y左 +Z上、SI。物理の式に基づく計算で、係数には仮定を含む（実車・実タイヤの測定には合わせていない）
#pragma once
#include "track.h"
#include "tyre_pressure.h"
#include "BrakeRotor.h"
namespace ag{
struct Quat{double w=1,x=0,y=0,z=0;
 V3 rot(V3 v)const{V3 q(x,y,z),t=q.cross(v)*2;return v+t*w+q.cross(t);}V3 inv(V3 v)const{V3 q(-x,-y,-z),t=q.cross(v)*2;return v+t*w+q.cross(t);}
 void add(V3 om,double h){Quat d{0,om.x*h*.5,om.y*h*.5,om.z*h*.5};double a=w-d.x*x-d.y*y-d.z*z,b=x+d.x*w+d.y*z-d.z*y,c=y-d.x*z+d.y*w+d.z*x,e=z+d.x*y-d.y*x+d.z*w,l=1/std::sqrt(a*a+b*b+c*c+e*e);w=a*l;x=b*l;y=c*l;z=e*l;}
 static Quat axes(V3 f,V3 l,V3 u){double m00=f.x,m10=f.y,m20=f.z,m01=l.x,m11=l.y,m21=l.z,m02=u.x,m12=u.y,m22=u.z,t=m00+m11+m22;Quat q;
  if(t>0){double s=std::sqrt(t+1)*2;q={s/4,(m21-m12)/s,(m02-m20)/s,(m10-m01)/s};}else if(m00>m11&&m00>m22){double s=std::sqrt(1+m00-m11-m22)*2;q={(m21-m12)/s,s/4,(m01+m10)/s,(m02+m20)/s};}else if(m11>m22){double s=std::sqrt(1+m11-m00-m22)*2;q={(m02-m20)/s,(m01+m10)/s,s/4,(m12+m21)/s};}else{double s=std::sqrt(1+m22-m00-m11)*2;q={(m10-m01)/s,(m02+m20)/s,(m12+m21)/s,s/4};}return q;}};
struct Spec{
 std::string name,basis;double mass=1200,cgx=0,cgz=.5,Iz=1400,wb=2.5,trF=1.5,trR=1.5,rF=.33,rR=.33; // cgx は軸距の中央から前が正
 double front=2.1,rear=2.0,half=.95,top=1.45;                       // 当たりの箱（軸距の中央から）
 double kW=180,rpmP=6500,Nm=300,rpmT0=3000,rpmT1=5500,redline=7200;std::vector<double>gear{3.2,2.2,1.7,1.35,1.1,.92};double fd=4.3,eff=.88,shift=.09,lag=0; // lag 過給の立ち上がり 秒
 double driveF=0,lock=.35;                                          // 前輪への配分（0=後輪駆動）、差動制限
 double area=2.1,cd=.38,clF=.12,clR=.22,hcp=.55,ride=.16,hGain=.5;  // 前面の面積、係数（clは下向きが正）、抵抗の効く高さ、床の高さ、車高への敏感さ
 double mu=1.40,muF=1,muR=1,brakeF=.6,brakeG=1.5,maxSteer=.6;
 double hzF=2.3,hzR=2.4,zb=.5,zr=.85,arbF=20000,arbR=14000,bump=.09,droop=.09,mus=38,kt=260000,camGain=.6,cam0=-.035;}; // ばねの固有振動数、縮み/伸びの減衰比、スタビライザー N m/rad、ストローク、ばね下、タイヤの縦ばね、キャンバー
struct TyreModel{double fz0=4000,loadSens=.12,kPeak=.105,aPeak=.135,slide=.16;   // 6台共通
 double Cs=6000,Cc=15000,Gsc=130,h0=8,hv=1.6,road=40,air=22,roadSun=38,roadShade=27,lowT=84,highT=102;
 double life=1.5e7,wearRate=4;                       // life J: 使い切るまでの仕事の目安。wearRate: 減りの倍率（1=現実相当の目安）
 double thermal(double ts,double tc)const{double t=.65*ts+.35*tc;return t<lowT?std::max(.80,1-.13*std::pow((lowT-t)/55,2)):t>highT?std::max(.72,1-.17*std::pow((t-highT)/45,2)):1.;}
 double worn(double w)const{return 1-.09*w-.16*smooth01((w-.72)/.28);}
 double load(double fz)const{return clampd(1-loadSens*(fz/fz0-1),.55,1.12);}
 double curve(double S)const{return S<1?S*(1.5-.5*S*S):1-slide*smooth01((S-1)/3.5);}};
// Per-contact memory in the wheel plane, in newtons. Wheel() clears it on placement.
struct TyreForceMemory {
 double x=0,y=0;
 void approach(double& fx,double& fy,double gainX,double gainY,double budget)const{
  fx=x+(fx-x)*gainX;
  fy=y+(fy-y)*gainY;
  // Unequal gains or a reduction in normal load can violate the current friction circle.
  const double magnitude=std::hypot(fx,fy);
  if(magnitude>budget&&magnitude>0){
   const double scale=budget/magnitude;
   fx*=scale;fy*=scale;
  }
 }
};
struct Wheel{TyreForceMemory memory;double om=0,x=0,vw=0,fz=0,fs=0,kap=0,alp=0,use=0,spin=0,steer=0,ts=70,tc=64,wear=0,mu=0,thermal=1,slipP=0,fx=0,fy=0,grip=1,wetness=0,camber=0,ground=0;bool hit=false,shade=false;V3 cp,nrm;};
struct Input{double throttle=0,brake=0,steer=0;bool reverse=false,hand=false;};
struct WakeIn{double drag=0,front=0,rear=0,cool=0;};   // 前の車の後ろで減る割合
struct Car{
 bool relaxationEnabled=false;
 double longitudinalM=.35,lateralM=.60;
 bool setTyreRelaxation(bool enabled,double longitudinal,double lateral){
  if(!(std::isfinite(longitudinal)&&std::isfinite(lateral)&&longitudinal>0&&lateral>0))return false;
  if(enabled!=relaxationEnabled||longitudinal!=longitudinalM||lateral!=lateralM)
   for(auto& wheel:wh)wheel.memory={};
  relaxationEnabled=enabled;
  longitudinalM=longitudinal;lateralM=lateral;
  return true;
 }
 bool brakeThermalsEnabled=false;
 BrakeRotor rotors[4];
 void setBrakeThermals(bool enabled){
  brakeThermalsEnabled=enabled;
  if(!enabled) for(auto& rotor:rotors) rotor=BrakeRotor{};
 }
 TyrePressure pressure[4]; // Setup survives placement and wheel state resets.
 Spec sp;TyreModel ty;V3 p,v,w,acc;Quat q;Wheel wh[4];Input in;WakeIn wk;int gear=1;double rpm=1200,shiftT=0,steer=0,thr=0,brk=0,boost=0,gripScale=1,ts0=70,gx=0,gy=0,gz=1,dfF=0,dfR=0,dragN=0,hF=0,hR=0;
 Loc loc;double hint[4]={};int wallHits=0;double wallT=-9,wallPower=0;
 V3 fwd()const{return q.rot({1,0,0});}V3 left()const{return q.rot({0,1,0});}V3 up()const{return q.rot({0,0,1});}double speed()const{return v.dot(fwd());}
 V3 hub(int i)const{double x=(i<2?1:-1)*sp.wb/2,y=(i%2?-1:1)*(i<2?sp.trF:sp.trR)/2;return{x-sp.cgx,y,(i<2?sp.rF:sp.rR)-sp.cgz};} // 0=左前 1=右前 2=左後 3=右後（重心から）
 V3 origin()const{return p+q.rot({-sp.cgx,0,-sp.cgz});}    // 軸距中央・設計地面の点
 double torque(double r)const{double wP=sp.rpmP*.104719755,Tp=sp.kW*1000/wP;if(r<sp.rpmT0)return sp.Nm*(.55+.45*smooth01((r-900)/(sp.rpmT0-900)));if(r<sp.rpmT1)return sp.Nm;if(r<sp.rpmP)return lerpd(sp.Nm,Tp,(r-sp.rpmT1)/(sp.rpmP-sp.rpmT1));if(r<sp.redline)return Tp*lerpd(1,.86,(r-sp.rpmP)/(sp.redline-sp.rpmP));return 0;}
 double statF()const{return sp.mass*9.81*(.5+sp.cgx/sp.wb)*.5;}double statR()const{return sp.mass*9.81*(.5-sp.cgx/sp.wb)*.5;}
 double cda()const{return sp.area*sp.cd;}
 void place(const Track&t,double s,double lat){V3 f=t.dir(s),n=t.normal(s,lat);V3 l=n.cross(f).unit();f=l.cross(n);q=Quat::axes(f,l,n);V3 g=t.point(s,lat);p=g+q.rot({sp.cgx,0,sp.cgz});v=w=acc=V3();loc={s,lat};gear=1;rpm=1200;steer=thr=brk=boost=0;for(int i=0;i<4;i++){double wr=wh[i].wear;wh[i]=Wheel();wh[i].wear=wr;wh[i].ts=ts0;wh[i].tc=ts0-6;hint[i]=s;}}
 V3 airVelocity; // Last physics sample, world m/s relative to air.
 double wakeShift=0; // Strongest contributing wake, metres to track left.
 void step(const Track&t,double dt,V3 wind={}){
  V3 F,M,U=up(),FW=fwd(),LF=left();const double g=9.81,vx=speed(),av=std::fabs(vx);
  steer+=clampd(clampd(in.steer,-sp.maxSteer,sp.maxSteer)-steer,-3.2*dt,3.2*dt);thr+=clampd(in.throttle-thr,-9*dt,6*dt);brk+=clampd(in.brake-brk,-12*dt,9*dt);
  const double sF=statF(),sR=statR(),mF=sF/g-sp.mus,mR=sR/g-sp.mus,kF=mF*std::pow(6.2832*sp.hzF,2),kR=mR*std::pow(6.2832*sp.hzR,2);
  V3 vc[4],cp[4],vh[4];
  // --- 接地とばね
  for(int i=0;i<4;i++){Wheel&a=wh[i];bool f=i<2;double r=f?sp.rF:sp.rR,ss=f?sF:sR,r0=r+ss/sp.kt;V3 hb=q.rot(hub(i)),h=p+hb+U*a.x;vh[i]=v+w.cross(hb);
   Loc l=t.locate(h.x,h.y,hint[i]);V3 n=t.normal(l.s,l.lat);double z=t.height(l.s,l.lat);V3 c=h-n*((h-V3(h.x,h.y,z)).dot(n));l=t.locate(c.x,c.y,l.s);z=t.height(l.s,l.lat);n=t.normal(l.s,l.lat);hint[i]=l.s;
   double d=(h-V3(c.x,c.y,z)).dot(n),pen=r0-d;V3 vn=vh[i]+U*(a.vw-vh[i].dot(U));double N=U.dot(n)>.3&&pen>0?std::max(0.,sp.kt*pen-900*vn.dot(n)):0;N=std::min(N,ss*8);
   a.nrm=n;a.cp=V3(c.x,c.y,z);a.ground=d-r;a.fz=N;a.hit=N>0;a.steer=f?steer:0;cp[i]=c;vc[i]=v+w.cross(c-p);
   a.shade=t.shaded(l.s,l.lat);a.wetness=t.wetness(l.s,l.lat);a.grip=t.grip(l.s,l.lat)*(1-.36*a.wetness);}
  for(int i=0;i<4;i++){Wheel&a=wh[i];bool f=i<2;double k=f?kF:kR,ms=f?mF:mR,cc=2*std::sqrt(k*ms),xd=a.vw-vh[i].dot(U),tr=f?sp.trF:sp.trR;
   double fs=ms*g+k*a.x+cc*(xd>0?sp.zb:sp.zr)*clampd(xd,-2.5,2.5)+(f?sp.arbF:sp.arbR)*(a.x-wh[i^1].x)/(tr*tr);
   if(a.x>sp.bump*.7)fs+=k*(a.x-sp.bump*.7)*2.5;if(a.x>sp.bump)fs+=250000*(a.x-sp.bump);     // 縮みきり
   if(a.x<-sp.droop)fs+=120000*(a.x+sp.droop);else fs=std::max(fs,0.);                         // 伸びきり
   a.fs=fs;V3 N=a.nrm*a.fz;double nu=N.dot(U);a.vw+=dt*((nu-fs)/sp.mus-g*U.z);a.x+=dt*(a.vw-vh[i].dot(U));a.x=clampd(a.x,-sp.droop-.05,sp.bump+.06);
   V3 Fs=U*fs;F+=Fs;M+=q.rot(hub(i)).cross(Fs);V3 Np=N-U*nu;F+=Np;M+=(cp[i]-p).cross(Np);
   double lean=LF.dot(a.nrm);double sd=i%2?-1:1;a.camber=sp.cam0-lean*sd-sp.camGain*a.x*.9;}        // 路面に対する傾き（負=上が内側）
  // --- 駆動
  const double df=sp.driveF,R=in.reverse?-sp.gear[0]*sp.fd:sp.gear[gear-1]*sp.fd;double wd=(wh[0].om+wh[1].om)*.5*df+(wh[2].om+wh[3].om)*.5*(1-df),er=wd*R*9.5493;
  auto rp=[&](int k){return av/sp.rR*sp.gear[k]*sp.fd*9.5493;};
  if(shiftT>0)shiftT-=dt;else if(!in.reverse){int k=gear;if(std::max(rp(gear-1),.6*er+.4*rp(gear-1))>sp.redline*.965&&gear<int(sp.gear.size())&&brk<.3)k++;else if(gear>1&&rp(gear-2)<sp.redline*(brk>.2?.90:.80))k--;if(k!=gear){gear=k;shiftT=sp.shift;}}
  double launch=lerpd(1000,sp.rpmT0+600,smooth01(thr*1.5));rpm+=clampd(std::max(er,av<14?launch*clampd(1.2-av/14,0,1):0.)-rpm,-30000*dt,30000*dt);rpm=clampd(rpm,900,sp.redline*1.03);
  boost+=clampd(thr*smooth01((rpm-1500)/2200)-boost,-3*dt,dt/std::max(sp.lag,.02));
  double Te=0;if(shiftT<=0){Te=thr*torque(rpm)*(sp.lag>0?.62+.38*boost:1);if(er>1500)Te-=(1-thr)*sp.Nm*.17*clampd(er/sp.redline,0,1);if(er>sp.redline*1.01)Te=std::min(Te,0.);}
  double kd=0;for(int i=0;i<4;i++)if((i<2?df:1-df)>0)kd=std::max(kd,wh[i].kap*sgn(R));if(Te>0)Te*=clampd(1-(kd-.09)/.09,.08,1);double Td=Te*R*sp.eff,Ta[4];   // 駆動輪が空転しかけると絞る
  for(int a=0;a<2;a++){double sh=a?1-df:df,x=Td*sh;Wheel&l=wh[a*2],&r=wh[a*2+1];double cap=std::fabs(x)*.5*sp.lock+60*sp.lock*(sh>0),b=clampd((l.om-r.om)*90*sp.lock,-cap,cap);Ta[a*2]=x/2-b;Ta[a*2+1]=x/2+b;}
  if(df>0&&df<1){double b=clampd(((wh[0].om+wh[1].om)-(wh[2].om+wh[3].om))*30,-500,500);Ta[0]-=b;Ta[1]-=b;Ta[2]+=b;Ta[3]+=b;}
  // --- タイヤ
  const double Fb=brk*sp.brakeG*g*sp.mass;
  // A braked wheel follows the road as the suspension unloads. Fade out
  // body pitch/roll at walking speed, retaining yaw about the road normal.
  // Fade static support with pedal release, before the residual
  // brake torque runs out and a driven wheel starts rolling.
  const double release=in.brake>0?1.:smooth01((brk-.5)/.5);
  const double settle=smooth01((.5-av)/.3)*smooth01(brk/.1)*release;
  double hold[4]={};V3 holdForce,holdMoment,rollingForce,rollingMoment;
  const bool stopping=dt>0&&brk>0&&av<.1&&release>0;
  for(int i=0;i<4;i++){Wheel&a=wh[i];bool f=i<2;double r=f?sp.rF:sp.rR,fz=a.fz;V3 n=a.nrm,fw=q.rot({std::cos(a.steer),std::sin(a.steer),0});fw=(fw-n*fw.dot(n)).unit();V3 sd=n.cross(fw);double ux=vc[i].dot(fw);
   if(settle>0)ux=lerpd(ux,(v+n.cross(cp[i]-p)*w.dot(n)).dot(fw),settle);
   const double uy=vc[i].dot(sd),vr=std::max(std::fabs(ux),2.5);
   a.thermal=ty.thermal(a.ts,a.tc)*ty.worn(a.wear);double ce=clampd(1-2.2*std::pow(a.camber+.035,2)*10,.80,1),mu=sp.mu*(f?sp.muF:sp.muR)*ty.load(fz)*a.grip*gripScale*a.thermal*ce;
   if(pressure[i].enabled) mu*=pressure[i].gripScale(a.tc);
   a.mu=mu;const double kp=ty.kPeak,ap=ty.aPeak;
   // Use contact travel, including reverse, never the slip denominator's speed floor.
   // At walking speed let the original stop/hold solver act without residual force.
   const bool transient=relaxationEnabled&&a.hit&&av>.5&&dt>0;
   double gainX=1,gainY=1;
   if(transient){
    const double distance=dt*std::hypot(ux,uy);
    gainX=-std::expm1(-distance/longitudinalM);
    gainY=-std::expm1(-distance/lateralM);
   }else a.memory={};
   auto tyre=[&](double om,double&fx,double&fy,double&S){double k=(om*r-ux)/vr,al=-uy/vr;S=std::sqrt(k*k/kp/kp+al*al/ap/ap);if(S<1e-9||fz<=0){fx=fy=0;return;}double c=mu*fz*ty.curve(S)/S;fx=c*k/kp;fy=c*al/ap;};
   double fx,fy,S,fx2,fy2,S2,de=.02*vr/r;tyre(a.om,fx,fy,S);tyre(a.om+de,fx2,fy2,S2);
   // Both wheel-torque probes use the same previous state. Commit only the final sample.
   if(transient){
    a.memory.approach(fx,fy,gainX,gainY,mu*fz);
    a.memory.approach(fx2,fy2,gainX,gainY,mu*fz);
   }
   double dF=std::max((fx2-fx)/de,0.),sh=f?df*.5:(1-df)*.5,I=sp.mus*.55*r*r*.6+.4+(shiftT<=0?.16*R*R*sh*sh*2:0);
   a.om+=dt*(Ta[i]-r*fx-fz*.011*r*sgn(a.om)*clampd(std::fabs(a.om),0,1))/(I+dt*r*dF);
   double Tb=Fb*(f?sp.brakeF:1-sp.brakeF)*.5*r,kn=(a.om*r-ux)/vr*sgn(ux);if(av>2.5&&kn<-.085)Tb*=clampd(1-(-kn-.085)/.05,.05,1);if(!f&&av>2.5&&S>.80)Tb*=clampd(1-(S-.80)/.35,.05,1);if(in.hand&&!f)Tb+=sR*1.6*r;
   if(brakeThermalsEnabled) a.om=rotors[i].apply(a.om,Tb,I+dt*r*dF,av,dt);
   else {double dw=dt*Tb/(I+dt*r*dF);if(std::fabs(a.om)<=dw)a.om=0;else a.om-=dw*sgn(a.om);}
   tyre(a.om,fx,fy,S);if(std::fabs(ux)<1.2)fy*=lerpd(.65,1,std::fabs(ux)/1.2);
   if(transient){
    a.memory.approach(fx,fy,gainX,gainY,mu*fz);
    a.memory={fx,fy};
   }
   a.kap=(a.om*r-ux)/vr;a.alp=-uy/vr;a.use=S;a.fx=fx;a.fy=fy;a.slipP=fz>0?std::fabs(fx*(a.om*r-ux)-fy*uy):0;
   a.spin+=a.om*dt;if(std::fabs(a.spin)>6283.185307)a.spin-=6283.185307*sgn(a.spin);
   if(stopping&&a.hit&&a.om==0&&std::fabs(ux)<.1){
    const double brake=Tb*(brakeThermalsEnabled?rotors[i].torqueScale():1.);
    const double grip=std::sqrt(std::max(0.,mu*mu*fz*fz-fy*fy));
    hold[i]=std::min(grip,std::max(0.,brake-std::abs(Ta[i]))/r);
    if(hold[i]>0){
     holdForce+=fw*hold[i];holdMoment+=(cp[i]-p).cross(fw*hold[i]);
     rollingForce+=fw*fx;rollingMoment+=(cp[i]-p).cross(fw*fx);
    }
   }
   V3 X=fw*fx+sd*fy;F+=X;M+=(cp[i]-p).cross(X);}
  // --- 空力。車高は前後の車軸の下の床で測る
  {double xF=sp.wb/2-sp.cgx,xR=-sp.wb/2-sp.cgx;V3 cF=p+q.rot({xF,0,-sp.cgz}),cR=p+q.rot({xR,0,-sp.cgz});hF=sp.ride+(cF-(wh[0].cp+wh[1].cp)*.5).dot(U);hR=sp.ride+(cR-(wh[2].cp+wh[3].cp)*.5).dot(U);
   airVelocity=v-wind;
   double V2=airVelocity.dot(airVelocity),qs=.5*1.225*V2*sp.area,vy=airVelocity.dot(LF),sb=V2>4?vy*vy/V2:0,cb=1-sb;auto hs=[&](double h){return clampd(1+sp.hGain*(sp.ride-h)/sp.ride,.55,1.45);};
   dragN=qs*sp.cd*(1+1.6*sb)*(1-wk.drag);dfF=qs*sp.clF*hs(hF)*cb*(1-wk.front);dfR=qs*sp.clR*hs(hR)*cb*(1-wk.rear);
   if(V2>.01){V3 D=airVelocity.unit()*-dragN;F+=D;M+=q.rot({-.05,0,sp.hcp-sp.cgz}).cross(D);V3 S=LF*(-qs*1.1*std::sqrt(sb)*sgn(vy));F+=S;V3 a=U*-dfF,b=U*-dfR;F+=a+b;M+=q.rot({xF,0,0}).cross(a)+q.rot({xR,0,0}).cross(b);}}
  // --- 車体の角が路面へ入ったとき
  for(int i=0;i<8;i++){double x=(i&1?sp.front:-sp.rear)-sp.cgx,y=(i&2?1:-1)*sp.half*.92,z=(i&4?sp.top:std::min(.14,sp.ride*.75))-sp.cgz;V3 c=q.rot({x,y,z}),P0=p+c;Loc l=t.locate(P0.x,P0.y,loc.s+(i&1?1.8:-1.8));double e=t.height(l.s,l.lat)-P0.z;if(e>0){V3 vp=v+w.cross(c);double fn=clampd(sp.mass*(260*e-7*vp.z),0,sp.mass*90);V3 X(0,0,fn),h(vp.x,vp.y,0);double hl=h.len();if(hl>.05)X-=h*(1/hl)*fn*.35;F+=X;M+=c.cross(X);}}
  // Wheel lock can precede rest. Keep the tyre's rolling deceleration
  // and blend in the static reaction to gravity and suspension. Limit
  // the impulse to the remaining road speed so braking cannot reverse it.
  if(stopping&&holdForce.len()>1e-9){
   const V3 axis=holdForce.unit();
   auto along=[&](V3 force){
    const V3 vertical=U*force.dot(U);
    return ((force-vertical)*(1/sp.mass)+vertical*(1/(sp.mass-4*sp.mus))).dot(axis);
   };
   const double speed=v.dot(axis),stop=-speed/dt;
   const double rolling=along(rollingForce);
   const double decel=std::fabs(speed)<1e-5?stop:clampd(rolling,std::min(0.,stop),std::max(0.,stop));
   const double demand=(g*axis.z+decel-along(F-rollingForce))/along(holdForce);
   if(std::fabs(demand)<=1){
    const double blend=smooth01((.1-std::fabs(speed))/.08)*release;
    F+=(holdForce*demand-rollingForce)*blend;
    M+=(holdMoment*demand-rollingMoment)*blend;
    for(int i=0;i<4;i++)if(hold[i]>0){
     Wheel& a=wh[i];a.fx=lerpd(a.fx,hold[i]*demand,blend);
     a.slipP=2.5*std::fabs(a.fx*a.kap+a.fy*a.alp);
    }
   }
  }
  for(auto& a:wh){
   const double fz=a.fz;
   double qd=ty.Gsc*(a.ts-a.tc),rt=a.shade?ty.roadShade:ty.roadSun;a.ts+=dt*(a.slipP-qd-(ty.h0+ty.hv*av*(1-wk.cool))*(a.ts-ty.air)-ty.road*fz/4000*(a.ts-rt)-a.wetness*220*(a.ts-ty.air)*(fz>0))/ty.Cs;a.tc+=dt*(qd+.0075*fz*av-9*(a.tc-ty.air))/ty.Cc;a.ts=clampd(a.ts,10,260);a.wear=std::min(1.,a.wear+dt*a.slipP*ty.wearRate/ty.life*(1+clampd((a.ts-ty.highT)/40,0,2)));
  }
  double trk=.5*(sp.trF+sp.trR),Iz=sp.Iz,Iy=sp.Iz*.93,Ix=sp.mass*(trk*trk*.15+sp.cgz*sp.cgz*.2);V3 Mb=q.inv(M),wb=q.inv(w),Lw(Ix*wb.x,Iy*wb.y,Iz*wb.z),gy0=wb.cross(Lw);wb+=V3((Mb.x-gy0.x)/Ix,(Mb.y-gy0.y)/Iy,(Mb.z-gy0.z)/Iz)*dt;w=q.rot(wb);
  double fu=F.dot(U),Ms=sp.mass-4*sp.mus;V3 nog=(F-U*fu)*(1/sp.mass)+U*(fu/Ms);acc=nog+V3(0,0,-g);{V3 A=q.inv(nog)*(1/g);double k=dt*12;gx+=(A.x-gx)*k;gy+=(A.y-gy)*k;gz+=(A.z*Ms/sp.mass-gz)*k;}
  v+=acc*dt;p+=v*dt;q.add(w,dt);loc=t.locate(p.x,p.y,loc.s);}
 void impulse(V3 c,V3 J){v+=J*(1/sp.mass);w+=V3(0,0,(c.x*J.y-c.y*J.x)/sp.Iz);}
 // 左右の壁（実物の壁か、見える仕切り）
 bool walls(const Track&t,double now){bool any=false;static const double ax[8]={1,1,-1,-1,.5,.5,-.5,-.5},ay[8]={1,-1,1,-1,1,-1,1,-1};
  for(int i=0;i<8;i++){V3 c=q.rot({(ax[i]>0?sp.front*ax[i]:sp.rear*ax[i])-sp.cgx,ay[i]*sp.half,.45-sp.cgz}),P0=p+c;Loc l=t.locate(P0.x,P0.y,loc.s+ax[i]*2);
   for(int sd=-1;sd<=1;sd+=2){double pen=l.lat*sd-t.limit(l.s,sd);if(pen<=0)continue;V3 f=t.dir(l.s);double sl=(t.limit(l.s+1,sd)-t.limit(l.s-1,sd))*.5;V3 n=V3(f.y*sd+f.x*sl,-f.x*sd+f.y*sl,0).unit();
    p+=n*std::min(pen,.03);V3 vp=v+w.cross(c);double vn=vp.x*n.x+vp.y*n.y;if(vn<0){V3 tg(-n.y,n.x,0);double vt=vp.dot(tg),rn=c.x*n.y-c.y*n.x,rt=c.x*tg.y-c.y*tg.x,kn=1/sp.mass+rn*rn/sp.Iz,kt=1/sp.mass+rt*rt/sp.Iz,jn=-1.12*vn/kn,jt=clampd(-vt/kt,-.22*jn,.22*jn);impulse(c,n*jn+tg*jt);wallPower=std::max(wallPower,-vn);any=true;}}}
  if(any){if(now-wallT>.6)wallHits++;wallT=now;}if(loc.s>t.n-6){V3 f=t.dir(loc.s);double u=v.dot(f);if(u>0)v-=f*u;}return any;}
};
// 2台の当たり（平面の箱どうし）。戻り値は当たった強さ m/s
inline double collide(Car&a,Car&b){V3 d=b.p-a.p;if(std::fabs(d.z)>1.7||d.x*d.x+d.y*d.y>36)return 0;struct B{V3 c,u,n;double hx,hy;};auto mk=[](Car&k){V3 u=k.fwd();u.z=0;u=u.unit();double mid=(k.sp.front-k.sp.rear)/2-k.sp.cgx;return B{k.p+u*mid,u,V3(-u.y,u.x,0),(k.sp.front+k.sp.rear)/2,k.sp.half};};B A=mk(a),C=mk(b);V3 D=C.c-A.c;D.z=0;double best=1e9;V3 N;V3 ax[4]={A.u,A.n,C.u,C.n};
 for(auto&x:ax){double ra=std::fabs(A.u.dot(x))*A.hx+std::fabs(A.n.dot(x))*A.hy,rc=std::fabs(C.u.dot(x))*C.hx+std::fabs(C.n.dot(x))*C.hy,q=D.dot(x),o=ra+rc-std::fabs(q);if(o<=0)return 0;if(o<best){best=o;N=x*(q<0?-1.:1.);}}
 V3 cp;int k=0;auto in=[&](B&s,B&o){for(int i=0;i<4;i++){V3 c=s.c+s.u*(i&1?s.hx:-s.hx)+s.n*(i&2?s.hy:-s.hy);V3 r=c-o.c;if(std::fabs(r.dot(o.u))<=o.hx+.01&&std::fabs(r.dot(o.n))<=o.hy+.01){cp+=c;k++;}}};in(A,C);in(C,A);cp=k?cp*(1./k):(A.c+C.c)*.5;
 double ma=1/a.sp.mass,mb=1/b.sp.mass,sh=std::min(best,.04)/(ma+mb);a.p-=N*(sh*ma);b.p+=N*(sh*mb);V3 ra=cp-a.p,rb=cp-b.p;ra.z=rb.z=0;V3 wa(0,0,a.w.z),wb(0,0,b.w.z),rv=(b.v+wb.cross(rb))-(a.v+wa.cross(ra));double vn=rv.x*N.x+rv.y*N.y;if(vn>=0)return 1e-6;
 V3 T(-N.y,N.x,0);auto kk=[&](V3 x){double p=ra.x*x.y-ra.y*x.x,q=rb.x*x.y-rb.y*x.x;return ma+mb+p*p/a.sp.Iz+q*q/b.sp.Iz;};double j=-1.15*vn/kk(N),jt=clampd(-(rv.x*T.x+rv.y*T.y)/kk(T),-.18*j,.18*j);V3 J=N*j+T*jt;a.impulse(ra,-J);b.impulse(rb,J);return -vn;}
// 後流: 前の車が通った跡（1 mごとの横位置と速さ）に沿って伸びる
struct Trail{std::vector<float>lat,vel;double head=-1;void init(int n){lat.assign(n,0);vel.assign(n,0);head=-1;}
 void add(double s,double la,double v){int i=int(s),n=int(lat.size());if(i<0||i>=n)return;int a=head<0||s<head-30?i:std::min(int(head)+1,i);for(int k=a;k<=i;k++){lat[k]=float(la);vel[k]=float(v);}head=s;}};
struct WakeModel{double kd=.40,len=24,spread=.09,cap=.52,front=1.20,rear=.72,cool=.65;
 // x: 前の車の後端から後ろの車の先端まで, off: 後流の中心からの横ずれ
 double core(double x,double off,double half,double cdaLead,double vLead)const{if(x<-1.5||x>120)return 0;x=std::max(x,0.);double w=half*1.05+spread*x;return kd*std::sqrt(cdaLead/.8)*std::exp(-x/len)*std::exp(-(off/w)*(off/w))*smooth01((vLead-6)/22);}
 WakeIn from(double a)const{a=std::min(a,cap);return{a,std::min(a*front,.7),a*rear,a*cool};}};
}
