// レース: 6台・後流・接触・順位・記録。固定刻み 1/500 秒なので、描画の速さに関係なく同じ種なら同じ結果
#pragma once
#include "driver.h"
#include "lidar.h"
#include <array>
namespace ag{
struct Event{double t;std::string kind;int a,b;double s;std::string note;};
struct Stat{int overtakes=0,lost=0,contacts=0,walls=0,offs=0,recovers=0,resets=0,errors=0;double finish=-1,maxLat=0,maxBrake=0,maxAcc=0,vmax=0,sector[4]={-1,-1,-1,-1},hot=0,draft=0,air=0,dirty=0,gErr=0;double early=0,late=0;int en=0,lnn=0;double stuckMax=0,stuck=0;};
struct Race{
 Track t;std::vector<Spec>spec;std::vector<Persona>per;std::vector<Car>c;std::vector<Driver>d;std::vector<Stat>st;std::vector<Trail>tr;std::vector<Event>ev;WakeModel wm;std::vector<Lidar>lid;double lidarRange=100;   // 0 にすると目隠し（試験用）

 double time=0,go=4,dt=1/500.;long tick=0;unsigned seed=1;int player=-1;Input human;bool over=false;std::vector<int>order,stable,cand;std::vector<double>candT;std::vector<std::vector<double>>touch;std::vector<int>finishOrder;double wearRate=4;double humanSteer=0;
 bool load(const std::string&dir){if(!t.load(dir+"/track.bin"))return false;t.wet.clear();return loadCars(dir+"/cars.txt",spec,per);}
 void event(const char*k,int a,int b,const std::string&n=""){ev.push_back({time-go,k,a,b,a>=0?c[a].loc.s:0,n});}
 void reset(unsigned sd,const std::vector<int>&grid){seed=sd;int n=int(spec.size());bool first=d.size()!=size_t(n);c.assign(n,Car());st.assign(n,Stat());lid.assign(n,Lidar());for(int i=0;i<n;i++)lid[i].reset(sd*15485863u+i*32452843u+7u);tr.assign(n,Trail());ev.clear();finishOrder.clear();time=0;tick=0;over=false;if(first)d.assign(n,Driver());
  for(int i=0;i<n;i++){c[i].sp=spec[i];c[i].ty.wearRate=wearRate;Line keep=std::move(d[i].ln);Driver nd;nd.ln=std::move(keep);bool has=!nd.ln.n.empty();nd.me=per[i];nd.id=i;d[i]=std::move(nd);if(!has)d[i].init(t,c[i],per[i],i,sd);else{Line q=std::move(d[i].ln);d[i]=Driver();d[i].ln=std::move(q);d[i].me=per[i];d[i].id=i;d[i].rg.seed(sd*7919u+i*104729u+17u);d[i].nextErr=15+d[i].uni()*50;d[i].est=1+d[i].nrm()*.016;for(int k=0;k<20;k++)d[i].rg();}
   tr[i].init(t.n);}
  for(int g=0;g<n;g++){int i=grid[g];double s=36-6.*g,la=(g%2?-1:1)*1.45;c[i].place(t,s,la);d[i].nowLat=la;d[i].profile(t,c[i],per[i].nerve);d[i].rec=0;}
  order=grid;stable=grid;cand.assign(n,-1);candT.assign(n,0);touch.assign(n,std::vector<double>(n,-9));}
 std::vector<int>gridFor(unsigned sd)const{std::vector<int>g(spec.size());for(size_t i=0;i<g.size();i++)g[i]=int(i);std::mt19937 r(sd*2654435761u+5u);for(size_t i=g.size();i>1;i--)std::swap(g[i-1],g[r()%i]);return g;}   // スタート順のくじ
 double gapTo(int a,int b)const{return c[b].loc.s-c[a].loc.s;}
private:
 V3 wind;
public:
 V3 windMps()const{return wind;}
 bool setWindMps(double x,double y){
  if(!std::isfinite(x)||!std::isfinite(y)||std::hypot(x,y)>100.)return false;
  wind={x,y,0};
  return true;
 }
 // Approximate convection along the local track tangent. No downstream
 // wake below the original 6 m/s onset, including reversed airflow.
 double windWake(double s,double gap,double offset,double half,double areaCd,double lead,double& shift)const{
  shift=0;
  if(wind.x==0 && wind.y==0)return wm.core(gap,offset,half,areaCd,lead);
  V3 f=t.dir(s);
  double along=lead-wind.dot(f);
  if(along<=6)return 0;
  shift=(wind.y*f.x-wind.x*f.y)*std::max(0.,gap)/along;
  return wm.core(gap,offset-shift,half,areaCd,along);
 }
 #include "plan.inl"
 // 運転している人の車をその場でコースへ戻す
 void resetPlayer(){if(player<0||player>=int(c.size()))return;double s=c[player].loc.s,la=0;for(int q=0;q<12;q++){la=q%3==0?0.:(q%3==1?1.8:-1.8);double ps=std::max(s-6.*(q/3),5.);bool clear=true;for(int j=0;j<int(c.size());j++)if(j!=player&&std::fabs(c[j].loc.s-ps)<5.&&std::fabs(c[j].loc.lat-la)<2.2)clear=false;if(clear){s=ps;break;}}c[player].place(t,s,la);d[player].rec=0;d[player].stuck=0;st[player].resets++;event("RESET",player,-1,"player");}
 void step(){time=tick*dt;int n=int(c.size());bool run=time>=go;
  if(tick%5==0)for(int i=0;i<n;i++)wake(i);
  for(int i=0;i<n;i++){if((tick+i*4)%25==0){lid[i].scan(t,c,i,time,lidarRange);for(auto&o:lid[i].obj){double b=36;o.truth=-1;for(int j=0;j<n;j++)if(j!=i){double a=c[j].loc.s-o.s,w=c[j].loc.lat-o.n,e=a*a+w*w;if(e<b){b=e;o.truth=j;}}}}if(run&&i!=player&&(tick+i*4)%25==0)think(i);if(!run){c[i].in=Input();c[i].in.brake=1;c[i].in.throttle=0;if(time>go-1.6)c[i].in.throttle=.0;}else if(i==player)drivePlayer(i);else if(tick%5==0)control(i);}
  for(int i=0;i<n;i++)c[i].step(t,dt,wind);
  for(int i=0;i<n;i++){int w=c[i].wallHits;c[i].walls(t,time);if(c[i].wallHits>w){st[i].walls++;char b[48];snprintf(b,48,"%.1f m/s",c[i].wallPower);event("WALL",i,-1,b);c[i].wallPower=0;}}
  for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){double p=collide(c[i],c[j]);if(p>0){if(time-touch[i][j]>.8&&p>.15){st[i].contacts++;st[j].contacts++;char b[48];snprintf(b,48,"%.1f m/s",p);event("CONTACT",i,j,b);touch[i][j]=time;}else if(time-touch[i][j]<=.8)touch[i][j]=time;}}
  if(tick%5==0)watch();tick++;}
 void wake(int i){double keep=1,strongest=0;c[i].wakeShift=0;bool in=false;for(int j=0;j<int(c.size());j++)if(j!=i){double x=c[j].loc.s-c[j].sp.rear-(c[i].loc.s+c[i].sp.front);if(x<-1.5||x>70||tr[j].head<0)continue;int k=int(clampd(c[i].loc.s+c[i].sp.front,0,t.n-1.));double shift=0;
   double a=windWake(c[i].loc.s+c[i].sp.front,x,c[i].loc.lat-tr[j].lat[k],c[j].sp.half,c[j].cda(),tr[j].vel[k]>1?tr[j].vel[k]:c[j].speed(),shift);
   if(a>strongest){strongest=a;c[i].wakeShift=shift;}
   keep*=1-a;in=true;}
  double push=0;for(int j=0;j<int(c.size());j++)if(j!=i){double x=c[i].loc.s-c[i].sp.rear-(c[j].loc.s+c[j].sp.front);if(x>-.5&&x<6&&std::fabs(c[i].loc.lat-c[j].loc.lat)<1.5)push=std::max(push,.035*(1-std::max(x,0.)/6));}   // すぐ後ろに付かれると後端の圧力が少し戻る
  WakeIn w=in?wm.from(1-keep):WakeIn();w.drag=1-(1-w.drag)*(1-push);c[i].wk=w;}
 void watch(){int n=int(c.size());double T=time-go;if(T<0)return;
  for(int i=0;i<n;i++){Car&k=c[i];Stat&s=st[i];if(k.loc.s>5)tr[i].add(k.loc.s-0*k.sp.rear,k.loc.lat,k.speed());bool fin=s.finish>=0;
   if(!fin){s.maxLat=std::max(s.maxLat,std::fabs(k.gy));s.maxBrake=std::max(s.maxBrake,-k.gx);s.maxAcc=std::max(s.maxAcc,k.gx);s.vmax=std::max(s.vmax,k.speed()*3.6);for(auto&w:k.wh){s.hot=std::max(s.hot,w.ts);if(!w.hit)s.air+=.0025;}if(k.wk.drag>.08)s.draft+=.01;
    double la=std::fabs(k.loc.lat)+0;bool off=la>t.at(t.W,k.loc.s)/2+.35;if(off&&!d[i].off){d[i].off=true;d[i].offT=time;}if(!off){if(d[i].off&&time-d[i].offT>.4){s.offs++;event("OFF",i,-1);}d[i].off=false;}
    if(k.v.len()<1.5&&T>4)s.stuck+=.01;else s.stuck=0;s.stuckMax=std::max(s.stuckMax,s.stuck);
    int q=int(k.loc.s/t.finish*4);for(int z=1;z<4;z++)if(q>=z&&s.sector[z-1]<0)s.sector[z-1]=T;
    if(std::fabs(k.gy)>.75){double r=std::fabs(k.v.len()*k.v.len()*t.at(d[i].ln.k,k.loc.s))/9.81;if(r>.5){if(k.loc.s<3500){s.early+=std::fabs(k.gy);s.en++;}else if(k.loc.s>9500){s.late+=std::fabs(k.gy);s.lnn++;}}}
    if(k.loc.s>=t.finish){s.finish=T;s.sector[3]=T;finishOrder.push_back(i);event("FINISH",i,-1);}}}
  std::sort(order.begin(),order.end(),[&](int a,int b){double fa=st[a].finish,fb=st[b].finish;if(fa>=0||fb>=0){if(fa>=0&&fb>=0)return fa<fb;return fa>=0;}return c[a].loc.s>c[b].loc.s;});
  // 追い抜き: 入れ替わりが1秒続いたら数える
  for(int g=0;g+1<n;g++){}
  for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(a!=b){int ra=int(std::find(stable.begin(),stable.end(),a)-stable.begin()),rb=int(std::find(stable.begin(),stable.end(),b)-stable.begin());if(ra!=rb+1)continue;int na=int(std::find(order.begin(),order.end(),a)-order.begin()),nb=int(std::find(order.begin(),order.end(),b)-order.begin());double&h=candT[a];if(na<nb){if(cand[a]!=b){cand[a]=b;h=time;}else if(time-h>1.){std::swap(stable[ra],stable[rb]);cand[a]=-1;st[a].overtakes++;st[b].lost++;char q[96];snprintf(q,96,"P%d %s vs %s",rb+1,StateName[d[a].state],c[b].speed()<c[a].speed()-6?"slow":"race");event("PASS",a,b,q);}}else if(cand[a]==b)cand[a]=-1;}
  over=finishOrder.size()==size_t(n);if(T>900)over=true;}
};
}
