// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
#include <string.h>
namespace Med93 {
inline bool dateOK(int d){
 int y=d/10000,m=d/100%100,k=d%100;
 const int lengths[]={0,31,28,31,30,31,30,31,31,30,31,30,31};
 return y>=2024&&y<=2099&&m>=1&&m<=12&&k>0&&k<=lengths[m]+(m==2&&y%4==0);
}
struct Plan {
 char name[17]={},dose[15]={},note[23]={};
 int start=0,end=0,days=127,times[3]={-1,-1,-1};
 int stock=-1,low=0,units=0,enabled=0;
 bool valid()const{
  if(enabled<0||enabled>1||days<1||days>127||stock< -1||stock>9999||
     low<0||low>9999||units<0||units>99||(stock<0&&units)||
     (start&&!dateOK(start))||(end&&!dateOK(end))||(start&&end&&start>end))return false;
  for(int j=0;j<3;j++)if(times[j]<-1||times[j]>=1440||
    (j&&times[j]>=0&&(times[j-1]<0||times[j]-times[j-1]<30)))return false;
  return !enabled||(name[0]&&times[0]>=0);
 }
};
struct Entry {
 uint32_t stamp=0;
 int date=0,minute=0,action=0,slot=0;
 char name[17]={},dose[15]={};
};
struct Occurrence {uint32_t due=0,until=0;bool repeat=false;};
struct Store {
 Plan plans[4];
 Occurrence events[12];
 Entry log[16];
 int date[4]={},through[4]={-1,-1,-1,-1};
 uint32_t revision=1;
 bool any()const{for(auto &p:plans)if(p.enabled)return true;return false;}
 void record(int k,int a,uint32_t now){
  for(int j=15;j;j--)log[j]=log[j-1];
  auto &e=log[0];auto &p=plans[k/3];
  e.stamp=now;e.date=date[k/3];e.minute=p.times[k%3];e.action=a;e.slot=k/3;
  memcpy(e.name,p.name,sizeof e.name);memcpy(e.dose,p.dose,sizeof e.dose);
 }
 bool set(int i,const Plan &p,int d,int m){
  if(i<0||i>3||!p.valid()||!dateOK(d)||m<0||m>=1440||d<date[i])return false;
  for(int j=0;j<3;j++)if(events[i*3+j].due)return false;
  if(p.enabled)for(int j=0;j<4;j++)if(i!=j&&plans[j].enabled&&!strcmp(p.name,plans[j].name))return false;
  if(date[i]!=d||through[i]<m-1)through[i]=m-1;
  date[i]=d;plans[i]=p;return true;
 }
 bool tick(uint32_t now,int d,int m,int weekday){
  if(!dateOK(d)||m<0||m>1439||weekday<0||weekday>6)return false;
  bool changed=false;
  for(int i=0;i<4;i++){
   const auto &p=plans[i];
   if(!p.enabled||date[i]>d)continue;
   if(date[i]!=d){
    for(int k=i*3;k<i*3+3;k++)if(events[k].due){record(k,4,now);events[k]={};}
    date[i]=d;through[i]=-1;changed=true;
   }
   if((p.start&&d<p.start)||(p.end&&d>p.end)||!(p.days&(1<<weekday)))continue;
   for(int j=0;j<3;j++){
    int t=p.times[j],k=i*3+j;auto &e=events[k];
    if(t<0||m<t)continue;
    if(t>through[i]){
     through[i]=t;changed=true;
     if(m-t>=30){record(k,4,now);continue;}
     e.due=now-(m-t)*60;
    }
    if(!e.due||now<e.due)continue;
    if(now-e.due>=1800||m-t>=30){record(k,4,now);e={};changed=true;}
    else if(!e.repeat&&now-e.due>=600){e.repeat=true;changed=true;}
   }
  }
  return changed;
 }
 int next(uint32_t now,int d,int m)const{
  int id=-1;
  for(int k=0;k<12;k++){
   auto &e=events[k];int delta=m-plans[k/3].times[k%3];
   if(date[k/3]==d&&delta>=0&&delta<30&&e.due&&now>=e.due&&now>=e.until&&now-e.due<1800&&
      (id<0||events[id].due>e.due))id=k;
  }
  return id;
 }
 bool respond(int k,uint32_t due,int a,uint32_t now,int d,int m){
  if(k<0||k>=12||k!=next(now,d,m)||events[k].due!=due||a<1||a>3)return false;
  auto &p=plans[k/3];auto &e=events[k];
  if(a==2){
   if(e.repeat||m-p.times[k%3]>=20||m>=1430)return false;
   e.repeat=true;e.until=now+600;
  }else{
   if(a==1&&p.stock>=0)p.stock=p.stock>p.units?p.stock-p.units:0;
   e={};
  }
  record(k,a,now);return true;
 }
};
}
