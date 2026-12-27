// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>

// No strings from Social, no I/O. Only bounded local signals and profile counters.
namespace Behavior {
enum Event { Inspect, Touch, Motion, Noise, Greeting, Return, Away, Idle, Social };
enum Reason { Normal, Playful, Curious, Calm, Favorite, Night, Reunion, Resting, Incoming };
struct Profile {
  int count[3]={0,0,0};
  int favorite=1;
  int trait() const {
    for(int i=0;i<3;i++)
      if(count[i]>=3 && count[i]>count[(i+1)%3] && count[i]>count[(i+2)%3])return i+1;
    return 0;
  }
  bool parse(const char *s){
    if(!s||s[0]!='N'||s[1]!='1'||s[2]!='3'||s[3]!='-')return false;
    Profile next;
    for(int i=0;i<3;i++){
      for(int j=0;j<5;j++){
        char c=s[4+i*6+j];
        if(c<'0'||c>'9')return false;
        next.count[i]=next.count[i]*10+c-'0';
      }
      if(s[9+i*6]!='-')return false;
    }
    if(s[22]<'1'||s[22]>'4'||s[23])return false;
    next.favorite=s[22]-'0';
    *this=next;
    return true;
  }
};
struct Reaction {
  int pose,reason,ms,learn;
};
inline Reaction decide(Profile &p,int event,int level,int hour,bool present,bool learn){
  bool night=hour>=0 && hour<24 && (hour>=22 || hour<6);
  if(event==Social)return {level>=1&&level<=4?level:0,Incoming,2400,0};
  if(event==Inspect)return {0,Normal,0,0};
  if(event==Away||(!present&&event!=Return))return {8,Resting,3200,0};
  int slot=event==Touch?1:event==Motion?2:event==Noise&&level<25?3:0;
  int update=learn&&slot&&p.count[slot-1]<99999?slot:0;
  if(update)++p.count[slot-1];
  int trait=p.trait();
  if(event==Greeting)return {p.favorite,Favorite,2400,0};
  if(event==Return)return {night?7:p.favorite,night?Night:Reunion,2800,0};
  if(event==Idle)return {night?7:trait==1?1:trait==2?3:trait==3?8:0,night?Night:trait,3200,0};
  if(event==Noise&&level>=70)return {4,Normal,1800,update};
  if(night)return {event==Touch?2:7,Night,2200,update};
  if(event==Touch)return {trait==2?3:trait==1?1:2,trait==2||trait==1?trait:Normal,2400,update};
  if(event==Motion)return {trait==1?2:3,trait==1?Playful:Normal,2400,update};
  if(event==Noise){
    if(trait==3)return {level<25?8:3,Calm,2800,update};
    return {level<25?0:3,Normal,2400,update};
  }
  return {0,Normal,0,0};
}
}
