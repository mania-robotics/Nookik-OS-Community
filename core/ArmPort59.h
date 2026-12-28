// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Body59.h"
// Normalized choreography, never PWM, torque, degrees or motor addresses.
namespace Arm59 {
struct Target {
 uint32_t at=0;
 uint8_t left=0,right=0,gesture=0;
 bool preview=false;
 bool valid(uint32_t now)const{
  return gesture>=1&&gesture<=6&&left<=100&&right<=100&&now-at<=150u;
 }
};
struct Port {
 virtual void stop()=0;
 virtual void submit(const Target& target)=0;
 virtual ~Port()=default;
};
// The only device implementation: RAM only, no hardware or bus initialisation.
struct Simulation final:Port {
 Target latest;
 void stop()override{latest=Target{};}
 void submit(const Target& t)override{latest=t;}
};
inline void route(Port &port,const Body59::Player& player,uint32_t now,bool allowed){
 const auto &m=player.motion;
 const int gesture=Body59::part(player.kind,now-player.started);
 if(!allowed||!gesture||
    m.left<0||m.left>100||m.right<0||m.right>100){port.stop();return;}
 port.submit({now,uint8_t(m.left),uint8_t(m.right),uint8_t(gesture),player.demo});
}
}
