// SPDX-License-Identifier: MPL-2.0
#include "../core/Body59.h"
#include "../core/Living51.h"
#include <cassert>
int main(){
 using namespace Personality63;
 using namespace Body59;
 assert(!set(nullptr)&&delayMs(19000)==19000&&reaction(Wave,2)==Welcome);
 uint8_t v[]={0,100,0,100,0,100,0,100};
 assert(set(v)&&reaction(Wave,2)==Nod&&reaction(Laugh,2)==Nod);
 assert(reaction(Lean,2)==Listen&&reaction(Nod,2)==Listen);
 assert(scale(10)==5&&delayMs(19000)==13300);
 v[0]=100;v[7]=101;
 assert(!set(v)&&values()[0]==0);
 Player player;
 player.step(0,2,8,0,Wave,true);assert(!player.kind);
 player.step(1,2,1,2,Wave,true);assert(!player.kind);
 player.step(2,2,1,0,Wave,false);assert(!player.kind);
 player.step(3,2,1,0,Wave,true);assert(player.kind==Nod);
}
