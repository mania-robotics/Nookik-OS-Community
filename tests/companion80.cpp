// SPDX-License-Identifier: MPL-2.0
#include "Companion80.h"
#include "Initiative54.h"
#include <iostream>
#include <cassert>
int main(){
 for(int m: {0,419,420,1319,1320,1439}){
  int result=Initiative54::decide(41,2,3,1320,420,m,150,1,500,70,50,0,0,0,1);
  assert(bool(result)==(m>=420&&m<1320));
 }
 assert(!Initiative54::decide(73,2,3,0,0,600,150,3,500,70,50,0,0,0,1));
 int a[19];
 while(std::cin>>a[0]){
  for(int i=1;i<19;++i)if(!(std::cin>>a[i]))return 1;
  std::cout<<Companion80::choose80(a[0],a[1],a[2],a[3],a[4],a[5],a[6],a[7],a[8],a[9],a[10],a[11],a[12],a[13],a[14],a[15],a[16],a[17],a[18])<<'\n';
 }
}
