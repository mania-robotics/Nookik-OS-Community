// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
namespace Initiative54 {
// Minutes since epoch for spacing, local minutes for the quiet window.
// 1 greeting, 2 diary, 3..5 shared activities. No text or identifiers.
inline int decide(int flags,int pace,int limit,int from,int to,int minute,int elapsed,
                  int count,int idle,int energy,int curiosity,int favourite,int memory,
                  int penalty,int ready){
 if(!(flags&1)||!ready||minute<0||minute>=1440||energy<=22||count>=limit||
    pace<1||pace>3||elapsed<0||idle<8)return 0;
 if(from<to?(minute>=from&&minute<to):from>to&&(minute>=from||minute<to))return 0;
 if(elapsed<(pace==1?240:pace==2?120:45)+penalty*30)return 0;
 if(!count&&(flags&2))return 1;
 int delay=(pace==1?600:pace==2?240:90)+penalty*60;
 if(idle<delay)return 0;
 bool play=(flags&8)&&energy>=35;
 bool past=(flags&4)&&memory;
 if(past&&(!play||count%2||penalty>=2))return 2;
 if(!play)return 0;
 return favourite>=0&&favourite<3?3+favourite:(curiosity>55?4:3);
}
inline int feedback(int old,int accepted){
 return accepted?(old>0?old-1:0):(old<4?old+1:4);
}
struct State {
 uint32_t day=0,last=0;
 uint16_t from=1320,to=420;
 uint8_t flags=14,pace=2,limit=3,volume=50,count=0,penalty=0,version=54;
 bool valid()const{return version==54&&from<1440&&to<1440&&flags<128&&pace>=1&&pace<=3&&limit&&limit<=8&&volume<=100&&count<=8&&penalty<=4;}
};
}
