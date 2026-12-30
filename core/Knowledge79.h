// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Adaptive78.h"
namespace Learn78 {
struct Progress {
 uint32_t tries[16]={},hits[16]={},day=0,days=0,streak=0,best=0;
 uint32_t sum(const uint32_t* values)const{
  uint32_t total=0;for(int i=0;i<16;i++)total+=values[i];return total;
 }
 int focus()const{
  int k=-1;
  for(int i=0;i<16;i++){
   if(tries[i]<=hits[i])continue;
   if(k<0||uint64_t(hits[i])*tries[k]<uint64_t(hits[k])*tries[i])k=i;
  }
  return k;
 }
 void add(int id,bool ok,uint32_t taskDay){
  if(id<0||id>=1000)return;
  int k=id<40?0:meta[id-40][0];
  tries[k]++;if(ok)hits[k]++;
  streak=ok?streak+1:0;if(streak>best)best=streak;
  if(taskDay>day){day=taskDay;days++;}
 }
 int task(Model& m,int limit,uint32_t now,uint32_t today)const{
  if(today<=day)return -1;
  int weak=focus(),seed=today%1000;
  auto old=m.cfg.topic;
  if(weak>=0)m.cfg.topic=weak;
  int id=m.pick(seed,limit,now,nullptr,0,true);
  m.cfg.topic=old;
  if(weak==0&&id>=40&&m.due[id]>=0){
   int base=m.pick(seed,40,now,nullptr,0,true);
   if(base>=0)id=base;
  }
  return id;
 }
};
}
