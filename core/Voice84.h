// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
namespace Voice84 {
enum class Intent : uint8_t { None, Clock, Quiz, Stop };
// Future offline model interface. No automatic dispatch or network transport.
struct Decoder {
 virtual bool wake(const int16_t*,unsigned)=0;
 virtual Intent command(const int16_t*,unsigned)=0;
 virtual void reset()=0;
 virtual ~Decoder()=default;
};
struct Meter {
 unsigned floor=0,level=0,frames=0,above=0,peak=0;
 bool active=false;
 void feed(const int16_t *x,unsigned n){
  if(n<2)return;
  unsigned a=0,b=0;
  for(unsigned i=0;i+1<n;i+=2){
   int l=x[i],r=x[i+1];a+=l<0?-l:l;b+=r<0?-r:r;
  }
  level=(a>b?a:b)/(n/2);
  if(level>peak)peak=level;
  if(frames<16){floor=(floor*frames+level)/(frames+1);++frames;return;}
  bool loud=level>floor*3+100;
  above=loud?(above<5?above+1:5):(above?above-1:0);
  active=above>=3;
  if(!loud)floor=(31*floor+level)/32;
 }
};
}
