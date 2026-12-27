// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "SkillPack.h"
#include "Games22.h"
#include <math.h>
#include "SkillRuntime.h"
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
  if(storageOK&&prefs.isKey("mini20"))prefs.remove("mini20");
}
void restore(){
  SkillPack next;
  if(storageOK&&next.parse(prefs.getString("mini20","").c_str()))pack=next;
}
void receive(const String &data){
  SkillPack next;
  if(!next.parse(data.c_str())||data.length()!=strlen(data.c_str())||next.rev<pack.rev){failed=true;return;}
  synced=millis();
  if(next.rev==pack.rev&&next.mask==pack.mask&&prefs.getString("mini20","")==data){failed=false;return;}
  if(!storageOK||prefs.putString("mini20",data)!=data.length()||prefs.getString("mini20","")!=data){
    failed=true;return;
  }
  announce=(announce|(next.mask&~pack.mask))&next.mask;
  if((pack.mask&next.mask&8)&&(next.minutes!=pack.minutes||strcmp(pack.text[0],next.text[0])))announce|=8;
  if((pack.mask&next.mask&4)&&(pack.count!=next.count||strcmp(pack.text[1],next.text[1])))announce|=4;
  rotate&=next.mask;section22=0;
  failed=false;pack=next;reset();due=millis()+1000;
  if(page==22||page==23){page=22;repaint=true;}
}
}
