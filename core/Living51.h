// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
#include "Personality63.h"
namespace Living51 {
enum Mode {Normal, Rest, Sleep, Wake, Follow, Peek, Sway};
inline bool sleeping(uint32_t idle,int hour,int level,bool here,int energy){
 return !here||energy<=8||(level>0&&hour>=0&&(hour<6||hour>=22)&&idle>=90000);
}
struct Mind {
 Mode mode=Normal;
 uint32_t started=0,wait=0,seed=7219;
 int previous=-1,side=1;
 Mode set(Mode m,uint32_t now){
  if(mode!=m){mode=m;started=now;}
  return mode;
 }
 // Explicit, silent demonstration. Only transient motion state is affected.
 bool demo=false;
 uint32_t demoStart=0;
 void preview(uint32_t now){
  demo=true;demoStart=started=now;wait=0;mode=Follow;
 }
 bool previewing(uint32_t now)const{return demo&&now-demoStart<14250u;}
 Mode step(uint32_t now,uint32_t idle,int hour,int level,bool busy,bool quiet,
           bool here,int energy,int bond,int curiosity,int favourite,bool scheduled=false){
  if(demo){
   if(!busy&&here&&energy>8&&previewing(now)){
    uint32_t elapsed=now-demoStart;
    unsigned scene=elapsed/4200u;
    mode=scene==0?Follow:scene==1?Peek:scene==2?Sleep:Wake;
    started=demoStart+4200u*scene;
    return mode;
   }
   demo=false;wait=0;set(Normal,now);
  }
  const bool night=hour>=0&&(hour<6||hour>=22);
  if(!busy&&scheduled){wait=0;return set(Sleep,now);}
  if(!level||busy){wait=0;return set(Normal,now);}
  if(sleeping(idle,hour,level,here,energy)){
   wait=0;return set(Sleep,now);
  }
  if(mode==Sleep)return set(Wake,now);
  if(mode==Wake&&now-started<1650)return Wake;
  if(quiet||night||energy<=22){wait=0;return set(Rest,now);}
  if(idle<15000){wait=0;return set(Normal,now);}
  if(mode>=Follow&&now-started<4200)return mode;
  if(mode!=Normal){set(Normal,now);wait=0;}
  if(!wait){
   seed=seed*1664525u+1013904223u;
   started=now;
   wait=(level==1?46000u:19000u)+(seed>>16)%18000u;
   if(bond>=60)wait-=4000;
   wait=Personality63::delayMs(wait);
   return Normal;
  }
  if(now-started<wait)return Normal;
  int pick=((seed>>9)%3+(favourite>=0?favourite:curiosity>=70?1:2))%3;
  int bias=Personality63::delta(Personality63::Curious);
  if(int(seed%50)<bias)pick=1;
  if(int(seed%50)<-bias&&pick==1)pick=2;
  if(pick==previous)pick=(pick+1+(seed&1))%3;
  previous=pick;side=seed&2?1:-1;wait=0;
  return set(Mode(Follow+pick),now);
 }
};
}
