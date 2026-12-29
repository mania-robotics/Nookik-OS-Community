// SPDX-License-Identifier: MPL-2.0
#include "DiaryUI53.h"
namespace Bond52 {
Relation52::Story story;
bool loaded=false,saved=false,error=false,opened=false,confirm=false;
using RhythmUI::tr;
void load(){
 if(loaded||!storageOK)return;
 loaded=true;
 if(!prefs.isKey("bond52"))return;
 Relation52::Story tmp;
 if(prefs.getBytesLength("bond52")==sizeof tmp&&prefs.getBytes("bond52",&tmp,sizeof tmp)==sizeof tmp&&tmp.valid()){
  saved=true;story=tmp;
 }else error=true;
}
bool save(){
 load();
 error=!storageOK||prefs.putBytes("bond52",&story,sizeof story)!=sizeof story;
 if(!error)saved=true;
 return !error;
}
bool forget(){
 if(!storageOK||(prefs.isKey("bond52")&&!prefs.remove("bond52"))){error=true;return false;}
 story=Relation52::Story{};saved=error=false;loaded=true;return true;
}
const char* welcome(const char* fallback){
 load();
 switch(story.level()){
  case 1:return tr("Schön, dich zu sehen!","Good to see you!");
  case 2:return tr("Unsere Runde?","Our daily game?");
  case 3:return tr("Unser Lieblingsspiel?","Our favourite?");
  case 4:return story.days%2?tr("Mein Dreamteam!","My dream team!"):tr("Wir zwei!","The two of us!");
  default:return fallback;
 }
}
void mark(int k){
 if(!LocalBehavior::present)return;
 load();auto date=RhythmUI::calendar().day;int before=story.level();
 Evo75::mark(date,k);
 if(story.add(date,k)&&saved)save();
 DiaryUI53::mark(date,k,story.level()>before?story.level():0);
}
const char* name(){
 switch(story.level()){
 case 1:return tr("Vertraut","Familiar");
 case 2:return tr("Freund","Friend");
 case 3:return tr("Enger Freund","Close friend");
 case 4:return tr("Weggefährte","Companion");
 default:return tr("Neu","New");
 }
}
int ritual(){return story.ritual(RhythmUI::calendar().day,Duo::history47.favourite());}
void draw(){
 if(DiaryUI53::opened){DiaryUI53::draw();return;}
 load();
 if(confirm){
  title(tr("Vergessen?","Forget?"));
  label(tr("Nur unsere Beziehung löschen","Clear relationship only"),233,170,20);
  button(13,tr("Ja, löschen","Yes, clear"),233,245,268,50,true);
  button(1,tr("Abbrechen","Cancel"),233,338,230,44);return;
 }
 title(name());
 int n=story.level(),k=ritual();
 label(String(story.days)+(story.days==1?tr(" Tag · "," day · "):tr(" Tage · "," days · "))+story.moments+(story.moments==1?tr(" Moment"," moment"):tr(" Momente"," moments")),233,121,20,mint);
 if(n<4)label(String(tr("Ziel: ","Goal: "))+story.goalDays(n)+tr(" Tage / "," days / ")+story.goalMoments(n)+tr(" Momente"," moments"),233,158,20);
 else label(tr("Schön, dass es uns gibt!","Glad we're a team!"),233,158,20);
 if(k>=0)button(14,String(tr("Heute: ","Today: "))+RhythmUI::name(k),233,207,306,44,true);
 else label(!RhythmUI::calendar().day?tr("Uhr stellen","Set clock"):n>=2?tr("Alles gespielt!","All played!"):n==1?tr("Schön, dich zu sehen!","Good to see you!"):tr("Gemeinsam spielen","Play together"),233,207,20);
 label(error?tr("Speicherfehler","Storage error"):saved?tr("Lokal gespeichert","Saved locally"):tr("Bis zum Neustart","Until restart"),233,251,20,mint);
 if(!saved)button(11,tr("Speichern","Save"),155,301,145,44,true);
 button(12,tr("Vergessen","Forget"),saved?233:311,301,150,44);
 button(1,tr("Zurück","Back"),158,368,122,44);button(15,tr("Tagebuch","Diary"),303,368,149,44,true);
}
void act(int id){
 if(DiaryUI53::opened){DiaryUI53::act(id);return;}
 if(id==15&&!confirm){DiaryUI53::opened=true;DiaryUI53::pos=DiaryUI53::ask=0;return;}
 if(id==1){if(confirm)confirm=false;else opened=false;return;}
 if(confirm){if(id==13){forget();confirm=false;}return;}
 if(id==11)save();
 if(id==12)confirm=true;
 if(id==14){
  int k=ritual();if(k<0)return;
  opened=false;Duo::home47();page=47;Duo::act(2+k);
 }
}
}
