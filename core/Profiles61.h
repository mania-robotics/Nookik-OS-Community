// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
namespace Profiles61 {
// focus, large type, contrast, motion, prompts, quiz, pause social
struct State {
 uint8_t id=0,custom=0,v[7]={0,0,0,2,2,0,0};
 bool valid()const{
  return id<=3&&custom<128&&v[0]<3&&v[1]<2&&v[2]<2&&v[3]<3&&v[4]<3&&v[5]<3&&v[6]<2&&
    (id!=1||(v[6]&&v[0]!=2));
 }
 bool paused()const{return id&&v[6];}
};
static State current;
// IDs in the built-in bank, kept identical for display, audio and answer keys.
inline int question(int mode,int seed,int offset){
 static const uint8_t pool[2][10]={{37,10,27,36,7,16,18,0,26,17},{2,16,26,32,36,20,0,30,12,22}};
 return mode==1||mode==2?pool[mode-1][(seed+offset)%10]:seed/10*10+(seed%10+offset)%10;
}
}
