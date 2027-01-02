// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
namespace Natural121 {
struct Gate{
 unsigned frames=0,voiced=0,silent=0;
 bool feed(bool loud){
  ++frames;
  if(loud){++voiced;silent=0;}else ++silent;
  return frames>=600||(voiced>=4&&silent>=42)||(!voiced&&frames>=250);
 }
 bool valid()const{return voiced>=4;}
};
}
