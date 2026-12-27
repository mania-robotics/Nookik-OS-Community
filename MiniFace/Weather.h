// SPDX-License-Identifier: MPL-2.0
#pragma once
namespace Weather {
enum State { Waiting, Available, Missing, Unavailable };
State state=Waiting;
int kind=0, tenths=0;
long stamp=0,until=0;
int low=0,high=0;
bool hasRange(){return state==Available && until>time(nullptr);}
uint32_t due=0;
void open(){state=Waiting;due=0;}
void receive(const String& r,uint32_t now){
  state=Unavailable;until=0;
  due=now+30000;
  if(r=="wx:none"){state=Missing;return;}
  int k,t,l,h;long ts,end; char extra;
  int count=sscanf(r.c_str(),"wx:%2d:%4d:%10ld:%4d:%4d:%10ld%c",&k,&t,&ts,&l,&h,&end,&extra);
  if((count!=3 && count!=6) ||
     k<0||k>10||t< -900||t>650||ts<time(nullptr)-7200||ts>time(nullptr)+600)return;
  if(count==6 && l>=-900 && l<=h && h<=650 && end>time(nullptr) && end<=time(nullptr)+90000){
    low=l;high=h;until=end;
  }
  kind=k;tenths=t;stamp=ts;state=Available;due=now+(until?600000:120000);
  if(until && until-time(nullptr)<600)due=now+1000u*(until-time(nullptr));
}
}
