// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
namespace Stability1111 {
struct Watch {
 uint32_t beat=0,since=0,stalls=0;
 bool watching=false,stuck=false;
 bool check(uint32_t now,bool playing,uint32_t pulse){
  if(!playing||!watching||pulse!=beat){
   watching=playing;beat=pulse;since=now;stuck=false;return false;
  }
  if(stuck||uint32_t(now-since)<4000)return false;
  stuck=true;++stalls;return true;
 }
};
struct Touch {
 uint32_t contacts=0,strokes=0,tickles=0,cancels=0,first=0;
 unsigned taps=0;
 bool release=false;
 void clear(){taps=0;}
 void cancel(){clear();release=true;++cancels;}
 bool tap(uint32_t now){
  if(!taps||now-first>1100){first=now;taps=0;}
  if(++taps!=3)return false;
  clear();++tickles;return true;
 }
 static bool post(bool icon,int x,int y){return icon&&x>=178&&x<=288&&y>=338&&y<=418;}
 static bool reset(uint32_t now,uint32_t previous,unsigned faults,bool held,uint32_t start){
  return (faults>=6||(held&&now-start>6000))&&now-previous>2500;
 }
};
}
