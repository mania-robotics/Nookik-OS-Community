// SPDX-License-Identifier: MPL-2.0
#include "core/Together46.h"
#include <cassert>
using namespace Together46;
int main(){
 Session a;
 uint32_t t=0xffffff00u;
 a.start(t,true);assert(a.invited&&a.beat(t)==1&&a.beat(t+500)==2);
 a.press(6,t+500);assert(!a.taps);
 assert(a.tick(t+1100)&&a.stage==Wait);
 assert(a.tick(t+9099)&&!a.tick(t+9100));
 a.start(0);a.tick(1100);a.press(5,1200);assert(a.tick(21199)&&!a.tick(21200));
 a.start(0);a.tick(1100);a.press(6,1300);assert(a.stage==Wait);a.press(6,1500);assert(a.stage==Matched);
 a.start(0);a.tick(1100);a.press(7,1600);assert(a.stage==Matched);
 a.reset();a.press(3,0);
 for(int i=0;i<6;i++){
  a.press(10+i/2,0);assert(a.stage==Ask&&a.question==i);
  a.press(5,0);assert(a.hint&&a.answer==-1);
  assert(quiz[0][i].key==quiz[1][i].key);
  a.press(10+quiz[0][i].key,0);assert(a.stage==Result);
  a.press(2,0);assert(a.stage==Pick);
 }
 for(int i=0;i<9;i++){
  a.reset();a.press(4,0);a.press(10+i/3,0);assert(a.stage==Message);
  a.press(10+i%3,0);assert(a.stage==Card&&a.picture==i/3&&a.message==i%3);
  a.press(1,0);assert(a.stage==Home&&!a.picture&&!a.message);
 }
}
