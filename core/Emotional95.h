// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
#include <string.h>
namespace EC95 {
struct Entry {int rating=0;char note[61]={};};
struct Book {
 int day=0,minute=-1,seen=0,voice=0,level=3;
 Entry diary[14];
 char life[3][61]={};
 bool valid()const{
  if(day<0||minute< -1||minute>=1440||level<2||level>6||voice<0||voice>1)return false;
  for(auto &e:diary)if(e.rating<0||e.rating>5||e.note[60])return false;
  for(auto &s:life)if(s[60])return false;
  return true;
 }
 bool advance(int d){
  if(d<day||d<=0)return false;
  if(d==day)return true;
  int delta=d-day;
  for(int j=13;j>=0;--j)diary[j]=j>=delta?diary[j-delta]:Entry{};
  day=d;return true;
 }
 bool due(int d,int m)const{
  return minute>=0&&m>=minute&&m-minute<60&&d>0&&d>=day&&d>seen&&(d>day||!diary[0].rating);
 }
 bool rate(int d,int v){
  if(v<0||v>5||!advance(d))return false;
  seen=d;if(v)diary[0].rating=v;return true;
 }
 void train(bool success){if(success&&level<6)++level;else if(!success&&level>2)--level;}
};
inline int pose(int n){return n<=2?9:n==3?3:1;}
inline int cue(int n){return n<=2?5:n==3?1:7;}
inline int gain(int n){return n<=2?55:n==3?75:90;}
}
