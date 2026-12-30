// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
namespace R77 {
constexpr uint32_t span=28u*86400;
struct History {
 uint32_t until[40]={};
 struct Extra{uint32_t key,end;} extra[48]={};
 bool free(int i,uint32_t now) const {return now>=1704067200&&i>=0&&i<40&&until[i]<=now;}
 bool available(uint32_t key,uint32_t now)const{
  if(now<1704067200)return false;
  for(auto e:extra)if(e.key==key&&e.end>now)return false;
  return true;
 }
 bool add(uint32_t key,uint32_t now){
  for(auto &e:extra)if(e.key==key||e.end<=now){e={key,now+span};return true;}
  return false;
 }
};
inline uint32_t hash(const char* s){
 uint32_t h=2166136261u;
 while(*s)h=(h^uint8_t(*s++))*16777619u;
 return h;
}
inline int slot(int hour){return hour<12?0:hour<18?1:2;}
struct Ritual {
 uint32_t day=0,bits[3][7]={};
 bool mark(uint32_t d,int s,int k){
  if(!d||d<day||s<0||s>2||k<0||k>6)return false;
  if(d>day){
   for(auto &a:bits)for(auto &b:a)b=d-day>=28?0:((b<<(d-day))&0xfffffff);
   day=d;
  }
  if(bits[s][k]&1)return false;
  bits[s][k]|=1;return true;
 }
 int favourite(uint32_t d,int s)const{
  if(d<day||d-day>=28||s<0||s>2)return -1;
  int best=-1,n=2;
  for(int k=0;k<7;k++){
   int count=__builtin_popcount(bits[s][k]&((1u<<(28-(d-day)))-1));
   if(count>n){best=k;n=count;}
  }
  return best;
 }
};
}
