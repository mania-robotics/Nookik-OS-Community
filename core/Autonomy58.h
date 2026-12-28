// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
namespace Autonomy58 {
// One four-bit score per interest. No activity history or user identity.
inline int slot(int hour){return hour<6||hour>=22?-1:(hour-6)/4;}
inline int rank(int interests,int k){return k>=0&&k<4?(interests>>(k*4))&15:0;}
inline int finish(int interests,int hobby){
 if(hobby<0||hobby>3)return interests;
 int out=0;
 for(int k=0;k<4;k++){
  int n=rank(interests,k);
  n=k==hobby?(n>12?15:n+3):n?n-1:0;
  out|=n<<(4*k);
 }
 return out;
}
inline int choose(int date,int period,int seed,int mask,int scores,int trait,int fav,int curiosity,int previous){
 if(period<0||period>3||date<20240101||date>99991231||mask<1||mask>15)return -1;
 int best=-1,high=-1000;
 for(int k=0;k<4;k++)if(mask&(1<<k)){
  uint32_t v=uint32_t(date)*331u+uint32_t(seed)*131u+uint32_t(period)*47u+uint32_t(k)*101u;
  v=(v^(v>>11))*2654435761u;
  int score=int((v>>16)%11)+rank(scores,k)/3+(k==period?6:0);
  if((trait==1&&k==1)||(trait==2&&k==3)||(trait==3&&k==0))score+=4;
  if((fav==0&&k==1)||(fav==1&&k==3)||(fav==2&&k==2))score+=3;
  if(curiosity>60&&(k==2||k==3))score+=2;
  if(k==previous)score-=32;
  if(score>high){high=score;best=k;}
 }
 return best;
}
inline bool allowed(int hour,int day,int savedDay,int done,int idle,int energy,int safe){
 int p=slot(hour);
 return safe&&p>=0&&day>=20240101&&day<=99991231&&day>=savedDay&&
  (day!=savedDay||!(done&(1<<p)))&&idle>=90&&energy>=35;
}
struct Record{
 uint32_t day=0;
 uint16_t scores=0,seed=0;
 uint8_t enabled=0,mask=15,done=0,previous=4,version=58;
 bool valid()const{return version==58&&enabled<=1&&mask&&mask<=15&&done<=15&&previous<=4&&seed&&(!day||(day>=20240101&&day<=99991231));}
};
}
