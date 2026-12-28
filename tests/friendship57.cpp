// SPDX-License-Identifier: MPL-2.0
#include "../core/Friendship57.h"
#include <cassert>
#include <cstdio>
int main(){
 using Friendship57::profile;
 assert(profile(0,0,false)==(8|(1<<12)));
 assert(profile(1,111,false)<0&&profile(3,170,false)<0&&profile(256,123,true)<0);
 assert(((profile(3,631,true)>>9)&7)==7);
 assert((profile(50,631,true)&7)==5);
 assert(((profile(8,331,true)>>12)&7)==1);
 assert(((profile(8,331,false)>>12)&7)==4);
 unsigned hash=1;
 for(int n=0;n<256;n++)for(int r=0;r<=666;r++)for(int h=0;h<2;h++)
  hash=hash*31u+profile(n,r,h);
 printf("%u\n",hash);
}
