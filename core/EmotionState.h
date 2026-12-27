// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Behavior.h"

namespace Emotion {
inline int limit(int x){return x<0?0:x>100?100:x;}
inline int settle(int v,int target,int steps){
  if(v<target)return v+steps>target?target:v+steps;
  return v-steps<target?target:v-steps;
}
// One tick is five minutes. Familiarity grows only by voluntary local interaction.
struct State {
  int joy=55,energy=70,curiosity=50,bond=10,sociability=50,attention=60;
  // Stable expression. The clock, frame number and random display phase are irrelevant.
  int expression(bool here)const{
    if(!here||energy<=8)return 8;
    if(energy<=22)return 7;
    if(joy<=30)return 6;
    if(joy>=78)return 1;
    if(attention>=87)return 5;
    if(curiosity>=78)return 3;
    if(bond>=60&&sociability>=72)return 2;
    if(joy>=65&&bond>=35)return 9; // content, below the laughter threshold
    return 0;
  }
  void evolve(int event,int ticks,int hour,bool present,int trait){
    ticks=ticks<0?0:ticks>288?288:ticks;
    bool night=hour>=0&&(hour<6||hour>=22);
    joy=settle(joy,55,ticks);
    energy=settle(energy,!present?92:night?28:75,3*ticks);
    curiosity=settle(curiosity,trait==2?70:50,ticks);
    sociability=settle(sociability,trait==1?70:50,ticks);
    attention=settle(attention,!present?15:night?25:60,2*ticks);
    if(present)switch(event){
      case Behavior::Touch: joy+=6;attention+=8;energy-=3;bond+=1;break;
      case Behavior::Motion: curiosity+=9;attention+=6;energy-=4;break;
      case Behavior::Noise: attention+=4;energy-=2;break;
      case Behavior::Greeting: joy+=5;sociability+=8;bond+=1;energy-=2;break;
      case Behavior::Return: joy+=9;attention+=12;sociability+=4;break;
      case 9: joy+=10;bond+=2;attention+=3;break; // stroke
      case 10: joy=joy<64?78:joy+14;energy-=4;sociability+=6;break; // tickle
      case 11: joy+=2;break;
      case 12: joy-=2;break;
      case 13: energy=energy>22?22:energy;break;
      case 14: curiosity=curiosity<73?78:curiosity+5;sociability+=4;break;
      case Behavior::Social: sociability+=9;joy+=4;curiosity+=3;break;
      default:break;
    }
    joy=limit(joy);energy=limit(energy);curiosity=limit(curiosity);
    bond=limit(bond);sociability=limit(sociability);attention=limit(attention);
  }
  int pose(int event,int base,int hour,bool present)const{
    if(!present||event==Behavior::Away)return 8;
    if(event==Behavior::Greeting||event==Behavior::Social)return base;
    if(hour>=0&&(hour<6||hour>=22))return event==Behavior::Idle?7:base;
    if(event==Behavior::Return&&bond>=35)return 1;
    if(event==Behavior::Idle||event==Behavior::Touch||event==Behavior::Motion){
      if(energy<=22)return 7;
      if(event==Behavior::Idle&&attention>=87)return 5;
      if(curiosity>=78&&event!=Behavior::Touch)return 3;
      if(joy>=80)return 1;
      if(sociability>=72&&event==Behavior::Idle)return 2;
    }
    return base;
  }
};
}
