// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
// No device I/O. Both displays feed the same monotonic time and input events.
struct Games22 {
 unsigned kind=0,phase=0,at=0,result=0,wait=0,turns=0,matched=0,a=9,b=9;
 unsigned cards[8]={};
 void open(unsigned id,unsigned seed){
  kind=id;phase=at=result=turns=matched=0;a=b=9;
  for(unsigned i=0;i<8;i++)cards[i]=1+i%4;
  for(unsigned i=7;i;i--){
   seed=1664525u*seed+1013904223u;
   unsigned j=(seed>>8)%(i+1),tmp=cards[i];cards[i]=cards[j];cards[j]=tmp;
  }
 }
 unsigned cell(unsigned i)const{
  if(i>=8)return 0;
  return (matched&(1u<<i))||a==i||b==i?cards[i]:0;
 }
 void step(unsigned key,unsigned now,unsigned seed){
  unsigned age=now-at;
  if(kind==6){
   if(b<8&&age>=760){a=b=9;phase=0;}
   if(key==9){open(kind,seed);return;}
   if(!key||key>8||b<8)return;
   unsigned i=key-1;
   if(i==a||(matched&(1u<<i)))return;
   if(a==9){a=i;return;}
   turns++;
   if(cards[a]==cards[i]){matched|=(1u<<a)|(1u<<i);a=9;if(matched==255)phase=2;}
   else{b=i;at=now;phase=1;}
  }else if(kind==7){
   if(phase==1&&age>=wait)phase=3;
   if(key!=9)return;
   if(phase==1){phase=4;return;}
   if(phase==3){result=age-wait;phase=2;return;}
   wait=1300+seed%3001;at=now;phase=1;
  }else{
   if(phase==1&&age>=duration())phase=2;
   if(key==9&&phase!=1){
    result=seed%(kind==5?2:6);at=now;phase=1;
   }
  }
 }
 unsigned duration()const{return kind==8?2450:kind==5?1380:1100;}
 unsigned progress(unsigned now)const{
  if(!phase)return 0;
  if(phase!=1||now-at>=duration())return 1000;
  unsigned left=1000-(now-at)*1000/duration();
  return 1000-left*left/1000;
 }
};
