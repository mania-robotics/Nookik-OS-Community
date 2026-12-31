// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
namespace Care91 {
struct Slot {
 int minute=-1;
 uint32_t day=0, due=0;
};
struct Event { uint32_t at=0; int slot=0,action=0; };
struct Book {
 int enabled=0,voice=0;
 Slot slots[4];
 Event log[10];
 void record(uint32_t now,int i,int action){
  for(int j=9;j;j--)log[j]=log[j-1];
  log[0]={now,i,action};
 }
 bool configure(int on,int sound,const int *times,uint32_t day,int minute){
  if((on!=0&&on!=1)||(sound!=0&&sound!=1)||!day||minute<0)return false;
  for(int i=0;i<4;i++)if(times[i]<-1||times[i]>=1440)return false;
  for(int i=0;i<4;i++){
   auto &s=slots[i];
   if(!on||!enabled||s.minute!=times[i]){
    s.due=0;
    if(times[i]>=0&&times[i]<minute&&day>s.day)s.day=day;
    s.minute=times[i];
   }
  }
  enabled=on;voice=sound;return true;
 }
 bool tick(uint32_t now,uint32_t day,int minute){
  if(!enabled||!day||minute<0)return false;
  bool changed=false;
  for(int i=0;i<4;i++){
   auto &s=slots[i];
   if(s.due&&now>=s.due&&now-s.due>=900){
    record(now,i,4);s.due=0;changed=true;
   }
   if(s.minute<0||s.day>=day||minute<s.minute||s.due)continue;
   s.day=day;changed=true;
   if(minute-s.minute<15){s.due=now-(minute-s.minute)*60;record(now,i,0);}
   else record(now,i,4);
  }
  return changed;
 }
 int next(uint32_t now)const{
  if(enabled)for(int i=0;i<4;i++)if(slots[i].due&&now>=slots[i].due&&now-slots[i].due<900)return i;
  return -1;
 }
 bool act(uint32_t now,int i,int action){
  if(i<0||i>3||action<1||action>3||next(now)!=i)return false;
  record(now,i,action);slots[i].due=action==2?now+600:0;return true;
 }
};
}
#include <math.h>
namespace Care91 {
// Neutral two-syllable greeting. No medication details spoken aloud.
inline int16_t hello(unsigned n,bool en){
 if(n>=11200)return 0;
 float t=n/16000.f,u=fminf(1.f,fmaxf(0.f,(t-.36f)*4.f));
 if(n<1100)return int16_t((int((n*2654435761u)>>16)-32768)*t*1.1f);
 float a=t<.27f?(en?530:780):t<.36f?320:480-110*u;
 float b=t<.27f?(en?1800:1250):t<.36f?1350:940-110*u;
 float v=0;
 for(int k=1;k<=12;k++){
  float x=(k*191-a)/108,y=(k*191-b)/142;
  v+=sinf(6.2831853f*191*k*t)*(.2f/k+1/(1+x*x)+.58f/(1+y*y));
 }
 return int16_t(12500*tanhf(v)*fminf(1.f,fminf(24*(t-.068f),10*(.7f-t)))*(t>=.27f&&t<.36f?.38f:1.f));
}
}
