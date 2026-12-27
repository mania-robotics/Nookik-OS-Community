// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
struct DisplayCycle {
  bool enabled=false,running=false,clockPhase=false;
  uint8_t phase=0,slot=0,mask=31,seconds=15;
  unsigned extras=0;
  uint32_t started=0;
  bool weatherPhase()const{return enabled&&running&&phase==3;}
  bool feelingsPhase()const{return enabled&&running&&phase==4;}
  void configure(int bits,int duration){
    mask=bits>0&&bits<=63?(bits|1):31;
    seconds=duration>=5&&duration<=120?duration:15;
    running=false;
  }
  bool showClock(uint32_t now,bool idle,bool manualClock){
    if(!idle||!enabled){running=false;return idle&&manualClock;}
    if(!running){started=now;running=true;slot=0;}
    uint32_t step=seconds*1000u,periods=(now-started)/step;
    if(periods){
      started+=periods*step;
      unsigned length=2u*__builtin_popcount((mask&30)|(extras<<5)|((mask&32)<<9));
      slot=length?(slot+periods)%length:0;
    }
    phase=0;
    if(slot&1){
      unsigned selected=slot/2;
      for(unsigned i=1;i<=14;i++)if(((mask&30)|(extras<<5)|((mask&32)<<9))&(1u<<i)){
        if(!selected){phase=i;break;}
        --selected;
      }
    }
    clockPhase=phase==1;
    return clockPhase;
  }
};
