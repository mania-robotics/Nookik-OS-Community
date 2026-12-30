// SPDX-License-Identifier: MPL-2.0
#include "TouchReset803.h"
#include <cassert>
int main(){
 TouchReset803 r;
 assert(r.advance(0)==r.Ready);
 for(unsigned i=0;i<10000;i++){
  uint32_t t=i*1000003u-10u;
  r.begin(t);
  assert(r.advance(t+14)==r.HoldLow);
  uint32_t raised=t+15+i%200;
  assert(r.advance(raised)==r.Raise);
  assert(r.advance(raised+119)==r.Settling);
  assert(r.advance(raised+120)==r.Ready);
 }
}
