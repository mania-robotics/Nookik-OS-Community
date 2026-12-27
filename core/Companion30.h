// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
namespace C30 {
struct State {
 uint32_t seen=0,last=0,day=0;
 uint8_t count=0,profile=0,album=0,cause=0;
 bool quiet=false,large=false;
 bool allow(uint32_t now,uint32_t date,int hour){
   if(quiet||hour<8||hour>=20||!date||now<last||now-last<14400||date<day)return false;
   if(day!=date){day=date;count=0;}
   if(count>=2)return false;
   count++;last=now;return true;
 }
 bool visit(uint32_t now){
   if(now<=seen)return false;
   bool back=seen&&now-seen>=259200;
   seen=now;return back;
 }
 void mark(int e){
   cause=e;
   int bit=e==9?0:e==10?1:e==15?2:e==5?3:e==8?4:-1;
   if(bit>=0)album|=1u<<bit;
 }
};
}
