// SPDX-License-Identifier: MPL-2.0
#include "../core/Relationship52.h"
#include "../core/Night52.h"
#include "../core/Living51.h"
#include <cassert>
int main(){
 Relation52::Story s;
 assert(s.valid()&&!s.add(0,0)&&!s.add(20261201,6));
 for(int i=1;i<=30;i++){
  int date=20261200+i;
  assert(s.add(date,3)&&!s.add(date,3)&&s.add(date,4)&&s.valid());
  assert(s.level()==(i<2?0:i<5?1:i<14?2:i<30?3:4));
 }
 assert(!s.add(20261201,0)&&s.ritual(20270101,2)==2);
 assert(s.add(20270101,2)&&s.ritual(20270101,2)!=2);
 assert(s.add(20270101,1)&&s.add(20270101,0)&&s.ritual(20270101,2)==-1);
 Night52::Schedule n;
 for(int m=0;m<1440;m++)assert(n.asleep(m)==(m>=1320||m<360));
 n.from=765;n.to=810;assert(n.asleep(765)&&!n.asleep(810));
 Night52::Schedule copy;assert(copy.decode(n.encode())&&copy.from==765&&copy.to==810);
 n.enabled=false;assert(!n.asleep(780)&&!n.decode(4147200)&&!n.decode(0));
 Living51::Mind mind;
 assert(mind.step(1,0,12,2,false,false,true,65,0,0,-1,true)==Living51::Sleep);
 assert(mind.step(2,0,12,2,false,false,true,65,0,0,-1,false)==Living51::Wake);
}
