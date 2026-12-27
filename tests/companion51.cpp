// SPDX-License-Identifier: MPL-2.0
#include "../core/Living51.h"
#include <cassert>
#include <cstdio>
using namespace Living51;
int main(){
 Mind m;
 int prev=-1,count=0;
 for(unsigned t=0;t<600000;t+=100){
  int state=m.step(t,t,12,2,false,false,true,65,75,60,1);
  if(state>=Follow&&m.started==t){
   assert(state!=prev);prev=state;count++;
#ifdef TRACE51
   printf("%u:%d\n",t,state);
#endif
  }
 }
 assert(count>=10);
 assert(m.step(600000,90000,22,2,false,false,true,65,0,0,-1)==Sleep);
 assert(m.step(601000,0,22,2,false,false,true,65,0,0,-1)==Wake);
 assert(m.step(603000,2000,22,2,false,false,true,65,0,0,-1)==Rest);
 assert(m.step(604000,0,12,2,false,true,true,65,0,0,-1)==Rest);
 assert(m.step(605000,0,12,2,true,false,false,5,0,0,-1)==Normal);
 assert(m.step(606000,0,12,2,false,false,true,8,0,0,-1)==Sleep);
 assert(m.step(607000,0,12,0,false,false,true,8,0,0,-1)==Normal);
}
