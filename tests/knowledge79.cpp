// SPDX-License-Identifier: MPL-2.0
#include "Knowledge79.h"
#include "Notes79.h"
#include <cassert>
#include <cstdio>
int main(){
 using namespace Learn78;
 Progress p;
 Model m;
 const unsigned now=1800000000;
 assert(p.focus()==-1);
 for(int i=0;i<1000;i++){
  assert(*notes79[0][i]&&*notes79[1][i]);
  m.due[i]=now+200;
 }
 assert(p.task(m,1000,now,20000)==-1);
 m.due[300]=-int(now);
 assert(p.task(m,1000,now,20000)==300);
 p.add(300,false,20000);
 assert(p.task(m,1000,now,20000)==-1&&p.days==1);
 p.add(400,true,0);p.add(500,true,0);p.add(600,false,0);
 assert(p.sum(p.tries)==4&&p.sum(p.hits)==2&&p.best==2&&!p.streak);
 for(int i=0;i<1000;i++)m.due[i]=0;
 for(unsigned d=20001;d<20031;d++){
  int x=p.task(m,1000,now,d);
  assert(x>=0&&x<1000);
  printf("%d ",x);
  p.add(x,d%3!=0,d);m.due[x]=now+1000;
 }
 assert(p.days==31);
}
