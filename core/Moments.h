// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Behavior.h"
#include <string.h>
namespace Moments {
struct Item {
 uint32_t at,wait,id;
 uint8_t event,pose,star;
 char title[61];
};
struct Book {
 uint32_t away=0,seq=0,count=0;
 Item items[48]{};
 int stars() const {int n=0;for(unsigned i=0;i<count;i++)n+=items[i].star;return n;}
 int favorite(int fallback) const {
  int score[5]={},best=0;
  for(unsigned i=0;i<count;i++){
   auto &m=items[i];
   if(m.star&&m.pose>=1&&m.pose<=4){int n=++score[m.pose];if(n>best)best=n;}
  }
  if(best)for(unsigned i=0;i<count;i++){
   auto &m=items[i];if(m.star&&m.pose<=4&&score[m.pose]==best)return m.pose;
  }
  return fallback;
 }
 void erase(unsigned i){
  if(i>=count)return;
  memmove(items+i,items+i+1,(count-i-1)*sizeof(Item));
  items[--count]={};
 }
 bool add(int event,int pose,uint32_t now){
  if(event<Behavior::Touch||event>Behavior::Away||pose<0||pose>8)return false;
  if(away){
   if(event!=Behavior::Touch&&event!=Behavior::Return)return false;
   event=Behavior::Return;
  }
  if(count==48){
   int i=47;while(i>=0&&items[i].star)--i;
   if(i<0)return false;
   erase(i);
  }
  memmove(items+1,items,count*sizeof(Item));count++;
  items[0]={now,away&&now>away?now-away:0,++seq,(uint8_t)event,(uint8_t)pose,0,{}};
  away=event==Behavior::Away?now:0;
  return true;
 }
 int reunion(int event,uint32_t now,int hour)const{
  return away&&(event==Behavior::Touch||event==Behavior::Return)&&now>=away&&now-away>=21600?
    (hour<6||hour>=22?7:4):0;
 }
};
}
