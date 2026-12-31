// SPDX-License-Identifier: MPL-2.0
#include "core/Nss.h"
#include <cassert>
int main(){
 using namespace nss;
 static_assert(count==19,"migrated catalog");
 static_assert(sizeof(Monitor)<=32,"bounded state");
 for(unsigned mask=0;mask<=511;mask++){
  assert(compatible(mask));
  Profile p{m02Caps,0,(uint16_t)mask};
  for(unsigned i=7;i<=15;i++){
   bool present=bool((1u<<(i-7))&mask);
   assert(p.allows(i,Touch)==present&&p.allows(i,Voice)==present&&p.allows(i,Random)==present);
   assert(!p.access(i,Listen)&&!p.access(i,Recall)&&!p.allows(i,Schedule));
  }
 }
 assert(!compatible(512));
 Profile p{m02Caps,Weather|Postcode,2};
 Job j;
 assert(!j.start(3,p,Voice,8));assert(j.start(3,p,Touch,8));
 assert(j.access(p,Weather)&&!j.access(p,Recall)&&!j.access(p,Listen));
 assert(!j.feedback(7,40)&&j.feedback(8,40)&&!j.feedback(8,20));
 assert(j.step(8,Paused)&&!j.access(p,Weather)&&!j.feedback(8,50));
 assert(j.step(8,Active));p.grants=0;assert(!j.access(p,Weather));
 assert(j.step(8,Failed)&&!j.step(8,Active));
 Monitor m;
 m.update(2,p,Touch,false);auto id=m.current.goal;
 m.update(-1,p,Touch,true);assert(m.current.state==Paused);
 m.update(2,p,Touch,false);assert(m.current.goal==id&&m.current.state==Active);
 m.update(8,p,Random,false);assert(m.current.goal!=id);
 p.installed=0;m.update(8,p,Touch,false);assert(m.current.state==Cancelled);
 assert(!p.supports(19)&&!p.supports(3));
}
