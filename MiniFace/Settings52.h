// SPDX-License-Identifier: MPL-2.0
#pragma once
// Runs on display thread after device authentication. One independent setting per request.
int settings52(const char* args,char* out){
 namespace R=UI::RhythmUI;
 namespace D=UI::Duo;
 namespace F=UI::Duo::Pals;
 auto &c=LocalBehavior::care;
 auto &b=UI::plan31;
 if(!storageOK||Net::ota||!D::loaded)return 409;
 R::load();
 if(!F::ready){F::open();F::reset();}
 auto cal=R::calendar();
 int period=Adaptive49::slot(cal.h);
 if(*args){
  if(page&&!(page==18&&UI::Play::automatic)&&!(page==23&&MiniSkills::passive)&&!(page==34&&UI::News35::passive))return 409;
  unsigned id=0,v=0;
  if(!SkillPack::number(args,id,2,'/')||!SkillPack::number(args,v,4,0))return 400;
  if(id<=2){
   if(v>(id?1u:2u))return 400;
   auto prev=c;
   if(id==0)c.profile=v;
   if(id==1)c.quiet=v;
   if(id==2)c.large=v;
   LocalBehavior::saveCare();
   if(LocalBehavior::careError){c=prev;return 409;}
  }else if(id==3||id==4||(id>=10&&id<=14)){
   auto prev=b;
   if(id<10){
    if(v>1)return 400;
    if(id==3)b.mute=v;else b.contrast=v;
   }else{
    auto &s=b.slots[id-10];
    if(v>=4320)return 400;
    if(s.pending)return 409;
    if(s.minute!=int(v%1440)||s.mode!=int(v/1440)){
     s.minute=v%1440;s.mode=v/1440;s.hits=0;s.snooze=0;s.done=0;
    }
   }
   UI::store31();if(UI::failed31){b=prev;return 409;}
  }else if(id==5){
   if(v>1)return 400;
   if(!prefs.putBool("duo46",bool(v)))return 409;
   D::invitations=v;
  }else if(id==6||id==7){
   auto prev=R::data;
   if(id==6){if(v>2)return 400;R::data.frequency=v;}
   else{
    if(period<0||!cal.day||int(v/2)!=period)return 409;
    if(R::data.paused(cal.h,cal.day)!=bool(v%2))R::data.pause(cal.h,cal.day);
   }
   if(R::saved){R::save();if(R::error){R::data=prev;return 409;}}
  }else if(id>=15&&id<=17){
   if(v>1)return 400;
   if(v){
    if(id==15){R::save();if(R::error)return 409;}
    if(id==16){D::save47();if(D::issue47)return 409;D::keep47=true;}
    if(id==17){F::save();if(F::error)return 409;}
   }else{
    const char* key=id==15?"daily49":id==16?"traits47":"pals48";
    if(prefs.isKey(key)&&!prefs.remove(key))return 409;
    if(id==15){R::data=Adaptive49::Rhythm{};R::saved=R::error=false;R::lastSkill=-1;}
    if(id==16){D::history47=Evolution47::Memory{};D::keep47=D::issue47=false;}
    if(id==17){F::book=Friends48::Book{};F::saved=F::error=false;}
   }
  }else if(id==18){
   if(page||speech.load()>=0)return 409;
   if(v!=4&&v!=7&&v!=44&&v!=22&&v!=14&&v!=11)return 400;
   UI::activity=millis();repaint=true;
   if(v==14){page=1;UI::action(30);}
   else page=v;
  }else return 400;
 }
 int slots[5];
 for(int i=0;i<5;i++)slots[i]=b.slots[i].pending?-1:b.slots[i].minute+1440*b.slots[i].mode;
 snprintf(out,400,"{\"cfg\":[%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d]}",
 int(c.profile),int(c.quiet),int(c.large),int(b.mute),int(b.contrast),int(D::invitations),
 int(R::data.frequency),int(R::data.paused(cal.h,cal.day)),period,R::data.peak(),
 slots[0],slots[1],slots[2],slots[3],slots[4],int(R::saved),int(D::keep47),int(F::saved));
 return 200;
}
