// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Settings52.h"
// Called after the paired-device check, on the display thread.
int randomSettings38(const char* args,char* out){
 if(!storageOK)return 409;
 if(!strncmp(args,"launch61",8)){
   if((args[8]!='0'&&args[8]!='1'&&args[8]!='3')||args[9])return 400;
   if(!Profiles61::current.id||page||Net::ota||speech.load()>=0||UI::nightNow52()||
      !LocalBehavior::present||LocalBehavior::emotion.energy<=8||SocialMood::visible||
      Family33::playing.load()||NoticeVoice::active.load())return 409;
   UI::activity=millis();page=19;repaint=true;
   UI::action(args[8]=='0'?72:args[8]=='1'?187:74);
   snprintf(out,400,"{\"opened\":true}");return 200;
 }
 if(!strncmp(args,"profile61",9))return Profiles61::api(args+9,out);
 if(!strncmp(args,"hobby",5)){
  if(Net::ota)return 409;
  return Life58::api(args+5,out);
 }
 if(!strncmp(args,"env56",5)){
  if(Net::ota)return 409;
  return Env56::api(args+5,out);
 }
 if(!strncmp(args,"init54",6)){
   namespace I=UI::InitiativeUI54;
   if(Net::ota||!I::load())return 409;
   auto s=I::state;
   const char *p=args+6;
   if(*p){
    if(page)return 409;
    unsigned a,b,c,d,e,f;
    if(!SkillPack::number(p,a,2,'/')||!SkillPack::number(p,b,1,'/')||
       !SkillPack::number(p,c,1,'/')||!SkillPack::number(p,d,3,'/')||
       !SkillPack::number(p,e,4,'/')||!SkillPack::number(p,f,4,0)||d>100)return 400;
    s.flags=a;s.pace=b;s.limit=c;s.volume=d;s.from=e;s.to=f;
    if(!s.valid())return 400;
    if(!I::save(s))return 409;
    if(I::kind){I::kind=0;screen.fillScreen(0);}
    UI::Duo::pending=false;
   }
   snprintf(out,400,"{\"init54\":[%d,%d,%d,%d,%d,%d]}",s.flags,s.pace,s.limit,s.volume,s.from,s.to);
   return 200;
 }
 if(!strncmp(args,"diary",5)){
   namespace D=UI::DiaryUI53;
   if(Net::ota)return 409;
   D::load();
   const char *p=args+5;
   if(!*p)return 400;
   char op=*p++;unsigned i=0,date=0;
   auto &b=D::book;
   if(op=='m'&&!*p)i=D::recall();
   else if(op=='r'){
    if(!SkillPack::number(p,i,2,0)||i>=60)return 400;
   }else{
    if(page)return 409;
    if(op=='s'||op=='d'){
     if(strlen(p)!=8||!SkillPack::number(p,date,8,0))return 400;
     while(i<b.count&&b.days[i].date!=date)i++;
    }else if(*p||(op!='a'&&op!='x'))return 400;
    if(!D::change(op,date))return 409;
   }
   if(i>=b.count)i=b.count?b.count-1:0;
   auto d=b.days[i];
   snprintf(out,400,"{\"diary\":[%d,%d,%u,%d,%u,%d,%d,%d]}",D::error?2:int(D::on),b.count,i,b.stars(),unsigned(d.date),d.mask,d.level,d.star);
   return 200;
 }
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
 if(!strncmp(args,"body",4)){
   if(args[4]<'1'||args[4]>'9'||args[5])return 400;
   uint32_t now=millis();
   // Only dismiss passive displays. Never discard work or interrupt a call.
   bool quiz=page==18&&UI::Play::automatic;
   bool news=page==34&&UI::News35::passive;
   bool extra=page==23&&MiniSkills::passive;
   const char* reason=nullptr;
   if(UI::nightNow52())reason="night";
   else if(!LocalBehavior::present)reason="away";
   else if(LocalBehavior::care.quiet)reason="quiet";
   else if(!life51)reason="motion";
   else if(LocalBehavior::emotion.energy<=8)reason="energy";
   else if(page&&page!=12&&page!=13&&!quiz&&!news&&!extra)reason="menu";
   else if(Net::ota||speech.load()>=0||greetingPending||UI::InitiativeUI54::kind||
      Life58::active>=0||face.mind.previewing(now)||face.body.showing(now)||
      SocialMood::visible||NoticeVoice::active.load()||Family33::playing.load()||
      LocalBehavior::showing(now)||DeviceTalk::current(now)>=0)reason="busy";
   if(reason){snprintf(out,400,"{\"blocked\":\"%s\"}",reason);return 200;}
   if(quiz)UI::Play::close(false);
   if(news)UI::News35::passive=false;
   if(extra)MiniSkills::passive=false;
   if(page){page=0;screen.fillScreen(0);}
   UI::activity=now;
   face.body.play(args[4]-'0',now,true);
   snprintf(out,400,"{\"duration\":%u}",unsigned(Body59::duration(face.body.kind)));return 200;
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
