// SPDX-License-Identifier: MPL-2.0
#include "Relationship77.h"
#include <cassert>
int main(){
 R77::History h;
 constexpr uint32_t t=1800000000;
 assert(h.free(0,t)&&!h.free(0,0));
 for(int i=0;i<40;i++)h.until[i]=t+R77::span;
 for(int i=0;i<40;i++){
  assert(!h.free(i,t+2419199));
  assert(h.free(i,t+2419200));
 }
 auto key=R77::hash("Question");
 assert(h.add(key,t));
 assert(!h.available(key,t+2419199)&&h.available(key,t+2419200));
 R77::Ritual r;
 assert(r.mark(100,2,6)&&!r.mark(100,2,6));
 assert(r.mark(101,2,6)&&r.favourite(101,2)==-1);
 assert(r.mark(102,2,6)&&r.favourite(102,2)==6);
 assert(r.favourite(102,1)==-1&&r.favourite(127,2)==6&&r.favourite(128,2)==-1);
 assert(!r.mark(99,2,6)&&r.mark(133,2,4)&&r.favourite(133,2)==-1);
}
