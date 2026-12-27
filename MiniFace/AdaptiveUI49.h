// SPDX-License-Identifier: MPL-2.0
namespace RhythmUI {
using Adaptive49::slot;
Adaptive49::Rhythm data;
bool loaded=false,saved=false,error=false,settings=false,confirm=false;
uint32_t lastLearn=0;
int lastSkill=-1;
const char* tr(const char* de,const char* en){return englishVoice?en:de;}
struct Calendar{int h;uint32_t day;};
Calendar calendar(){
 time_t ts=time(nullptr);tm t{};
 if(ts<1704067200||!localtime_r(&ts,&t))return {-1,0};
 return {t.tm_hour,uint32_t((1900+t.tm_year)*10000+100*(1+t.tm_mon)+t.tm_mday)};
}
void load(){
 if(loaded||!storageOK)return;
 loaded=true;
 if(prefs.isKey("daily49")){
  Adaptive49::Rhythm r;
  if(prefs.getBytesLength("daily49")==sizeof r&&prefs.getBytes("daily49",&r,sizeof r)==sizeof r&&r.valid()){
   saved=true;data=r;
  }else error=true;
 }
}
void save(){
 error=!storageOK||prefs.putBytes("daily49",&data,sizeof data)!=sizeof data;
 if(!error)saved=true;
}
void learn(int id){
 load();auto c=calendar();uint32_t now=millis();
 if(!LocalBehavior::present||(lastSkill==id&&now-lastLearn<30000u))return;
 if(data.learn(c.h,c.day,id)){lastLearn=now;lastSkill=id;if(saved)save();}
}
bool allow(){
 load();auto c=calendar();return data.allow(c.h,c.day);
}
const char* period(int i){
 switch(i){
 case 0:return tr("Morgen","Morning");case 1:return tr("Mittag","Midday");
 case 2:return tr("Nachmittag","Afternoon");case 3:return tr("Abend","Evening");
 default:return tr("Offen","Open");
 }
}
const char* name(int id){
 switch(id){
 case 0:return tr("Dein Zug","Your turn");case 1:return tr("Teamquiz","Team quiz");
 case 2:return tr("Grußkarte","Shared card");case 3:return tr("Uhr","Clock");case 4:return tr("Quiz","Quiz");
 default:return tr("Pause","Rest");
 }
}
int choice(Calendar c){
 if(!LocalBehavior::present||LocalBehavior::emotion.energy<=22||LocalBehavior::care.quiet||data.paused(c.h,c.day))return -1;
 return data.suggest(c.h);
}
void draw(){
 load();auto c=calendar();int i=slot(c.h);
 if(confirm){
  title(tr("Vergessen?","Forget?"));
  label(tr("Nur Tagesrhythmus löschen","Reset daily rhythm only"),233,166);
  button(7,tr("Ja, löschen","Yes, reset"),233,245,268,50,true);
  button(1,tr("Abbrechen","Cancel"),233,347,214,44);return;
 }
 if(settings){
  title(tr("Mein Rhythmus","My rhythm"));
  label(error?tr("Speicherfehler","Storage error"):saved?tr("Lokal gespeichert","Saved locally"):tr("Bis zum Neustart","Until restart"),233,130,20,mint);
  button(4,data.frequency==0?tr("Impulse: aus","Prompts: off"):data.frequency==1?tr("Impulse: selten","Prompts: fewer"):tr("Impulse: normal","Prompts: normal"),233,181,292,46);
  if(!saved)button(5,tr("Lokal speichern","Save locally"),233,238,276,46,true);
  button(6,tr("Vergessen","Forget"),233,299,246,46);
  back(378);return;
 }
 title(!c.day?tr("Uhr stellen","Set clock"):data.special(c.day)?tr("Jubiläum!","Milestone!"):i==0?tr("Guten Morgen","Good morning"):i==3?tr("Guten Abend","Good evening"):i<0?tr("Gute Nacht","Good night"):tr("Mein Rhythmus","My rhythm"));
 int pick=choice(c);
 label(data.special(c.day)?String(data.days)+tr(" gemeinsame Tage"," days together"):String(tr("Lieblingszeit: ","Best time: "))+period(data.peak()),233,133,20,mint);
 if(pick>=0)button(2,String(tr("Jetzt: ","Now: "))+name(pick),233,191,295,54,true);
 else label(tr("Zeit für Ruhe","Time to rest"),233,191,28);
 if(i>=0)button(3,data.paused(c.h,c.day)?tr("Pause aufheben","Resume"):tr("Jetzt Ruhe","Quiet now"),233,252,268,46);
 button(8,tr("Anpassen","Options"),151,312,146,46);
 button(10,tr("Wir zwei","Our bond"),314,312,152,46,true);
 back(382);
}
}
