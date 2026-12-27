// SPDX-License-Identifier: MPL-2.0
#include "core/Moments.h"
#include <cassert>
int main(){
 Moments::Book b;
 assert(!b.add(Behavior::Social,2,100));
 assert(b.favorite(3)==3);
 for(unsigned i=1;i<=60;i++){
  assert(b.add(Behavior::Touch,i%2+1,i));
  if(i<=8)b.items[0].star=1;
 }
 assert(b.count==48&&b.stars()==8&&b.items[47].at==1);
 assert(b.favorite(3)==1);
 assert(b.add(Behavior::Away,8,100));
 assert(!b.add(Behavior::Motion,1,101));
 assert(!b.reunion(Behavior::Return,21699,9));
 assert(b.reunion(Behavior::Touch,21700,12)==4);
 assert(b.reunion(Behavior::Return,21700,22)==7);
 assert(b.add(Behavior::Touch,1,21700));
 assert(!b.away&&b.items[0].wait==21600&&b.items[0].event==Behavior::Return);
 b.erase(47);assert(b.stars()==7&&b.count==47);
}
