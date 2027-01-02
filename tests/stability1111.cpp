// SPDX-License-Identifier: MPL-2.0
#include "../core/Stability1111.h"
#include "../core/TouchReset803.h"
#include <cassert>
#include <cstdio>
#include <initializer_list>
using namespace Stability1111;
int main(){
 for(unsigned days:{7u,30u,60u}){
  Watch w;Touch t;unsigned tests=0;
  for(uint64_t ms=0;ms<=uint64_t(days)*86400000;ms+=60000){
   uint32_t now=ms;
   assert(!Touch::post(true,233,80)&&!Touch::post(true,233,233));
   assert(Touch::post(true,233,378)&&!Touch::post(false,233,378));
   assert(!t.tap(now)&&!t.tap(now+250)&&t.tap(now+500));
   assert(!t.tap(now+800));t.cancel();assert(!t.tap(now+900));t.clear();
   assert(!Touch::reset(now,now-3000,5,false,0));
   assert(Touch::reset(now,now-3000,6,false,0));
   assert(Touch::reset(now,now-7000,0,true,now-6100));
   assert(!Touch::reset(now,now-2000,6,false,0));
   TouchReset803 r;r.begin(now);assert(r.advance(now+14)==TouchReset803::HoldLow);
   assert(r.advance(now+15)==TouchReset803::Raise);
   assert(r.advance(now+135)==TouchReset803::Ready);
   for(unsigned i=0;i<20;i++)assert(!w.check(now+i*500,true,i));
   assert(!w.check(now+13499,true,19));
   assert(w.check(now+13500,true,19));
   assert(!w.check(now+14000,true,19)&&w.stuck);
   assert(!w.check(now+14500,false,19)&&!w.stuck);
   ++tests;
  }
  assert(w.stalls==tests&&t.tickles==tests);
  printf("%u days: %u minute samples OK\n",days,tests);
 }
 Touch t;assert(!t.tap(0xffffff00u)&&!t.tap(0xffffff80u)&&t.tap(200));
 Watch w;assert(!w.check(0xffffff00u,true,2)&&w.check(3744,true,2));
}
