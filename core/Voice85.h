// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Feedback88.h"
#include <math.h>
#include <stdint.h>
#include <string.h>
namespace Voice85 {
// 20 ms frames, a short log-spectrum template per phrase. No stored PCM.
struct Feature {
 int8_t x[12];
 void extract(const int16_t* p){
  static const int bins[]={3,5,7,10,14,18,23,29,37,48,62,80};
  unsigned a=0,b=0;
  for(int i=0;i<640;i+=2){a+=abs(int(p[i]));b+=abs(int(p[i+1]));}
  p+=b>a;
  float v[12],mean=0;
  for(int k=0;k<12;k++){
   float c=2*cosf(6.2831853f*bins[k]/320),s=0,t=0;
   for(int i=0;i<640;i+=2){float u=p[i]+c*s-t;t=s;s=u;}
   v[k]=logf(1+fabsf(s*s+t*t-c*s*t));mean+=v[k]/12;
  }
  for(int k=0;k<12;k++)x[k]=int8_t((v[k]-mean)*4);
 }
};
struct Pattern { Feature f[125]; int n; };
// 16 temporal slices, two signed 4-bit spectral levels per byte.
struct Bank {
 uint8_t count,frames[3],data[3][16][6];
 bool valid()const{
  if(count>3)return false;
  for(int i=0;i<count;i++)if(frames[i]<12||frames[i]>125)return false;
  return true;
 }
 void add(const Pattern& s){
  if(count>=3||s.n<12||s.n>125)return;
  frames[count]=s.n;
  for(int j=0;j<16;j++)for(int k=0;k<12;k++){
   int a=j*s.n/16,b=(j+1)*s.n/16;
   if(b==a)++b;
   int sum=0;
   for(int i=a;i<b;i++)sum+=s.f[i].x[k];
   int q=int(roundf(float(sum)/(3*(b-a))))+8;
   uint8_t v=q<0?0:q>15?15:q;
   auto &z=data[count][j][k/2];
   if(k%2)z|=v<<4;else z=v;
  }
  ++count;
 }
 void expand(int slot,Pattern& r)const{
  r.n=frames[slot];
  for(int i=0;i<r.n;i++)for(int k=0;k<12;k++)
   r.f[i].x[k]=3*(int((data[slot][i*16/r.n][k/2]>>(4*(k%2)))&15)-8);
 }
};
struct Engine {
 Bank ref[19];
 unsigned installed;int suggestion;bool wakeOnly;
 Pattern sample,work;
 int sensitivity;
 Voice88::Learning learning;
 int cost[2][126],gap,target;
 unsigned mask;
 bool armed,overflow;
 uint32_t since;
 void clear(){memset(this,0,sizeof *this);}
 void reset(int id){suggestion=0;sample={};gap=0;target=id;armed=overflow=false;}
 int distance(const Pattern& r){
  if(!r.n||sample.n*3<2*r.n||r.n*3<2*sample.n)return 9999;
  for(int j=0;j<=r.n;j++)cost[0][j]=j?10000000:0;
  for(int i=1;i<=sample.n;i++){
   auto prev=cost[(i-1)&1],row=cost[i&1];row[0]=10000000;
   for(int j=1;j<=r.n;j++){
    int d=0;
    for(int k=0;k<12;k++)d+=abs(int(sample.f[i-1].x[k])-r.f[j-1].x[k]);
    int m=prev[j]<row[j-1]?prev[j]:row[j-1];
    row[j]=d+(prev[j-1]<m?prev[j-1]:m);
   }
  }
  return cost[sample.n&1][r.n]*2/(sample.n+r.n);
 }
 // -1 pending, -2 learned, 0 armed, 1..8 command
 int feed(const int16_t* p,bool loud,uint32_t now){
  if(armed&&now-since>=6000)reset(target);
  if(loud){gap=0;if(sample.n<125)sample.f[sample.n++].extract(p);else overflow=true;return -1;}
  if(!sample.n||++gap<14)return -1;
  int result=-1;
  if(!overflow&&sample.n>=12){
   if(target>=0&&target<19){ref[target].add(sample);mask|=1u<<target;result=-2;}
   else {
    int best=9999,next=9999,id=-1;
    for(int i=0;i<(wakeOnly&&!armed?1:19);i++){
     if(i>=9&&!(installed&(1u<<(i-9))))continue;
     int score=9999;
     for(int slot=0;slot<ref[i].count;slot++){
      ref[i].expand(slot,work);
      int d=distance(work);if(d<score)score=d;
     }
     if(score<best){next=best;best=score;id=i;}else if(score<next)next=score;
    }
    if(best<learning.limit(id,sensitivity)&&next-best>=5){
     if(id==0){since=now;armed=true;result=0;}
     else if(armed){result=id;armed=false;}
    }else if(armed&&id>0&&best<learning.limit(id,sensitivity)+8){
     suggestion=id;armed=false;result=-6;
    }
   }
  }
  sample={};gap=0;overflow=false;return result;
 }
};
}
