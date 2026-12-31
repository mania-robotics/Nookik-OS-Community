// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
namespace CC97 {
struct Sample {uint32_t at=0;int value=0,source=0;};
struct Store {
 int mask=0;
 Sample data[4];
 bool allow(int bits){
  if(bits<0||bits>15)return false;
  mask=bits;
  for(int i=0;i<4;i++)if(!(bits&(1<<i)))data[i]=Sample{};
  return true;
 }
 bool fresh(int i,uint32_t now,uint32_t midnight)const{
  if(i<0||i>3||!(mask&(1<<i)))return false;
  uint32_t t=data[i].at;
  return t&&t<=now&&(i==0?t>=midnight:now-t<=(i==1?86400u:1800u));
 }
 bool put(int i,int v,uint32_t at,int src,uint32_t now,uint32_t midnight){
  const int high[]={200000,1440,800,100};
  if(i<0||i>3||src<1||src>4||v<(i==2?-500:0)||v>high[i]||at<=data[i].at)return false;
  Sample old=data[i];data[i]={at,v,src};
  if(fresh(i,now,midnight))return true;
  data[i]=old;return false;
 }
};
}
