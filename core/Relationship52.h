// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
#include "Diary53.h"
#include "Initiative54.h"
namespace Relation52 {
// 0..2 finished shared activities, 3..5 stroke, tickle, feed.
struct Story {
 uint32_t last=0;
 uint16_t days=0,moments=0;
 uint8_t mask=0,version=1;
 static int goalDays(int level){return level==0?2:level==1?5:level==2?14:level==3?30:0;}
 static int goalMoments(int level){return level==0?3:level==1?9:level==2?24:level==3?60:0;}
 int level()const{
  int n=0;while(n<4&&days>=goalDays(n)&&moments>=goalMoments(n))n++;
  return n;
 }
 bool valid()const{
  if(version!=1||mask>63||days>moments||moments>6u*days)return false;
  if(!days)return !last&&!mask;
  return last>=20240101&&last<=99991231&&mask&&moments>=__builtin_popcount(mask);
 }
 bool add(uint32_t date,int kind){
  if(date<20240101||date>99991231||date<last||kind<0||kind>5)return false;
  if(date!=last){last=date;mask=0;if(days<65535)days++;}
  if(mask&(1u<<kind))return false;
  mask|=1u<<kind;if(moments<65535)moments++;return true;
 }
 int ritual(uint32_t date,int fav)const{
  int n=level();
  if(n<2||date<20240101)return -1;
  if(n>=3&&fav>=0&&fav<=2&&!(mask&(1u<<fav)&&last==date))return fav;
  int pick=date%3;
  for(int j=0;j<3;j++){
   int k=(pick+j)%3;
   if(last!=date||!(mask&(1u<<k)))return k;
  }
  return -1;
 }
};
}
