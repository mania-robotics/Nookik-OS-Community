// SPDX-License-Identifier: MPL-2.0
#pragma once
namespace Safety98 {
struct Plan {
 int minute=-1,voice=0,seen=0,review=0;
 bool valid()const{return minute>=-1&&minute<1440&&(voice==0||voice==1)&&seen>=0&&review>=0;}
 int due(int day,int m)const{
  if(minute<0||m<minute||m-minute>=30||day<=seen)return 0;
  return review&&day-review>=7?2:1;
 }
};
}
