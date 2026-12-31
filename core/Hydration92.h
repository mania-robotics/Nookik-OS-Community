// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Care91.h"
namespace Health92 {
// Civil dates, independent of DST and UTC offsets.
inline int serial(int date){
 int y=date/10000,m=date/100%100,d=date%100;
 if(m<3){m+=12;--y;}
 return y*365+y/4-y/100+y/400+(153*(m-3)+2)/5+d;
}
struct Week {
 int last=0,ml[7]={},moves[7]={};
 void advance(int d){
  if(d<=last)return;
  int shift=d-last;
  for(int j=6;j>=0;--j){
   ml[j]=j>=shift?ml[j-shift]:0;
   moves[j]=j>=shift?moves[j-shift]:0;
  }
  last=d;
 }
};
struct Book:Care91::Book {
 // Extra times, optional goal, glass, movement interval, voice, encouragement.
 int cfg[10]={-1,-1,-1,-1,-1,0,250,0,0,0};
 int lastAt[2]={-1,-1};
 Week week;
 int recent(int i,int m)const{
  int at=slots[i].minute;
  if(at<0||m<at)return -1;
  if(i==2)return cfg[7]?at+(m-at)/cfg[7]*cfg[7]:at;
  for(int j=0;j<5;j++)if(cfg[j]>at&&cfg[j]<=m)at=cfg[j];
  return at;
 }
 bool configure92(int on,int sound,const int *times,const int *v,uint32_t day,int minute){
  if(v[5]<0||v[5]>10000||v[6]<1||v[6]>2000||v[7]<0||v[7]>1440||
     (v[7]&&v[7]<30)||v[8]<0||v[8]>1||v[9]<0||v[9]>2)return false;
  int prev=times[0];
  for(int j=0;j<5;j++){
   if(v[j]==-1)continue;
   if(prev<0||v[j]<=prev||v[j]>=1440)return false;
   prev=v[j];
  }
  bool update[2]={!enabled||!on||times[0]!=slots[0].minute,!enabled||!on||times[2]!=slots[2].minute||cfg[7]!=v[7]};
  for(int j=0;j<5;j++)if(cfg[j]!=v[j])update[0]=true;
  if(!configure(on,sound,times,day,minute))return false;
  for(int j=0;j<10;j++)cfg[j]=v[j];
  for(int j=0;j<2;j++)if(update[j]){
   auto &s=slots[j*2];s.due=0;
   if(s.day<day){s.day=day;lastAt[j]=-1;}
   int prior=recent(j*2,minute-1);
   if(prior>lastAt[j])lastAt[j]=prior;
  }
  return true;
 }
 bool tick92(uint32_t now,uint32_t day,int m){
  if(!enabled||!day||m<0)return false;
  bool changed=false;
  for(int j=0;j<2;j++){
   int i=j*2;auto &s=slots[i];
   int at=recent(i,m);
   if(s.day>day||at<0||s.due||(s.day==day&&at<=lastAt[j]))continue;
   s.day=day;lastAt[j]=at;changed=true;
   if(m-at<15){s.due=now-(m-at)*60;record(now,i,0);}
   else record(now,i,4);
  }
  return tick(now,day,m)||changed;
 }
 bool reply92(uint32_t now,int i,int action,int day){
  if(!day||!act(now,i,action))return false;
  if(action==1&&(i==0||i==2)){
   int d=serial(day);week.advance(d);
   if(week.last==d){
    if(i==0)week.ml[0]+=cfg[6];else week.moves[0]++;
   }
  }
  return true;
 }
};
}
