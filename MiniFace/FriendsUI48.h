// SPDX-License-Identifier: MPL-2.0
// Local pass-and-play only. Included in UI::Duo.
namespace Pals {
#include "FriendshipUI57.h"
Friends48::Book book;
enum Step{Off,List,View,Pick,Pass,Reply,Gift,Ritual,Reveal,Erase,Profile57};
Step state=Off,origin=Off;
int slot=0,pick=0;
bool saved=false,error=false,ready=false;
void reset(){state=origin=Off;pick=0;}
uint32_t date(){
 time_t t=time(nullptr);return t<1704067200?0:uint32_t(t/86400);
}
void open(){
 if(!ready&&storageOK){
  ready=true;
  if(prefs.isKey("pals48")){
   Friends48::Book b{};
   if(prefs.getBytesLength("pals48")==sizeof b&&prefs.getBytes("pals48",&b,sizeof b)==sizeof b&&b.valid()){book=b;saved=true;}
   else error=true;
  }
 }
 state=List;
}
void save(){
 error=!storageOK||prefs.putBytes("pals48",&book,sizeof book)!=sizeof book;
 if(!error)saved=true;
}
const char* bond(int n){
 return n>=8?tr("Eingespielt","In sync"):n>=3?tr("Vertraut","Familiar"):n?tr("Schön, dich zu sehen","Welcome back"):tr("Hallo!","Hello!");
}
const char* event(int e){
 switch(e){
 case 1:return tr("Treffer","Match");case 2:return tr("Spiel","Game");case 3:return tr("Sonne","Sun");
 case 4:return tr("Mond","Moon");case 5:return tr("Stern","Star");case 6:return tr("Ritual","Ritual");default:return "-";
 }
}
String recent(int a,int b,int c){
 String r=event(a);if(b)r+=String(" / ")+event(b);if(c)r+=String(" / ")+event(c);return r;
}
void options(){
 for(int i=0;i<3;i++)button(201+i,event(i+3),233,177+61*i,256,50,i==0);
}
void draw(){
 auto &b=book.slots[slot];
 if(state==Profile57){
  profile57(String("Team ")+String(slot+1),b.count,100*b.last[0]+10*b.last[1]+b.last[2],date()<=b.day,true);return;
 }
 if(state==List){
  title(tr("Freunde vor Ort","Local friends"));
  label(tr("Ein Gerät für zwei","One device for two"),233,127,20,mint);
  for(int i=0;i<3;i++)button(201+i,String(tr("Team ","Team "))+String(i+1)+"  ·  "+String(book.slots[i].count),233,170+i*49,255,42);
  button(204,error?tr("Speicherfehler","Storage error"):saved?tr("Alle löschen","Clear all"):tr("Lokal speichern","Save locally"),233,329,248,43);
 }else if(state==View){
  int profile=Friendship57::profile(b.count,100*b.last[0]+10*b.last[1]+b.last[2],true);
  title(rank57(profile<0?0:profile&7));label(String("Team ")+String(slot+1)+"  ·  "+String(b.count),233,128,20,mint);
  label(recent(b.last[0],b.last[1],b.last[2]),233,166,20,white,350);
  button(205,tr("Gleiche Wahl","Same choice"),233,209,278,40,true);
  button(206,tr("Geschenk","Gift"),233,255,278,40);
  button(207,!date()?tr("Uhr stellen","Set clock"):date()<=b.day?tr("Heute erledigt","Done today"):tr("Tagesritual","Daily ritual"),233,301,258,40);
  button(217,tr("Freundschaft","Friendship"),233,347,240,40,true);
 }else if(state==Pick||state==Reply||state==Gift){
  title(state==Gift?tr("Verschenken","Give a gift"):state==Pick?tr("Deine Wahl","Your choice"):tr("Jetzt du","Your turn"));
  label(state==Gift?tr("Wähle ein Motiv","Pick a picture"):tr("Wählt ihr dasselbe?","Will you match?"),233,128);
  options();
 }else if(state==Pass||state==Ritual){
  title(tr("Weitergeben","Pass it on"));
  label(origin==Gift?tr("Ein Geschenk für dich","A gift for you"):origin==Ritual?tr("Unser Tagesgruß","Our daily hello"):tr("Spielst du mit?","Want to play?"),233,176,28);
  button(208,origin==Gift?tr("Öffnen","Open"):origin==Ritual?tr("Hallo zurück","Hello back"):tr("Mitspielen","Join in"),233,268,254,51,true);
 }else if(state==Reveal){
  title(b.last[0]==2?tr("Anders gewählt","Different picks"):event(b.last[0]));
  symbol(b.last[0]==6?2:pick);
  label(error?tr("Speicherfehler","Storage error"):b.last[0]<=2?String(tr("Erste Wahl: ","First pick: "))+event(pick+3):tr("Für dich!","For you!"),233,277,20,mint);
 }else if(state==Erase){
  title(tr("Alle löschen?","Clear all?"));label(tr("Alle drei lokalen Teams","All three local teams"),233,161);
  button(209,tr("Ja, löschen","Yes, clear"),233,255,248,52,true);
 }
 button(1,state==Pass||state==Ritual?tr("Später","Later"):tr("Zurück","Back"),233,state==View?395:388,174,42);
}
void complete(int e){
 if(book.slots[slot].add(e,date())&&saved)save();
 state=Reveal;
}
void act(int id){
 if(id==1){state=state==List?Off:state==View||state==Erase?List:View;pick=0;return;}
 if(state==List){
  if(id>=201&&id<=203){slot=id-201;state=View;}
  if(id==204){if(saved||error)state=Erase;else save();}
 }else if(state==Erase&&id==209){
  error=storageOK&&prefs.isKey("pals48")&&!prefs.remove("pals48");
  if(!error){book=Friends48::Book{};saved=false;}state=List;
 }else if(state==Profile57&&id==218){
  auto &b=book.slots[slot];
  int next=(Friendship57::profile(b.count,100*b.last[0]+10*b.last[1]+b.last[2],date()<=b.day)>>12)&7;
  if(next==4)state=origin=Ritual;
  else state=next==1?Pick:Gift;
 }else if(state==View){
  if(id==217)state=Profile57;
  if(id==205)state=Pick;
  if(id==206)state=Gift;
  if(id==207&&date()>book.slots[slot].day)state=origin=Ritual;
 }else if((state==Pick||state==Gift)&&id>=201&&id<=203){pick=id-201;origin=state;state=Pass;}
 else if((state==Pass||state==Ritual)&&id==208){
  if(origin==Pick)state=Reply;
  else complete(origin==Gift?pick+3:6);
 }else if(state==Reply&&id>=201&&id<=203)complete(pick==id-201?1:2);
}
}
