// SPDX-License-Identifier: MPL-2.0
#pragma once
namespace PC96 {
struct Day {int pause=-1,sleep=0,contact=0,games=0,shown=0,skip=0,later=-1;};
struct Plan {
 int profile=0,morning=480,pause=-1,social=0,sound=0,date=0;
 Day days[7];
 bool valid()const{return profile>=0&&profile<=3&&morning>=0&&morning<720&&pause>=-1&&pause<1440&&(social==0||social==1)&&(sound==0||sound==1)&&date>=0;}
 bool roll(int d){
  if(!valid()||d<date||d<=0)return false;
  int gap=d-date;
  if(gap)for(int j=6;j>=0;--j)days[j]=j>=gap?days[j-gap]:Day{};
  date=d;return true;
 }
 int idea()const{
  int sum=0,n=0,lo=1440,hi=-1;
  for(auto &x:days)if(x.pause>=0){
   if(x.pause<lo)lo=x.pause;
   if(x.pause>hi)hi=x.pause;
   sum+=x.pause;if(++n==3)break;
  }
  if(n<3||hi-lo>60)return -1;
  int avg=sum/n;
  return pause>=0&&avg-pause<15&&pause-avg<15?-1:avg;
 }
 int due(int m)const{
  const auto &x=days[0];
  if(!profile||x.skip||m<0||m>=1440)return 0;
  if(!(x.shown&1)&&!x.sleep&&m>=morning&&m<morning+30)return 1;
  if(profile<2)return 0;
  bool reduce=true;
  for(int j=1;j<=2;j++)if(!(days[j].shown&2)||days[j].pause>=0)reduce=false;
  int at=x.later>=0?x.later:pause;
  if(!reduce&&x.pause<0&&at>=0&&m>=at&&m<at+20&&(!(x.shown&2)||x.later>=0))return 2;
  if(profile==3&&social&&!(x.shown&4)&&!x.contact&&!days[1].contact&&m>=1020&&m<1050)return 4;
  return 0;
 }
 bool apply(int op,int m){
  auto &x=days[0];
  switch(op){
   case 1:case 2:case 3:x.sleep=op;break;
   case 4:x.pause=m;x.later=-1;break;
   case 5:if(idea()<0)return false;pause=idea();break;
   case 6:x.contact=1;break;
   case 7:x.skip=1;x.later=-1;break;
   case 8:if(m>=1430||x.later!=-1||!(x.shown&2)||x.pause>=0)return false;x.later=m+10;break;
   case 9:if(x.games<99)++x.games;break;
   case 10:{int k=due(m);if(!k)return false;x.shown|=k;if(k==2&&x.later>=0)x.later=-2;break;}
   default:return false;
  }
  return true;
 }
};
}
