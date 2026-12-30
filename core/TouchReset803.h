// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
struct TouchReset803 {
 enum Step { Ready, HoldLow, Raise, Settling };
 uint32_t since=0;
 Step state=Ready;
 void begin(uint32_t now){since=now;state=HoldLow;}
 Step advance(uint32_t now){
  if(state==HoldLow && now-since>=15){
   since=now;state=Settling;return Raise;
  }
  if(state==Settling && now-since>=120)state=Ready;
  return state;
 }
};
