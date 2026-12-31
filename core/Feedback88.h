// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
namespace Voice88 {
struct Learning {
 int8_t delta[18];
 bool valid()const{
  if(delta[0])return false;
  for(auto v:delta)if(v< -12||v>6)return false;
  return true;
 }
 int limit(int id,int sense)const{return 78+10*sense+(id>=1&&id<=17?delta[id]:0);}
 void vote(int id,bool positive){
  if(id<1||id>17)return;
  int v=delta[id]+(positive?2:-4);
  delta[id]=v< -12?-12:v>6?6:v;
 }
};
struct Pending {
 unsigned id=0,token=0;
 uint32_t at=0;
 void offer(unsigned command,uint32_t now){
  if(!++token)++token;
  at=now;id=command;
 }
 unsigned current(uint32_t now){
  if(now-at>=30000u)id=0;
  return id;
 }
 bool accepts(unsigned nonce,uint32_t now){return current(now)&&nonce==token;}
};
}
