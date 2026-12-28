// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
#include "Friendship57.h"
namespace Friends48 {
struct Bond {
 uint32_t day=0;
 uint8_t count=0,last[3]={};
 bool valid()const{
  for(int i=0;i<3;i++)if(last[i]>6||bool(last[i])!=(count>i))return false;
  return true;
 }
 bool add(unsigned event,uint32_t date){
  if(!event||event>6||(event==6&&date<=day))return false;
  if(event==6)day=date;
  last[2]=last[1];last[1]=last[0];last[0]=event;
  if(count<255)++count;
  return true;
 }
};
struct Book{
 Bond slots[3];
 bool valid()const{return slots[0].valid()&&slots[1].valid()&&slots[2].valid();}
};
}
