// SPDX-License-Identifier: MPL-2.0
#include "../MiniFace/Dialog.h"
#include <initializer_list>
#include <cassert>
#include <cstdio>
int main(){
 unsigned hash=1;
 for(int k=0;k<=Conversation55::Last;k++)for(int p=0;p<=9;p++)
 for(int e:{15,65})for(int j:{40,90})for(int t=0;t<4;t++){
  int r=Dialog17::decide(k,p,e,j,t);
  assert((r>>16)<=9&&(r&255)<=61&&((r>>8)&255)<=9);
  hash=hash*31u+r;
 }
 printf("%u\n",hash);
}
