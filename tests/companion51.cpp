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
 const uint32_t start=0xffffff00u;
 m.preview(start);
 for(unsigned i=0;i<14250;i+=50){
  Mode expected=i<4200?Follow:i<8400?Peek:i<12600?Sleep:Wake;
  assert(m.step(start+i,0,23,0,false,true,true,70,50,50,-1)==expected);
 }
 assert(!m.previewing(start+14250));
 m.preview(100);
 assert(m.step(200,0,12,2,true,false,true,70,0,0,-1)==Normal&&!m.demo);
 assert(m.step(300,100000,23,2,false,false,true,70,0,0,-1)==Sleep);
 assert(m.step(400,100100,6,2,false,false,true,70,0,0,-1)==Wake);
}
