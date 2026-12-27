// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
namespace Evolution47 {
// Only activity IDs. No names, text, photo data or network events.
struct Memory {
 uint8_t version=1,weights[3]={},recent[3]={},count=0;
 bool valid()const{
  if(version!=1||count>250)return false;
  unsigned sum=0;
  for(int i=0;i<3;i++){
   if(weights[i]>24||recent[i]>3||bool(recent[i])!=(i<count))return false;
   sum+=weights[i];
  }
  return count==0?!sum:sum&&sum<=count*3u;
 }
 int favourite()const{
  if(count<3)return -1;
  int best=0;
  for(int i=1;i<3;i++)if(weights[i]>weights[best])best=i;
  for(int i=0;i<3;i++)if(i!=best&&weights[best]<weights[i]+2)return -1;
  return best;
 }
 bool finish(int id){
  if(id<0||id>2)return false;
  for(int i=0;i<3;i++)
   weights[i]=i==id?(weights[i]>21?24:weights[i]+3):(weights[i]?weights[i]-1:0);
  recent[2]=recent[1];recent[1]=recent[0];recent[0]=id+1;
  count=count==250?246:count+1;
  return count%5==0;
 }
};
}
