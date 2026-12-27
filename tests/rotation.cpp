// SPDX-License-Identifier: MPL-2.0
#include "core/DisplayCycle.h"
#include "core/MenuTimeout.h"
#include <cassert>
int main(){
 DisplayCycle cycle;cycle.configure(23,5);cycle.enabled=true;
 assert(cycle.mask==23);
 const int order[]={0,1,0,2,0,4};
 for(unsigned i=0;i<200;i++){
  cycle.showClock(i*5000,true,false);
  assert(cycle.phase==order[i%6]);
 }
 assert(!menuExpired(18,false,true,false,false,240000,0));
 assert(menuExpired(18,false,false,false,false,240000,0));
}
