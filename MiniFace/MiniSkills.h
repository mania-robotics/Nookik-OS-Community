// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "SkillPack.h"
#include "Games22.h"
#include "Studio111.h"
#include <math.h>
#include "SkillRuntime.h"
#include "SkillStore.h"
namespace MiniSkills {
SkillPack pack;
Games22 game;
unsigned section22=0;
unsigned announce=0,question=0,score=0,rotate=0;
bool passive=false,rolling=false;
uint32_t synced=0;

uint32_t due=0,started=0,duration=0;
int selected=-1,answer=-1;
bool failed=false,running=false;
void reset(){rolling=false;passive=false;question=score=0;selected=-1;answer=-1;running=false;duration=0;}
struct Resume111 {
 Games22 board;
 unsigned question,score,remaining,age;
 int answer;
};
bool local111=false;
inline unsigned binding111(){
 // Include wire fields only. Padding differs between boot and live delivery.
 uint32_t h=2166136261u;
 auto mix=[&](uint32_t v){h=(h^v)*16777619u;};
 mix(local111);mix(selected+1);mix(pack.rev);mix(pack.mask);mix(pack.minutes);mix(pack.correct);mix(pack.count);
 mix(studio111::stamp(pack.text,sizeof pack.text));mix(studio111::stamp(pack.wheel,sizeof pack.wheel));
 for(const auto &q:pack.extra){mix(studio111::stamp(q.line,sizeof q.line));mix(q.answer);}
 return h;
}
void save111(){
 if(!storageOK||passive||selected<0||selected>8)return;
 char key[14];snprintf(key,sizeof key,local111?"slot111_%d":"game111_%d",selected);
 studio111::Record<Resume111> record{};
 auto now=millis();
 record.state={game,question,score,running?SkillRuntime::remaining(duration,now-started):duration,now-game.at,answer};
 record.seal(binding111());
 if(prefs.putBytes(key,&record,sizeof record)!=sizeof record)failed=true;
}
bool resume111(){
 if(!storageOK||selected<0||selected>8)return false;
 char key[14];snprintf(key,sizeof key,local111?"slot111_%d":"game111_%d",selected);
 studio111::Record<Resume111> record{};
 if(prefs.getBytesLength(key)!=sizeof record||prefs.getBytes(key,&record,sizeof record)!=sizeof record||!record.accepts(binding111()))return false;
 const auto &r=record.state;
 if(r.question>=pack.count||r.score>pack.count||((selected==3||selected==0)&&r.remaining>(selected==3?pack.minutes:25u)*60000u)||r.answer< -1||r.answer>6||(selected==2&&r.answer>2)||(selected>=4&&r.board.kind!=unsigned(selected)))return false;
 game=r.board;game.at=millis()-r.age;question=r.question;score=r.score;duration=r.remaining;answer=r.answer;
 running=false;rolling=false;
 return true;
}

void clear(){
  if(storageOK)for(int i=0;i<9;i++){char k[14];snprintf(k,sizeof k,"game111_%d",i);if(prefs.isKey(k))prefs.remove(k);}
  local111=false;section22=announce=rotate=synced=0;
  if(storageOK&&prefs.isKey("rotation22"))prefs.remove("rotation22");pack=SkillPack{};reset();due=0;failed=false;
  if(storageOK&&prefs.isKey("skillRot"))prefs.remove("skillRot");
  if(storageOK){
    for(auto k:{"mini20","skillA45","skillB45"})if(prefs.isKey(k)&&!prefs.remove(k))failed=true;
  }
}
void restore(){
  SkillPack next;
  if(!storageOK)return;
  SkillStore::Record r{};
  if(SkillStore::latest(prefs,r)>=0){if(next.parse(r.data))pack=next;return;}
  String old=prefs.getString("mini20","");
  if(next.parse(old.c_str()))pack=next;
}
void receive(const String &data){
  SkillPack next;
  if(!next.parse(data.c_str())||data.length()!=strlen(data.c_str())||next.rev<pack.rev){failed=true;return;}
  synced=millis();
  if(!storageOK){failed=true;return;}
  SkillStore::Record r{};
  int slot=SkillStore::latest(prefs,r);
  if(next.rev==pack.rev){
    failed=slot>=0?data!=r.data:prefs.getString("mini20","")!=data;
    return;
  }
  if(prefs.isKey("mini20")){
    String legacy=prefs.getString("mini20","");
    SkillPack check;
    if(slot<0&&check.parse(legacy.c_str())&&!SkillStore::save(prefs,legacy.c_str())){failed=true;return;}
    if(!prefs.remove("mini20")){failed=true;return;}
  }
  if(!SkillStore::save(prefs,data.c_str())){failed=true;return;}
  announce=(announce|(next.mask&~pack.mask))&next.mask;
  if((pack.mask&next.mask&8)&&(next.minutes!=pack.minutes||strcmp(pack.text[0],next.text[0])))announce|=8;
  if((pack.mask&next.mask&4)&&(pack.count!=next.count||strcmp(pack.text[1],next.text[1])))announce|=4;
  rotate&=next.mask;section22=0;
  failed=false;pack=next;reset();due=millis()+1000;
  if(page==22||page==23){page=22;repaint=true;}
}
}
