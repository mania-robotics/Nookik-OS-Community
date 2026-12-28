// SPDX-License-Identifier: MPL-2.0
#include "../core/Autonomy58.h"
#include <cassert>
#include <cstdio>
int main(){
 using namespace Autonomy58;
 assert(slot(5)==-1&&slot(6)==0&&slot(10)==1&&slot(14)==2&&slot(18)==3&&slot(22)==-1);
 assert(!allowed(8,20261224,0,0,89,80,1));
 assert(!allowed(8,20261224,0,0,100,34,1));
 assert(!allowed(8,20261224,0,0,100,80,0));
 assert(!allowed(8,20261224,20261225,0,100,80,1));
 assert(!allowed(8,20261224,20261224,1,100,80,1));
 assert(allowed(8,20261225,20261224,15,90,35,1));
 for(int mask=1;mask<=15;mask++){
  int scores=0,previous=4;
  for(int d=1;d<=28;d++)for(int p=0;p<4;p++){
   int k=choose(20261200+d,p,452,mask,scores,d%4,d%3,70,previous);
   assert(k>=0&&k<4&&(mask&(1<<k)));
   if(mask&(mask-1))assert(k!=previous);
   previous=k;scores=finish(scores,k);
   printf("%d %d\n",k,scores);
  }
 }
}
