// SPDX-License-Identifier: MPL-2.0
#pragma once
namespace Night52 {
struct Schedule {
 int from=1320,to=360;
 bool enabled=true;
 bool valid()const{return from>=0&&from<1440&&to>=0&&to<1440&&from!=to;}
 bool asleep(int minute)const{
  if(!enabled||minute<0||minute>=1440||!valid())return false;
  return from<to?(minute>=from&&minute<to):(minute>=from||minute<to);
 }
 unsigned encode()const{return from+1440u*(to+1440u*enabled);}
 bool decode(unsigned code){
  if(code>=4147200u)return false;
  Schedule s;s.from=code%1440;s.to=code/1440%1440;s.enabled=code>=2073600;
  if(!s.valid())return false;
  *this=s;return true;
 }
};
}
