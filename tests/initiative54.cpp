// SPDX-License-Identifier: MPL-2.0
#include "../core/Initiative54.h"
#include <cassert>
#include <cstdio>
int main(){
 using namespace Initiative54;
 State s;assert(s.valid()&&!(s.flags&1));
 for(int flags=0;flags<256;flags++){s.flags=flags;assert(s.valid()==(flags<128));}
 int last=-1000,penalty=0;
 for(int day=0;day<42;day++){
  int count=0;
  for(int m=0;m<1440;m++){
   int now=day*1440+m;
   int k=decide(15,2,3,1320,420,m,now-last,count,1000,75,60,2,day>0,penalty,1);
   if(!k)continue;
   assert(m>=420&&m<1320&&count<3&&now-last>=120);
   if(!count)assert(k==1);
   if(k>=3){assert(k==5);penalty=feedback(penalty,day%3==0);}
   printf("%d %d %d\n",now,k,penalty);
   last=now;count++;
  }
  assert(count==3);
 }
 assert(!decide(15,2,3,0,0,600,300,0,500,22,55,1,1,0,1));
 assert(!decide(15,2,3,0,0,600,300,0,500,70,55,1,1,0,0));
 assert(!decide(4,2,3,0,0,600,300,0,500,70,55,1,1,0,1));
 assert(!decide(5,2,3,0,0,600,300,0,500,70,55,1,0,0,1));
 assert(!decide(15,2,3,0,0,600,-1,0,500,70,55,1,1,0,1));
}
