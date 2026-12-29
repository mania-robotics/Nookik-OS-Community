// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
#include "Personality63.h"
namespace Body59 {
// Visual channels only. Limbs are normalized offsets for the virtual model.
enum Gesture {Rest,Nod,Lean,Laugh,Wave,Listen,Stretch,Welcome,Playful,Wake};
inline int reaction(int cue,int level){
 using namespace Personality63;
 if(!level)return Rest;
 if(cue==Wave)return level==2&&delta(Play)>=-20?Welcome:delta(Play)<-20?Nod:Wave;
 if(cue==Laugh)return delta(Humor)<-20?Nod:level==2||delta(Humor)>20?Playful:Laugh;
 if(cue==Lean&&delta(Care)>20)return Listen;
 if(cue==Lean&&delta(Care)<-20)return Nod;
 if(cue==Nod&&delta(Talk)<-20)return Listen;
 if(cue==Nod&&delta(Talk)>20)return Wave;
 return cue;
}
inline uint32_t duration(int k){return k>=Welcome&&k<=Wake?7200u:2400u;}
inline int part(int k,uint32_t elapsed){
 if(elapsed>=duration(k)||k<1||k>Wake)return Rest;
 if(k<Welcome)return k;
 static constexpr int scenes[][3]={{Wave,Lean,Nod},{Laugh,Stretch,Laugh},{Stretch,Listen,Wave}};
 return scenes[k-Welcome][elapsed/2400];
}
struct Motion {
 int dx=0,dy=0,tilt=0,left=0,right=0;
};
inline int ease(int x){
 if(x<=0)return 0;
 if(x>=100)return 100;
 return x*x*(300-2*x)/10000;
}
inline int pulse(int t,int begin,int top,int end){
 return t<top?ease((t-begin)*100/(top-begin)):100-ease((t-top)*100/(end-top));
}
inline Motion frame(int gesture,int t,int level){
 Motion m;
 if(t<0||t>=2400||level<1||level>2)return m;
 int a=pulse(t,0,500,2190),b=pulse(t,250,940,2400);
 switch(gesture){
 case Nod:{
  int n=pulse(t,0,345,790)+pulse(t,820,1100,1600)*2/3;
  m.dy=9*n/100;m.left=n/8;m.right=n/8;break;}
 case Lean:
  m.dx=5*a/100;m.dy=3*b/100;m.tilt=46*a/100;m.left=24*b/100;m.right=12*a/100;break;
 case Laugh:{
  int n=pulse(t,0,190,430)+pulse(t,430,625,860)+pulse(t,860,1110,1440);
  m.dy=-7*n/100;m.tilt=(pulse(t,0,300,740)-pulse(t,740,1060,1560))/4;
  m.left=(a+n)/4;m.right=(a+n)/4;break;}
 case Wave:
  m.right=(60*a+26*(pulse(t,400,630,870)+pulse(t,890,1120,1390)))/100;
  m.tilt=-30*b/100;m.dy=-3*a/100;m.left=a/10;break;
 case Listen:
  m.tilt=-55*b/100;m.dx=-4*b/100;m.dy=3*a/100;m.right=a/7;break;
 case Stretch:
  m.dy=-6*a/100;m.left=80*a/100;m.right=80*b/100;m.tilt=(a-b)/4;break;
 default:return m;
 }
 m.dx=m.dx*level/2;m.dy=m.dy*level/2;m.tilt=m.tilt*level/2;
 m.left=m.left*level/2;m.right=m.right*level/2;
 return m;
}
struct Player {
 uint32_t started=0;
 int kind=0,lastPose=-1,lastMode=-1;
 bool demo=false;
 Motion motion;
 void play(int k,uint32_t now,bool preview=false){
  if(k<1||k>Wake)return;
  kind=k;started=now;demo=preview;
 }
 void clear(){kind=0;demo=false;motion=Motion{};}
 bool showing(uint32_t now)const{return demo&&now-started<duration(kind);}
 void step(uint32_t now,int level,int pose,int mode,int cue,bool safe){
  int previous=lastPose,oldMode=lastMode;lastPose=pose;lastMode=mode;
  if(!safe||!level||pose==8||mode==2){clear();return;}
  if(kind&&now-started>=duration(kind))clear();
  if(cue>0){
   play(reaction(cue,level),now);
  }
  else if(!kind){
   if(mode==3&&oldMode==2)play(level==2?Wake:Stretch,now);
   else if(previous>=0&&previous!=pose){
    if(pose==1)play(reaction(Nod,level),now);
    else if(pose==3)play(Listen,now);
    else if(pose==9)play(Lean,now);
   }
  }
  motion=frame(part(kind,now-started),int((now-started)%2400),level);
  motion.dx=Personality63::scale(motion.dx);
  motion.dy=Personality63::scale(motion.dy);
  motion.tilt=Personality63::scale(motion.tilt);
  motion.left=Personality63::scale(motion.left);
  motion.right=Personality63::scale(motion.right);
  if(motion.left>100)motion.left=100;
  if(motion.right>100)motion.right=100;
 }
};
}
