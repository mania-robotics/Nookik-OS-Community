// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
namespace Adaptive49 {
// Local calendar only. Slots: morning, midday, afternoon, evening.
inline int slot(int h){return h<6||h>=22?-1:(h-6)/4;}
struct Rhythm {
 uint32_t lastDay=0,restDay[4]={};
 uint16_t days=0;
 uint8_t version=1,frequency=2,rest[4]={},visits[4]={},weight[4][5]={};
 bool valid()const{
  if(version!=1||frequency>2||bool(days)!=bool(lastDay))return false;
  for(int i=0;i<4;i++){
   if(rest[i]>2||visits[i]>32)return false;
   for(auto w:weight[i])if(w>24)return false;
  }
  return true;
 }
 bool learn(int h,uint32_t day,int skill){
  int i=slot(h);
  if(i<0||!day||day<lastDay||skill<0||skill>=5)return false;
  if(day!=lastDay){lastDay=day;if(days<65535)days++;}
  for(int n=0;n<4;n++){
   auto &v=visits[n];
   if(n==i)v=v>29?32:v+3;else if(v)v--;
  }
  for(int k=0;k<5;k++){
   auto &v=weight[i][k];
   if(k==skill)v=v>21?24:v+3;else if(v)v--;
  }
  return true;
 }
 int peak()const{
  int best=-1;
  for(int k=0;k<4;k++)if(visits[k]>=9&&(best<0||visits[k]>visits[best]))best=k;
  return best;
 }
 int suggest(int h)const{
  int i=slot(h);if(i<0)return -1;
  int best=-1;
  for(int k=0;k<5;k++)if(weight[i][k]>=6&&(best<0||weight[i][k]>weight[i][best]))best=k;
  return best>=0?best:i==0?3:i==3?2:1;
 }
 bool paused(int h,uint32_t day)const{
  int i=slot(h);return i<0||!day||rest[i]>=2||restDay[i]>=day;
 }
 bool pause(int h,uint32_t day){
  int i=slot(h);if(i<0||!day)return false;
  if(paused(h,day)){rest[i]=0;restDay[i]=0;}
  else{restDay[i]=day;if(rest[i]<2)rest[i]++;}
  return true;
 }
 bool allow(int h,uint32_t day)const{
  if(!frequency||paused(h,day))return false;
  int p=peak();return frequency==2||p<0||slot(h)==p;
 }
 bool special(uint32_t day)const{return days&&days%7==0&&lastDay==day;}
};
}
