// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Robotics64.h"
namespace Companion {
Robotics64::Session robot64;
void expire64(){
 if(!robot64.live(millis())||!token[0]||Profiles61::current.paused()||Profiles61::current.id==1||Net::ota||!Net::online)
  robot64.clear();
}
int owner64(const char* op,char* out){
 expire64();
 if(!strcmp(op,"stop"))robot64.clear();
 else if(!strncmp(op,"open",4)&&op[4]>='0'&&op[4]<='7'&&!op[5]){
  if(Profiles61::current.paused()||Profiles61::current.id==1)return 409;
  robot64.clear();
  robot64.grants=op[4]-'0';
  robot64.start=millis();
  for(int i=0;i<4;i++)snprintf(robot64.key+i*8,9,"%08lx",(unsigned long)esp_random());
  snprintf(out,400,"{\"session\":\"%s\",\"seconds\":900}",robot64.key);
  return 200;
 }else if(strcmp(op,"status"))return 400;
 unsigned left=robot64.key[0]?(Robotics64::ttl-(millis()-robot64.start)+999)/1000:0;
 snprintf(out,400,"{\"seconds\":%u,\"grants\":%u}",left,robot64.grants);
 return 200;
}
int request64(const char* op,const char* auth,char* out){
 expire64();
 uint32_t now=millis();
 if(!robot64.allows(auth,now))return 401;
 if(!strcmp(op,"capabilities")){
  snprintf(out,400,"{\"api\":\"1.0\",\"target\":\"m02\",\"grants\":%u,\"motors\":false,\"socialAccess\":false}",robot64.grants);
 }else if(!strcmp(op,"state")){
  snprintf(out,400,"{\"api\":\"1.0\",\"mode\":\"%s\",\"motion\":%u}",
   page?"menu":displayCycle.enabled?"random":ClockFace::enabled?"clock":"face",unsigned(life51));
 }else if(!strcmp(op,"emotions")){
  if(!(robot64.grants&Robotics64::Feelings))return 401;
  int v[6];LocalBehavior::readFeelings(v);
  snprintf(out,400,"{\"emotions\":[%d,%d,%d,%d,%d,%d]}",v[0],v[1],v[2],v[3],v[4],v[5]);
 }else if(!strcmp(op,"personality")){
  if(!(robot64.grants&Robotics64::Traits))return 401;
  const auto v=Personality63::values();
  snprintf(out,400,"{\"personality\":[%d,%d,%d,%d,%d,%d,%d,%d]}",v[0],v[1],v[2],v[3],v[4],v[5],v[6],v[7]);
 }else if(!strncmp(op,"event:",6)){
  int k=Robotics64::cue(op+6);
  if(!k)return 400;
  if(!(robot64.grants&Robotics64::Events))return 401;
  bool safe=!page&&!displayCycle.enabled&&!ClockFace::enabled&&life51&&LocalBehavior::present&&
   !LocalBehavior::care.quiet&&!UI::nightNow52()&&LocalBehavior::emotion.energy>8&&
   speech.load()<0&&!greetingPending&&!face.body.kind&&!face.mind.previewing(now)&&
   !SocialMood::visible&&!NoticeVoice::active.load()&&!Family33::playing.load()&&
   !UI::InitiativeUI54::kind&&Life58::active<0&&!LocalBehavior::showing(now)&&DeviceTalk::current(now)<0;
  if(!robot64.accept(now,safe))return 409;
  face.body.play(Body59::reaction(k,life51),now,true);
  strcpy(out,"{\"accepted\":true}");
 }else return 400;
 return 200;
}
}
