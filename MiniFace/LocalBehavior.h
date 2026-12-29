// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Behavior.h"
#include "Persona74.h"
#include "EmotionStorage.h"
#include <time.h>
#include "Moments.h"
#include "Companion30.h"
// Called only on the main loop, never from network callbacks.
namespace LocalBehavior {
  Behavior::Profile profile;
  auto& emotion=os4.emotion;
  auto& updated=os4.updated;
  bool enabled=false,present=true,active=false;
  uint32_t until=0;
  Face expression;
  Moments::Book book;
  bool memory=false,failed=false;
  int second=0;
  size_t used(){return offsetof(Moments::Book,items)+book.count*sizeof(Moments::Item);}
  void loadBook(){
    memset(&book,0,sizeof(book)); memory=false;
    if(!storageOK||!prefs.isKey("moments14"))return;
    size_t len=prefs.getBytesLength("moments14");
    if(len<used()||len>sizeof(book)||prefs.getBytes("moments14",&book,len)!=len||book.count>48||len!=used()){

      memset(&book,0,sizeof(book));failed=true;return;
    }
    memory=true;
    present=!book.away;
  }
  bool save(){
    failed=prefs.putBytes("moments14",&book,used())!=used();
    if(failed){loadBook();return false;}
    memory=true;return true;
  }
  constexpr const char *stateKey="feelings1";
  auto& persisted=os4.persisted;
  bool stateError=false;
  uint32_t retryAt=0;
  void persistFeelings(){
    stateError=!os4.checkpoint();
    if(stateError)retryAt=millis()+30000u;
  }
  C30::State care;
  bool careError=false;
  void saveCare(){
    careError=!storageOK||prefs.putBytes("care30",&care,sizeof(care))!=sizeof(care);
  }
  void restore(){
    if(storageOK&&prefs.getBytesLength("care30")==sizeof(care)){
      prefs.getBytes("care30",&care,sizeof(care));
      if(care.profile>2)care=C30::State{};
    }
    stateError=!os4.begin();
    loadBook();
    enabled=storageOK && profile.parse(prefs.getString("behavior13","").c_str());
  }
  bool configure(const char *code){
    Behavior::Profile next;
    if(!storageOK)return false;
    if(*code){
      if(!next.parse(code)||prefs.putString("behavior13",code)!=23)return false;
    }else if(prefs.isKey("behavior13")&&!prefs.remove("behavior13"))return false;
    emotion=Emotion::State{};updated=millis();persistFeelings();
    profile=next;enabled=*code!=0;active=false;present=!book.away;
    return true;
  }
  void play(int pose,int ms,int next=0){
    uint32_t now=millis();
    expression.cycle=false;expression.select(pose,now);
    active=true;until=now+ms;second=next;
  }
  // Only checkpoint changed values after a five-minute step.
  void readFeelings(int (&v)[6]){
    if(os4.advance(present,profile.trait()))persistFeelings();
    v[0]=emotion.joy;v[1]=emotion.energy;v[2]=emotion.curiosity;
    v[3]=emotion.bond;v[4]=emotion.sociability;v[5]=emotion.attention;
  }
  void tickFeelings(uint32_t now){
    if(now-updated>=300000u){int values[6];readFeelings(values);}
    else if(stateError && int32_t(now-retryAt)>=0)persistFeelings();
  }
  void affect(int event){
    int values[6];readFeelings(values);
    if(!present)return;
    auto before74=emotion;
    os4.input(event,present,profile.trait());
    Persona74::cue=Persona74::current.apply(event,before74,emotion);
    auto old=care;care.mark(event);
    if(old.album!=care.album||old.cause!=care.cause)saveCare();
    if(event==9||event==10||event==15||event==5)persistFeelings();
    // Checkpoint with the next regular write, never store source or message.
  }
  bool signalLocal(int event){
    if(!enabled&&!memory)return false;
    time_t epoch=time(nullptr);
    tm local{};
    int hour=epoch>1704067200&&localtime_r(&epoch,&local)?local.tm_hour:-1;
    if(memory&&hour<0)return false;
    bool back=event==Behavior::Return||event==Behavior::Touch;
    bool here=back||(event!=Behavior::Away&&present);
    auto r=Behavior::decide(profile,event,0,hour,here,false);
    uint32_t ticks=(millis()-updated)/300000u;
    auto nextState=emotion;
    nextState.evolve(Behavior::Inspect,ticks,hour,present,profile.trait());
    auto before74=nextState;
    nextState.evolve(event,0,hour,here,profile.trait());
    int cue74=here?Persona74::current.apply(event,before74,nextState):-1;
    r.pose=nextState.pose(event,r.pose,hour,here);
    int intro=book.reunion(event,epoch,hour);
    if(intro){
      if(nextState.joy<78)nextState.joy=78;
      r.pose=nextState.expression(here);
    }
    if(memory&&(!book.add(event,r.pose,epoch)||!save()))return false;
    Persona74::cue=cue74;emotion=nextState;updated+=ticks*300000u;persistFeelings();
    present=here;
    if(intro)play(intro,1650,r.pose);else play(r.pose,r.ms);
    return true;
  }
  bool showing(uint32_t now){
    if(active && int32_t(now-until)>=0){
      if(second)play(second,2800);else active=false;
    }
    return active;
  }
  bool draw(uint32_t now){
    if(!showing(now))return false;
    expression.turns=face.turns;
    expression.buf=face.buf;
    expression.frame(now);
    return true;
  }
}
