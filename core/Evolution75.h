// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Diary53.h"
#include "Personality63.h"
namespace Evolution75 {
constexpr uint8_t trait[]={0,1,2,5,4,7};
struct Change { uint32_t date; uint8_t kind,from,to,reserved; };
struct Book {
 uint8_t base[8]={},gain[8]={},enabled=0,limit=10,mask=0,count=0;
 Change log[8]={};
 bool valid()const{
  if(enabled>1||(limit!=5&&limit!=10&&limit!=20)||mask>63||count>8)return false;
  for(int i=0;i<8;i++){
   if(base[i]>100||gain[i]>20||base[i]+gain[i]>100)return false;
   if(i<count){
    const auto& c=log[i];
    if(!Diary53::dateOK(c.date)||c.kind>5||c.from>=c.to||c.to>100||
        c.to-c.from>2||(i&&c.date>log[i-1].date))return false;
   }
  }
  return true;
 }
 int value(int i)const{return base[i]+(gain[i]>limit?limit:gain[i]);}
 bool record(uint32_t date,int k){
  if(!enabled||k<0||k>5||!Diary53::dateOK(date)||date<log[0].date)return false;
  if(date==log[0].date&&(mask&(1<<k)))return false;
  int i=trait[k],old=value(i);
  if(gain[i]>=limit||old>=100)return false;
  if(date!=log[0].date)mask=0;
  mask|=1<<k;
  gain[i]+=2;
  if(gain[i]>limit)gain[i]=limit;
  if(base[i]+gain[i]>100)gain[i]=100-base[i];
  for(int j=7;j;j--)log[j]=log[j-1];
  log[0]={date,uint8_t(k),uint8_t(old),uint8_t(value(i)),0};
  if(count<8)count++;
  return true;
 }
};
}
