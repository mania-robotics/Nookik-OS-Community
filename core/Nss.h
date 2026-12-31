// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "NssCatalog.h"
namespace nss {
enum Trigger : uint16_t {Touch=1,Voice=2,Random=4,Schedule=8};
enum State : uint8_t {Installed,Ready,Started,Active,Paused,Ended,Cancelled,Failed};
enum Permission : uint16_t {Weather=1,News=2,Postcode=4,Speech=8,Sound=16,Listen=32,EmotionRead=64,Expression=128,Arm=256,Drive=512,Recall=1024,Remember=2048,Social=4096,Care=8192,Personality=16384,Notify=32768};
struct Profile {
 uint16_t capabilities,grants,installed;
 bool supports(unsigned i)const{
  if(i>=count)return false;
  const auto &m=modules[i];
  return (!m.bit||(m.bit&installed))&&!(m.required&~capabilities)&&!(m.permissions&~grants);
 }
 bool allows(unsigned i,Trigger trigger)const{
  return supports(i)&&trigger&&(trigger&(trigger-1))==0&&(modules[i].triggers&trigger);
 }
 bool access(unsigned i,unsigned request)const{
  return supports(i)&&request&&!(request&~unsigned(modules[i].permissions));
 }
};
constexpr uint16_t m02Caps=1|2|4|16|64;
inline bool compatible(unsigned mask){
 if(mask>511)return false;
 Profile p{m02Caps,0,static_cast<uint16_t>(mask)};
 for(unsigned i=7;i<=15;i++)if(mask&modules[i].bit){
  if(modules[i].bit!=(1u<<(i-7))||!p.allows(i,Touch))return false;
 }
 return true;
}
struct Job {
 uint32_t goal=0;
 uint8_t index=255,progress=0;
 State state=Installed;
 bool live()const{return state==Active||state==Paused||state==Started;}
 bool start(unsigned i,const Profile &p,Trigger via,uint32_t token){
  if(live()||!token||!p.allows(i,via))return false;
  index=i;goal=token;progress=0;state=Ready;return step(token,Started)&&step(token,Active);
 }
 bool step(uint32_t token,State next){
  if(!token||token!=goal)return false;
  if(!((state==Ready&&next==Started)||(state==Started&&next==Active)||
    (state==Active&&next==Paused)||(state==Paused&&next==Active)||
    (live()&&(next==Failed||next==Cancelled||next==Ended))))return false;
  state=next;if(next==Ended)progress=100;return true;
 }
 bool feedback(uint32_t token,unsigned value){
  if(token!=goal||state!=Active||value<progress||value>99)return false;
  progress=value;return true;
 }
 bool access(const Profile &p,unsigned request)const{return state==Active&&p.access(index,request);}
};
struct Monitor {
 Job current;
 uint32_t serial=0;
 void update(int i,const Profile &p,Trigger via,bool interrupted){
  if(current.live()&&!p.supports(current.index))current.step(current.goal,Cancelled);
  if(current.live()&&interrupted){current.step(current.goal,Paused);return;}
  if(current.live()&&i!=current.index)current.step(current.goal,Ended);
  if(i<0||interrupted)return;
  if(!current.live()){if(!++serial)++serial;current.start(unsigned(i),p,via,serial);}
  else if(current.state==Paused)current.step(current.goal,Active);
 }
};
}
