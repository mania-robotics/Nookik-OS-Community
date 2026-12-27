// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "SkillPack.h"
#include "Games22.h"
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
void clear(){
  section22=announce=rotate=synced=0;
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
