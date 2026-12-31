// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Voice85.h"
#include "Nss.h"
#include "Calibration87.h"
namespace Control85 {
Voice85::Engine* engine=nullptr;
Voice87::Calibration cal87;
Voice87::Stats stats87;
bool active=false,nap=false;
uint32_t ping=0,napAt=0,clockAt=0;
bool showTime=false;
int result=-1;
Voice88::Pending pending88;
unsigned toast88=0;
bool ask89=false,speak89=false;
inline unsigned skills89(){
#ifdef ARDUINO
 return (MiniSkills::pack.mask&511u)|512u;
#else
 return 0;
#endif
}
inline unsigned extra89(){
 unsigned val=0;
 if(engine)for(int i=9;i<19;i++)val|=unsigned(engine->ref[i].count)<<((i-9)*2);
 return val;
}
inline bool persist88(Voice88::Learning);
inline int correction89(unsigned nonce,int target){
 if(!engine||ask89||!pending88.accepts(nonce,millis())||target<1||target>17||
    target==int(pending88.id)||(target>=9&&!(skills89()&(1u<<(target-9)))))return 409;
 auto next=engine->learning;
 next.vote(pending88.id,false);
 if(engine->ref[target].count)next.vote(target,true);
 if(!persist88(next))return 409;
 pending88.id=0;return 200;
}
inline bool persist88(Voice88::Learning next){
 if(!memcmp(&next,&engine->learning,sizeof next))return true;
 if(prefs.putBytes("adapt88",&next,sizeof next)!=sizeof next)return false;
 engine->learning=next;return true;
}
inline bool rate88(unsigned nonce,bool positive){
 if(!engine||ask89||!pending88.accepts(nonce,millis()))return false;
 auto next=engine->learning;
 next.vote(pending88.id,positive);
 if(!persist88(next))return false;
 pending88.id=0;return true;
}
inline void key86(int i,char* key){snprintf(key,12,"voice86%d",i);}
inline bool load86(){
 if(!storageOK)return false;
 if(engine)return true;
 engine=new(std::nothrow) Voice85::Engine{};
 if(!engine)return false;
 auto &learn=engine->learning;
 speak89=prefs.getUChar("say89",0)==1;
 if(prefs.isKey("adapt88")){
  auto len=prefs.getBytesLength("adapt88");
  if((len!=9&&len!=sizeof learn)||prefs.getBytes("adapt88",&learn,len)!=len||!learn.valid())learn={};
 }
 engine->sensitivity=prefs.getUChar("sense86",1);
 if(engine->sensitivity>2)engine->sensitivity=1;
 for(int i=0;i<19;i++){
  char k[12];key86(i,k);
  auto &b=engine->ref[i];
  if(prefs.isKey(k)&&prefs.getBytesLength(k)==sizeof b&&prefs.getBytes(k,&b,sizeof b)==sizeof b&&b.valid()&&b.count)engine->mask|=1u<<i;
  else b={};
 }
 return true;
}
inline bool save86(){
 int i=engine->target;
 char k[12];key86(i,k);
 auto &b=engine->ref[i];
 if((prefs.isKey(k)||prefs.freeEntries()>=46)&&prefs.putBytes(k,&b,sizeof b)==sizeof b)return true;
 delete engine;engine=nullptr;load86();return false;
}
inline bool erase86(int id){
 pending88.id=0;
 if(engine){
  auto next=engine->learning;
  if(id<0)next={};else if(id<=17)next.delta[id]=0;
  if(!persist88(next))return false;
 }
 bool ok=true;
 for(int i=0;i<19;i++)if(id<0||id==i){
  char k[12];key86(i,k);
  if(prefs.isKey(k)&&!prefs.remove(k))ok=false;
 }
 if(engine){engine->clear();delete engine;engine=nullptr;}
 return load86()&&ok;
}
inline unsigned counts86(){
 unsigned val=0;
 if(engine)for(int i=0;i<9;i++)val|=unsigned(engine->ref[i].count)<<(i*2);
 return val;
}
void cancel(){active=false;if(engine)engine->reset(-1);}
void run(int id){
 if(Net::ota||UI::nightNow52()||page||id<1||id>18||(id>=9&&!(skills89()&(1u<<(id-9))))||(nap&&id!=6)){result=-3;return;}
 UI::activity=millis();showTime=false;
#ifdef ARDUINO
#ifdef NK_SAFE98
 if(id==18){
  ask89=false;toast88=0;pending88.id=0;
  if(UI::Help98::voice)UI::Help98::open(1);else result=-3;
  return;
 }
#endif
 if(id>=9&&id<18){
  const nss::Profile templates{nss::m02Caps,0,uint16_t(skills89())};
  if(!templates.allows(7+id-9,nss::Voice)){result=-3;return;}
 }
 if(id>=9){page=22;UI::Store20::act(100+id-9);if(page!=23){page=0;result=-3;return;}}
#endif
 switch(id){
 case 1:showTime=true;clockAt=millis();break;
 case 2:UI::Play::open(0);break;
 case 3:page=34;UI::News35::open();break;
 case 4:page=17;break;
 case 5:nap=true;napAt=UI::activity;break;
 case 6:nap=false;break;
 case 7:case 8:{
  int v=int(volumePct.load())+(id==7?-10:10);
  volumePct=v<0?0:v>100?100:v;break;
 }
 }
 ask89=false;pending88.offer(id,millis());toast88=id;
#ifdef ARDUINO
 if(speak89&&id!=5&&speaker&&volumePct.load()&&speech.load()<0&&!greetingPending&&!NoticeVoice::active&&!Family33::playing.load()){
  stopVoice=false;audioError=false;clip31=89;speech=0;xTaskNotifyGive(speaker);
 }
#endif
 repaint=true;screen.fillScreen(0);
}
}
