// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "EmotionState.h"
#include "Personality63.h"
namespace Persona74 {
// Eight NCP traits followed by up to eight 6-byte rules, delta +20 and gesture +1.
struct Pack {
 uint8_t bytes[56]={};
 uint8_t length=0;
 bool valid()const{
  if(length<8||length>56||(length-8)%6)return false;
  for(int i=0;i<8;i++)if(bytes[i]>100)return false;
  for(int i=8;i<length;i+=6){
   auto r=bytes+i;
   if(!r[0]||r[0]>11||r[0]==8||r[0]==9||r[1]>5||r[2]>100||r[3]>5||r[4]>40||r[5]>10)return false;
  }
  return true;
 }
 int apply(int event,const Emotion::State& old,Emotion::State& next)const{
  static constexpr int map[]={0,1,4,5,6,0,0,0,7,2,3,0,0,10,11};
  if(event<1||event>14||!valid())return -1;
  int before[]={old.joy,old.energy,old.curiosity,old.bond,old.sociability,old.attention};
  int* values[]={&next.joy,&next.energy,&next.curiosity,&next.bond,&next.sociability,&next.attention};
  for(int i=8;i<length;i+=6){
   auto r=bytes+i;
   if(r[0]!=map[event]||before[r[1]]<r[2])continue;
   int& v=*values[r[3]];
   v=Emotion::limit(v+int(r[4])-20);
   if(event==13&&next.energy>22)next.energy=22;
   return next.energy<=22||!bytes[6]?0:int(r[5])-1;
  }
  return -1;
 }
};
inline Pack current;
inline int cue=-1;
}
