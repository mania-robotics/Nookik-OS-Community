// SPDX-License-Identifier: MPL-2.0
#include "../core/Environment56.h"
#include <cassert>
#include <cstdio>
int main(){
 using namespace Environment56;
 for(int level=1;level<=3;level++){
  Sense s;
  for(int n=0;n<100;n++){
   int x=n<20?0:n<45?500:n<65?-500:n<75?((n&1)?600:-600):0;
   int k=s.sample(x,n%6,x?866:1000,level);
   if(n==3)assert(k==Settling);
   if(n==19||n==99)assert(k==Still);
   if(n==20||n==72)assert(k==Moving);
   if(n==40)assert(k==Tilted&&s.x>0);
   if(n==64)assert(k==Tilted&&s.x<0);
   printf("%d %d %d\n",k,s.x,s.y);
  }
  assert(s.sample(9999,0,0,level)==Settling&&!s.ready);
  for(int i=0;i<100;i++)assert(s.sample(0,0,0,level)==Settling);
 }
}
