// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
namespace Quiz {
struct Game {
 int id=0, step=0, total=0, choice=-1, score=0, order[5]{};
 uint32_t version=0;
 void start(int size,int seed){
  step=score=0;total=size;choice=-1;version++;
  // Ten shuffled categories per block. Five adjacent items within one block.
  for(int i=0;i<5;i++)order[i]=seed/10*10+(seed%10+i)%10;
  id=order[0];
 }
 bool answer(int a,int key){
  if(!total||choice>=0||a<0||a>2)return false;
  choice=a;score+=a==key;version++;return true;
 }
 bool advance(){
  if(!total||choice<0)return false;
  version++;choice=-1;
  if(++step==total){total=0;return true;}
  id=order[step];return true;
 }
};
inline bool idleSlot(uint32_t now,uint32_t last,bool running,int phase,uint32_t started){
 return uint32_t(now-last)>=1800000u && running && phase==5 && uint32_t(now-started)>=15000u;
}
}
