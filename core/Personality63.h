// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
namespace Personality63 {
enum Trait {Play, Curious, Talk, Initiative, Humor, Care, Movement, Attention};
inline uint8_t* values(){
 static uint8_t v[8]={50,50,50,50,50,50,50,50};
 return v;
}
inline bool set(const uint8_t* v){
 if(!v)return false;
 for(int i=0;i<8;i++)if(v[i]>100)return false;
 for(int i=0;i<8;i++)values()[i]=v[i];
 return true;
}
inline int delta(Trait i){return int(values()[i])-50;}
inline int scale(int x){return x*(100+delta(Movement))/100;}
inline uint32_t delayMs(uint32_t base){
 return base*(500-2*delta(Initiative)-delta(Attention))/500;
}
}
