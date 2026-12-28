// SPDX-License-Identifier: MPL-2.0
#pragma once
namespace Friendship57 {
// Completed events only. No pending choices, identity, date or network data.
inline int group(int id){return id<1||id>6?0:id<=2?1:id<=5?2:4;}
inline int profile(int count,int recent,bool greeted){
 if(count<0||count>255||recent<0||recent>666)return -1;
 int a=group(recent/100),b=group(recent/10%10),c=group(recent%10);
 if(bool(a)!=(count>0)||bool(b)!=(count>1)||bool(c)!=(count>2)||
    (!a&&recent/100)||(!b&&recent/10%10)||(!c&&recent%10))return -1;
 int level=count>=50?5:count>=20?4:count>=8?3:count>=3?2:count?1:0;
 int goal=level==5?0:level==4?50:level==3?20:level==2?8:level==1?3:1;
 int mask=a|b|c,style=a&&(a==b||a==c)?a:b&&b==c?b:0;
 // Pick the missing category, otherwise rotate away from the latest one.
 int next=!(mask&1)?1:!(mask&2)?2:!(mask&4)&&!greeted?4:a==1?2:1;
 return level|(goal<<3)|(mask<<9)|(next<<12)|(style<<15);
}
}
