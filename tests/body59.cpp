// SPDX-License-Identifier: MPL-2.0
#include "../core/ArmPort59.h"
#include <cassert>
#include <cstdio>
int main(){
 Body59::Player player;
 Arm59::Simulation sim;
 for(int k=1;k<=9;k++)for(int level=0;level<=2;level++){
  player.clear();
  player.play(k,0xfffffe00u,true);
  bool moved=false;
  for(unsigned ms=0;ms<=Body59::duration(k);ms+=40){
   auto now=uint32_t(0xfffffe00u+ms);
   player.step(now,level,1,0,0,true);
   Arm59::route(sim,player,now,true);
   auto t=sim.latest;
   assert(t.left<=100&&t.right<=100);
   if(t.gesture){assert(t.preview&&t.gesture==Body59::part(k,ms));assert(t.valid(now)&&!t.valid(now+151));}
   moved|=bool(t.left||t.right);
   printf("%d\n",t.left|(t.right<<8)|(player.kind<<16));
  }
  assert(moved==bool(level)&&!sim.latest.gesture);
 }
 player.play(4,100,true);player.step(500,2,1,0,0,true);
 Arm59::route(sim,player,500,true);
 assert(sim.latest.right>sim.latest.left&&sim.latest.preview);
 Arm59::route(sim,player,501,false);assert(!sim.latest.gesture);
 player.step(502,2,8,2,0,true);assert(!player.kind);
 player.step(503,2,9,3,0,true);assert(player.kind==Body59::Wake);
 player.step(504,2,1,0,0,false);assert(!player.kind);

 for(int level=1;level<=2;++level){
  player.step(1000,level,1,0,4,true);
  assert(player.kind==(level==2?7:4));
  player.step(1100,level,1,0,3,true);
  assert(player.kind==(level==2?8:3));
  player.step(1200,level,8,2,0,true);
  assert(!player.kind);
 }
 assert(Body59::part(7,2400)==Body59::Lean);
 assert(Body59::part(8,4799)==Body59::Stretch);
 assert(Body59::part(9,4800)==Body59::Wave);
 assert(Body59::part(9,7200)==0);
}
