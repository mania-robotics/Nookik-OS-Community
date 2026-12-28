// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
namespace Environment56 {
enum Status {Off,Missing,Settling,Still,Moving,Tilted};
inline int magnitude(int v){return v<0?-v:v;}
inline int bound(int v,int n){return v>n?n:v< -n?-n:v;}
struct Sense {
 int base[3]={},old[3]={},smooth[3]={};
 unsigned steady=0,hold=0;
 int status=Settling,x=0,y=0;
 bool ready=false;
 void reset(){*this=Sense{};}
 // 10 Hz samples in milli-g. Store only a reference and the latest filter state.
 int sample(int ax,int ay,int az,int sensitivity){
  int a[]={ax,ay,az},change=0,norm=0;
  for(int i=0;i<3;i++){
   if(a[i]<-4000||a[i]>4000){reset();return status;}
   norm+=a[i]*a[i];change+=magnitude(a[i]-old[i]);old[i]=a[i];
   smooth[i]=steady||ready?(3*smooth[i]+a[i])/4:a[i];
  }
  int gate=sensitivity==1?300:sensitivity==3?110:185;
  if(!ready){
   if(change>65||norm<750*750||norm>1250*1250){steady=0;return status;}
   if(++steady<12)return status;
   for(int i=0;i<3;i++)base[i]=smooth[i];
   ready=true;
  }
  if(change>gate||norm<700*700||norm>1300*1300)hold=9;
  int dx=smooth[0]-base[0],dy=smooth[1]-base[1],dz=smooth[2]-base[2];
  bool tilt=magnitude(dx)+magnitude(dy)+magnitude(dz)>gate+(status==Tilted?0:85);
  status=hold?Moving:tilt?Tilted:Still;
  if(hold)hold--;
  x=status==Still?0:bound(dx/55,11);
  y=status==Still?0:bound(dy/65,7);
  if(status==Moving&&!x&&!y)y=-4;
  if(status==Tilted&&!x&&!y)y=dz>0?4:-4;
  return status;
 }
};
}
