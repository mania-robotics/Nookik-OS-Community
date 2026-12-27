// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Settings52.h"
// Called after the paired-device check, on the display thread.
int randomSettings38(const char* args,char* out){
 if(!storageOK)return 409;
 if(!strncmp(args,"night",5)){
   const char *p=args+5;
   if(*p){
     unsigned from,to,on;
     if(!SkillPack::number(p,from,4,'/')||!SkillPack::number(p,to,4,'/')||
        !SkillPack::number(p,on,1,0)||on>1)return 400;
     Night52::Schedule n;n.from=from;n.to=to;n.enabled=on;
     if(!n.valid())return 400;
     if(Net::ota||page==31||!UI::storeNight52(n))return 409;
   }
   auto &n=UI::night52;
   snprintf(out,400,"{\"night\":[%d,%d,%d]}",n.from,n.to,int(n.enabled));
   return 200;
 }
 if(!strncmp(args,"bond",4)){
   namespace B=UI::Bond52;
   if(Net::ota)return 409;
   B::load();
   if(args[4]){
     if(page)return 409;
     if(!strcmp(args,"bond-save")){if(!B::save())return 409;}
     else if(!strcmp(args,"bond-clear")){if(!B::forget())return 409;}
     else return 400;
   }
   auto &s=B::story;int n=s.level();
   snprintf(out,400,"{\"bond\":[%d,%d,%d,%d,%d,%d,%d,%d]}",n,int(s.days),int(s.moments),
     s.goalDays(n),s.goalMoments(n),int(B::saved),B::ritual(),int(B::error));
   return 200;
 }
 if(!strcmp(args,"demo")){
   if(page||Net::ota||speech.load()>=0||greetingPending||!LocalBehavior::present||
      LocalBehavior::emotion.energy<=8||Family33::playing.load()||NoticeVoice::active.load()||
      LocalBehavior::showing(millis())||DeviceTalk::current(millis())>=0)return 409;
   face.mind.preview(millis());
   snprintf(out,400,"{\"duration\":14250}");
   return 200;
 }
 if(!strncmp(args,"cfg",3))return settings52(args+3,out);
 if(!strncmp(args,"life",4)){
   if(args[4]){
     if(args[5]||args[4]<'0'||args[4]>'2')return 400;
     uint8_t level=args[4]-'0';
     if(Net::ota||(level!=life51&&!prefs.putUChar("life51",level)))return 409;
     life51=level;
   }
   snprintf(out,400,"{\"life\":%u}",unsigned(life51));
   return 200;
 }
 const auto& pack=MiniSkills::pack;
 auto revision=[&](){
   char r[70];
   snprintf(r,sizeof r,"%u-%u-%u-%u-%u-%u",pack.rev,pack.mask,unsigned(displayCycle.mask),MiniSkills::rotate,unsigned(displayCycle.seconds),unsigned(displayCycle.enabled));
   return String(r);
 };
 if(strcmp(args,"state")){
   const char* p=args;
   unsigned mask,extra,seconds,enabled;
   if(!SkillPack::number(p,mask,2,'/')||!SkillPack::number(p,extra,3,'/')||
      !SkillPack::number(p,seconds,3,'/')||!SkillPack::number(p,enabled,1,'/')||
      !(mask&1)||mask>63||extra>511||seconds<5||seconds>120||seconds%5||enabled>1)return 400;
   if(revision()!=p||(extra&~pack.mask)||Net::ota)return 409;
   if(page&&!(page==18&&UI::Play::automatic)&&!(page==23&&MiniSkills::passive)&&!(page==34&&UI::News35::passive))return 409;
   if((mask!=displayCycle.mask&&!prefs.putUChar("skillMask",mask))||
      (extra!=MiniSkills::rotate&&!prefs.putUShort("rotation22",extra))||
      (seconds!=displayCycle.seconds&&!prefs.putUChar("skillSecs",seconds))||
      (enabled!=displayCycle.enabled&&!prefs.putBool("random",enabled)))return 409;
   if(page==18)UI::Play::close(false);
   if(page==23||page==34){MiniSkills::passive=false;UI::News35::passive=false;page=0;screen.fillScreen(0);}
   MiniSkills::rotate=extra;
   displayCycle.configure(mask,seconds);
   displayCycle.enabled=enabled;
 }
 String timer=(pack.mask&8)?String(pack.text[0]):String("");
 timer.replace("\\","\\\\");timer.replace("\"","\\\"");
 snprintf(out,400,"{\"mask\":%u,\"extra\":%u,\"installed\":%u,\"seconds\":%u,\"enabled\":%u,\"timer\":\"%s\",\"rev\":\"%s\"}",
 unsigned(displayCycle.mask),MiniSkills::rotate,pack.mask,unsigned(displayCycle.seconds),unsigned(displayCycle.enabled),timer.c_str(),revision().c_str());
 return 200;
}
