// SPDX-License-Identifier: MPL-2.0
#include "../core/Adaptive49.h"
#include <cassert>
int main(){
 Adaptive49::Rhythm r;
 assert(r.valid() && !r.learn(5,1,1) && !r.allow(22,1));
 assert(r.suggest(6)==3 && r.suggest(18)==2);
 for(int i=1;i<=7;i++)assert(r.learn(9,i,4));
 assert(r.special(7)&&!r.special(8)&&r.peak()==0&&r.suggest(9)==4);
 r.frequency=1;
 assert(!r.allow(10,8)&&r.allow(9,8));
 assert(r.pause(9,8)&&!r.allow(9,8)&&r.allow(9,9));
 assert(r.pause(9,9)&&!r.allow(9,10)&&r.pause(9,10)&&r.allow(9,10));
 for(int i=0;i<100;i++)r.learn(9,10,0);
 assert(r.valid()&&r.suggest(9)==0&&r.days==8);
 r.frequency=0;assert(!r.allow(9,10));
 r.frequency=3;assert(!r.valid());
}
