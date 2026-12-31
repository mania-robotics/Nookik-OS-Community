// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Night52.h"
namespace Listening90 {
struct Settings {
 Night52::Schedule quiet{1320,360,false};
 bool enabled=false;
 unsigned encode()const{return 0x90000000u|(enabled?0x800000u:0)|quiet.encode();}
 bool decode(unsigned code){
  if((code&0xff800000u)!=0x90000000u&&(code&0xff800000u)!=0x90800000u)return false;
  if(!quiet.decode(code&0x7fffffu))return false;
  enabled=code&0x800000u;return true;
 }
 bool blocked(int minute,bool scheduledNight)const{
  return scheduledNight||minute<0||minute>=1440||quiet.asleep(minute);
 }
};
}
