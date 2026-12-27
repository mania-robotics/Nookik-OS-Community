// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
namespace Day31 {
struct Slot {
 int minute=540,mode=0,hits=0;
 uint32_t done=0,snooze=0;
 bool pending=false;
 bool tick(uint32_t now,uint32_t day,int m){
   if(!mode||pending||!day)return false;
   if(snooze?now<snooze:(done>=day||m<minute||m-minute>=60))return false;
   snooze=0;done=day;pending=true;return true;
 }
 void finish(){
   pending=false;snooze=0;if(mode==1)mode=0;
 }
 void learn(int m){
   if(mode||hits<0)return;
   if(hits&&m>=minute-30&&m<=minute+30){if(hits<3)hits++;}
   else{minute=m;hits=1;}
 }
};
struct Book {Slot slots[5];bool mute=false,contrast=false;};
}
