// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
namespace Diary53 {
struct Day { uint32_t date; uint8_t mask,level,star,reserved; };
inline bool dateOK(uint32_t d){
 unsigned y=d/10000,m=d/100%100,a=d%100;
 const unsigned lengths[]={0,31,28,31,30,31,30,31,31,30,31,30,31};
 return y>=2024&&y<=9999&&m&&m<=12&&a&&a<=lengths[m]+(m==2&&y%4==0&&(y%100!=0||y%400==0));
}
struct Book {
 uint16_t version=53,count=0;
 Day days[60]={};
 int stars()const{int n=0;for(int i=0;i<count;i++)n+=days[i].star;return n;}
 bool valid()const{
  if(version!=53||count>60)return false;
  for(int i=0;i<count;i++){
   auto &d=days[i];
   if(!dateOK(d.date)||!d.mask||d.mask>63||d.star>1||d.level>4||d.reserved||(i&&days[i-1].date<=d.date))return false;
  }
  return stars()<=8;
 }
 void erase(int i){
  if(i<0||i>=count)return;
  for(;i+1<count;i++)days[i]=days[i+1];
  days[--count]={};
 }
 bool add(uint32_t date,int k,int level){
  if(!dateOK(date)||k<0||k>5||level<0||level>4||(count&&date<days[0].date))return false;
  if(!count||date!=days[0].date){
   if(count==60){int i=59;while(i>=0&&days[i].star)i--;if(i<0)return false;erase(i);}
   for(int i=count++;i;i--)days[i]=days[i-1];
   days[0]={date,0,0,0,0};
  }
  if(days[0].mask&(1<<k))return false;
  days[0].mask|=1<<k;
  if(level>days[0].level)days[0].level=level;
  return true;
 }
};
}
