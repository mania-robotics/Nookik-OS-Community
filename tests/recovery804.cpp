// SPDX-License-Identifier: MPL-2.0
#include "Recovery804.h"
#include <cassert>
int main(){
 using namespace Recovery804;
 unsigned n=0;
 for(unsigned i=1;i<=3;i++){n=failures(true,n,10);assert(n==i);}
 assert(!failures(false,3,0)&&!failures(true,2,120));
 for(int a=0;a<16;a++){
  bool p=a&1,b=a&2,f=a&4,h=a&8;
  for(unsigned t=0;t<=100000;t+=100){
   auto r=decide(p,b,f,t,h);
   assert((r==Confirm)==(p&&h&&!f&&t>=60000));
   assert((r==Revert)==(p&&b&&(f||(!h&&t>=90000))));
   assert((r==Rescue)==((f&&!(p&&b))||(p&&!h&&!b&&t>=90000)));
  }
 }
}
