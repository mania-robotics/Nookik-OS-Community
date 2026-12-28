// SPDX-License-Identifier: MPL-2.0
// Included in UI after SkillMenu.
namespace Duo {
using namespace Together46;
Session s;
bool invitations=false,loaded=false,pending=false;
uint32_t queued=0,frame=0;
const char* tr(const char* de,const char* en){return englishVoice?en:de;}
Evolution47::Memory history47;
bool keep47=false,issue47=false,star47=false;
int detail47=0,offer47=-1;
void symbol(int i);
#include "FriendsUI48.h"
void home47(){
 Pals::reset();
 s.reset();detail47=0;star47=false;offer47=-1;
}
const char* activity47(int id){
 return id==0?tr("Dein Zug","Your turn"):id==1?tr("Teamquiz","Team quiz"):tr("Grußkarte","Shared card");
}
const char* nature47(int id){
 switch(id){
 case 0:return tr("Verspielt","Playful");
 case 1:return tr("Wissbegierig","Inquisitive");
 case 2:return tr("Herzlich","Warm");
 default:return tr("Offen","Open");
 }
}
const char* hello47(int id){
 if(Profiles61::current.id==1)return tr("Spielst du mit?","Want to play?");
 if(Profiles61::current.id==3)return tr("Zeit zu zweit","Time together");
 switch(id){
 case 0:return tr("Unser Takt?","Our rhythm?");
 case 1:return tr("Wieder rätseln?","Another quiz?");
 case 2:return tr("Ein Gruß für dich","A card for you");
 default:return tr("Miteinander","Together");
 }
}
void save47(){
 issue47=!storageOK||prefs.putBytes("traits47",&history47,sizeof history47)!=sizeof history47;
}
void finish47(int id){
 Bond52::mark(id);RhythmUI::learn(id);
 star47=history47.finish(id);
 if(keep47)save47();
}
void profile47(){
 int f=history47.favourite();
 if(detail47==2){
  title(tr("Vergessen?","Forget?"));
  label(tr("Nur unsere Spielvorlieben","Only our play preferences"),233,155);
  label(tr("löschen und abschalten?","Delete and stop saving?"),233,192);
  button(17,tr("Ja, löschen","Yes, delete"),233,265,260,52,true);
  button(1,tr("Abbrechen","Cancel"),233,350,195,46);return;
 }
 title(nature47(f));
 label(f<0?tr("Ich lerne dich kennen","Getting to know you"):String(tr("Liebling: ","Favourite: "))+activity47(f),233,130,20,mint);
 String rec;
 for(int i=0;i<3&&history47.recent[i];i++){
  if(i)rec+=" / ";
  int r=history47.recent[i];
  rec+=r==1?tr("Takt","Beat"):r==2?tr("Quiz","Quiz"):tr("Gruß","Card");
 }
 label(tr("Zuletzt gemeinsam","Recent moments"),233,168);
 label(rec.length()?rec:String("-"),233,201,20,mint);
 label(issue47?tr("Speicherfehler","Storage error"):keep47?tr("Lokal gespeichert","Saved locally"):tr("Bis zum Neustart","Until restart"),233,239);
 if(!keep47)button(15,tr("Lokal speichern","Save locally"),233,285,264,44,true);
 button(16,tr("Vergessen","Forget"),233,337,230,42);
 button(1,tr("Zurück","Back"),233,393,190,43);
}
const char* motif(int i){
 return i==0?tr("Sonne","Sun"):i==1?tr("Mond","Moon"):tr("Stern","Star");
}
const char* greeting(int i){
 return i==0?tr("Ich denk an dich!","Thinking of you!"):i==1?tr("Danke für heute!","Thanks for today!"):tr("Bis ganz bald!","See you soon!");
}
void symbol(int i){
 if(!i){
  panel.fillCircle(233,182,32,0xfd64);
  for(int j=0;j<8;j++){
   float a=j*.785398f;
   panel.drawLine(233+39*cosf(a),182+39*sinf(a),233+53*cosf(a),182+53*sinf(a),0xfd64);
  }
 }else if(i==1){
  panel.fillCircle(233,182,45,0xff55);panel.fillCircle(253,166,39,bg);
 }else for(int j=0;j<5;j++){
  float a=j*1.256637f-1.570796f;
  panel.fillTriangle(233+54*cosf(a),182+54*sinf(a),233+22*cosf(a-1),182+22*sinf(a-1),233+22*cosf(a+1),182+22*sinf(a+1),0xff55);
 }
}
void draw(){
 if(Pals::state!=Pals::Off){Pals::draw();return;}
 const auto &q=quiz[englishVoice?1:0][s.question];
 int f=history47.favourite();
 if(detail47){profile47();return;}
 if(offer47>=0){
  title(hello47(offer47));label(tr("Hast du Lust?","Want to join?"),233,161);
  button(18,activity47(offer47),233,232,272,58,true);
  button(1,tr("Später","Later"),233,330,204,50);return;
 }
 if(star47){
  symbol(2);label(tr("Unser Stern!","Our star!"),233,85,28,mint);
  label(tr("Für fünf gemeinsame Runden","For five rounds together"),233,270,20);
  button(19,tr("Weiter","Continue"),233,343,210,48,true);return;
 }
 if(s.stage==Home){
  title(Bond52::welcome(hello47(f)));
  button(2,tr("Dein Zug","Your turn"),233,133,270,42,f<=0);
  button(3,tr("Zu zweit raten","Team quiz"),233,181,300,42,f==1);
  button(4,tr("Gruß zu zweit","Shared card"),233,229,300,42,f==2);
  button(8,invitations?tr("Nach Streicheln: an","After stroke: on"):tr("Nach Streicheln: aus","After stroke: off"),233,277,316,42);
  button(9,tr("Charakter","Character"),158,326,143,42);button(20,tr("Freunde","Friends"),309,326,143,42,true);
 }else if(s.stage==Show||s.stage==Wait||s.stage==Matched){
  bool wait=s.stage==Wait,done=s.stage==Matched;
  title(done?tr("Im Takt!","In sync!"):wait?tr("Dein Zug","Your turn"):tr("Schau zu","Watch me"));
  int flash=s.stage==Show?s.beat(millis()):0;
  for(int i=1;i<=2;i++){
   int x=i==1?194:272;
   if(flash==i)panel.fillRoundRect(x-21,148,42,8,4,mint);
   else panel.fillRoundRect(x-14,127,28,48,14,done||s.taps>=i?mint:white);
  }
  if(wait){
   button(6,s.taps?tr("Noch einmal","One more tap"):tr("Hier 2x tippen","Tap here twice"),233,222,286,56,true);
   button(7,tr("Mitmachen","Join in"),233,286,240,44);
   if(!s.slow)button(5,tr("Mehr Zeit","More time"),233,337,195,40);
  }else if(done){
   label(tr("Danke fürs Mitmachen!","Thanks for joining!"),233,230,20,mint);
   button(2,tr("Noch einmal","Again"),233,300,230,48,true);
  }else label(tr("Ich blinzle zweimal.","I blink twice."),233,230);
 }else if(s.stage==Pick){
  title(tr("Teamquiz","Team quiz"));
  label(s.turn%2?tr("Person 2 wählt","Player 2 picks"):tr("Person 1 wählt","Player 1 picks"),233,135,20,mint);
  for(int i=0;i<3;i++)button(10+i,i==0?tr("Wissen","Science"):i==1?tr("Welt","World"):tr("Kultur","Culture"),233,191+i*60,260,50,i==0);
 }else if(s.stage==Ask){
  label(tr("Gemeinsam raten","Think together"),233,65,20,mint);
  label(q.q,233,118,20,white,355);
  for(int i=0;i<3;i++)button(10+i,q.opt[i],233,176+53*i,300,45);
  if(s.hint)label(q.hint,233,339,20,mint,323);
  else button(5,tr("Tipp","Hint"),233,339,188,42,true);
 }else if(s.stage==Result){
  title(s.answer==q.key?tr("Richtig!","Correct!"):tr("Auflösung","Solution"));
  label(q.q,233,151,20,white,350);label(q.opt[q.key],233,211,28,mint,365);
  button(2,tr("Weitergeben","Pass it on"),233,304,284,54,true);
 }else if(s.stage==Card){
  title(tr("Für dich","For you"));symbol(s.picture);
  label(greeting(s.message),233,261,28,mint,360);
  button(2,tr("Neue Karte","New card"),233,327,236,48);
 }else{
  bool first=s.stage==Picture;
  title(first?tr("Dein Motiv","Your picture"):tr("Weitergeben","Pass it on"));
  label(first?tr("Nur auf diesem Gerät","Only on this device"):tr("Person 2 wählt den Gruß","Player 2 picks a line"),233,135,20,mint);
  for(int i=0;i<3;i++)button(10+i,first?motif(i):greeting(i),233,191+60*i,280,48,i==0);
 }
 button(1,s.stage==Home?tr("Zurück","Back"):tr("Beenden","Finish"),233,393,190,48);
}
void act(int id){
 if(Pals::state!=Pals::Off){Pals::act(id);return;}
 if(s.stage==Home&&!detail47&&offer47<0&&id==20){Pals::open();return;}
 if(detail47){
  if(id==1)detail47--;
  else if(detail47==1&&id==15&&!keep47){save47();keep47=!issue47;}
  else if(detail47==1&&id==16)detail47=2;
  else if(detail47==2&&id==17){
   issue47=storageOK&&prefs.isKey("traits47")&&!prefs.remove("traits47");
   if(!issue47){history47=Evolution47::Memory{};keep47=false;}detail47=1;
  }
  return;
 }
 if(star47){if(id==19)star47=false;return;}
 if(id==1){page=s.invited?0:s.stage==Home?19:47;home47();if(!page)screen.fillScreen(0);return;}
 if(offer47>=0){
  if(id==18){int pick=offer47;home47();s.press(pick+2,millis());}
  return;
 }
 if(s.stage==Home&&id==9){detail47=1;return;}
 if(s.stage==Home&&id==8){
  invitations=!invitations;
  if(storageOK)prefs.putBool("duo46",invitations);
  return;
 }
 Stage before=s.stage;
 s.press(id,millis());
 if(before==Wait&&s.stage==Matched)finish47(0);
 if(before==Ask&&s.stage==Result)finish47(1);
 if(before==Message&&s.stage==Card)finish47(2);
}
void tick(uint32_t now,bool occupied,bool talking){
 if(!loaded&&storageOK){invitations=prefs.getBool("duo46",false);loaded=true;
  if(prefs.isKey("traits47")){
   Evolution47::Memory saved;
   if(prefs.getBytesLength("traits47")==sizeof saved&&prefs.getBytes("traits47",&saved,sizeof saved)==sizeof saved&&saved.valid()){
    history47=saved;keep47=true;
   }else issue47=true;
  }
 }
 if(page!=47&&(Pals::state!=Pals::Off||detail47||star47||s.stage!=Home||offer47>=0))home47();
 if(pending){
  if(page||nightNow52()||!RhythmUI::allow()||LocalBehavior::care.quiet||!LocalBehavior::present||LocalBehavior::emotion.energy<=22||now-queued>9000||!invitations)pending=false;
  else if(!occupied&&!talking&&now-queued>=2100){
   pending=false;page=47;activity=now;home47();int f=history47.favourite();
   if(f>0){offer47=f;s.invited=true;s.since=now;}else s.start(now,true);repaint=true;
  }
 }
 if(page!=47)return;
 Stage previous=s.stage;
 if((offer47>=0&&now-s.since>=8000u)||(s.invited&&(LocalBehavior::care.quiet||talking))||!s.tick(now)){
  page=0;home47();screen.fillScreen(0);repaint=false;focus=-1;return;
 }
 if(previous!=s.stage||(s.stage==Show&&now-frame>=80)){frame=now;repaint=true;}
}
}
