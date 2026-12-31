// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
namespace Voice87 {
struct Stats {
 unsigned wakes=0,commands=0,rejected=0,expired=0;
 void record(int id){if(id==0)++wakes;else if(id>0)++commands;else ++rejected;}
};
struct Calibration {
 unsigned levels[40]{},n=0,noise=0,threshold=0,quality=0;
 unsigned count=0,gap=0,clipped=0,sum=0;
 bool ready()const{return n==40;}
 void calibrate(unsigned level){
  if(ready())return;
  unsigned i=n++;
  while(i&&levels[i-1]>level){levels[i]=levels[i-1];--i;}
  levels[i]=level;
  if(ready()){
   noise=levels[20];
   unsigned spread=levels[30]-levels[10];
   threshold=3*noise+100+(spread>noise?noise:spread);
  }
 }
 bool measure(unsigned level,bool clip){
  if(level>threshold){
   if(count<126){++count;sum+=level;if(clip)++clipped;}
   gap=0;return true;
  }
  if(count)++gap;
  return false;
 }
 bool complete()const{return count&&gap>=14;}
 unsigned grade()const{
  if(count<12)return 3;
  if(count>125)return 4;
  if(clipped*10>=count)return 5;
  if(sum/count<threshold+threshold/3)return 6;
  return count>=20&&sum/count>=threshold*2&&!clipped?1:2;
 }
 void next(){count=gap=clipped=sum=0;}
};
}
