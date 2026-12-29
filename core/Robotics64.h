// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
#include <string.h>
namespace Robotics64 {
enum Scope {Feelings=1, Traits=2, Events=4};
constexpr uint32_t ttl=900000;
struct Session {
 char key[33]={};
 unsigned grants=0;
 uint32_t start=0,last=0;
 bool used=false;
 void clear(){*this=Session{};}
 bool live(uint32_t now)const{return key[0]&&now-start<ttl;}
 bool allows(const char* auth,uint32_t now)const{
  if(!live(now)||!auth||strlen(auth)!=32)return false;
  unsigned diff=0;
  for(int i=0;i<32;i++)diff|=key[i]^auth[i];
  return !diff;
 }
 bool accept(uint32_t now,bool safe){
  if(!live(now)||!(grants&Events)||!safe||(used&&now-last<3000))return false;
  last=now;used=true;return true;
 }
};
inline int cue(const char* name){
 return !strcmp(name,"person_seen")?4:!strcmp(name,"wave_seen")?1:!strcmp(name,"sound_heard")?5:0;
}
}
