// SPDX-License-Identifier: MPL-2.0
// Included in UI. Skill numbers are also bit positions in the saved rotation.
const char *skills19[]={"Gesicht","Uhr","Quiz","Wetter","Gefühle","News"};
unsigned draftExtra=0;
unsigned extraMenu=0;
unsigned extraIndex[4]={};
int draftMask=31,draftSeconds=15;
int wellness(){
 auto &s=LocalBehavior::emotion;
 return (s.joy+s.energy+s.curiosity+s.bond+s.sociability+s.attention+3)/6;
}
namespace Emotional95 {void open(bool);}
#include "DayMenu31.h"
#include "CareUI91.h"
#include "MedicationUI93.h"
#include "FamilyCareUI94.h"
#include "EmotionalUI95.h"
#include "SafetyUI98.h"
void heart(int x,int y){
 uint16_t red=0xf28c;
 panel.fillCircle(x-6,y-4,7,red);panel.fillCircle(x+6,y-4,7,red);
 panel.fillTriangle(x-12,y,x+12,y,x,y+13,red);
 label(String(wellness()),x+37,y,20,white,52);
}
const char *milestones30[]={"Gestreichelt","Gekitzelt","Gefüttert","Wiedersehen","Kontakt"};
const char *profiles30[]={"Spielen","Mein Tag","Kontakt"};
const char *actions30[]={"Quiz starten","Mein Tag","Social öffnen"};
const char *cause30(){
 switch(LocalBehavior::care.cause){
 case 5:return "Wiedersehen";case 8:return "Social";case 9:return "Streicheln";case 10:return "Kitzeln";
 case 11:case 12:return "Wetter";case 13:return "Akku";case 14:return "Neugier";case 15:return "Füttern";default:return "Ruhe";
 }
}
void skillScreen(){
 auto &c=LocalBehavior::care;
 int font=c.large?28:20;
 if(page==24){
  title(LocalBehavior::careError?"Speicherfehler":"Nookik OS");
  button(2,profiles30[c.profile],233,114,264,44,true,font);
  button(3,actions30[c.profile],233,166,320,46,false,font);
  button(4,c.quiet?"Ruhe":"Impulse",144,219,160,46,false,font);button(9,"Familie",322,219,160,46,true,font);
  button(5,"Pflege",144,276,160,50,false,font);button(6,"Album",322,276,160,50,false,font);
  button(7,c.large?"Normal":"Groß",155,332,132,46);button(8,"Mein Tag",311,332,156,46,true);
  button(1,englishVoice?"Back":"Zurück",165,387,118,44);
  button(188,englishVoice?"Rhythm":"Rhythmus",301,387,144,44,true);return;
 }
 if(page==25||page==26){
  title(page==25?"Pflege":"Album");
  if(page==25){
   const char *names[]={"Streicheln","Kitzeln","Füttern"};
   for(int i=0;i<3;i++)button(2+i,names[i],233,145+i*71,292,60,false,font);
  }else{
   for(int i=0;i<5;i++)button(2+i,c.album&(1<<i)?String(localText(milestones30[i]))+"  x":String("-"),233,112+i*46,270,42);
   label("Tippen löscht Eintrag",233,346);
  }
  back(389);return;
 }
 const bool private81=false;
 if(page==1){
  button(198,englishVoice?"Help":"Hilfe",233,58,180,48,true,24);
  button(60,englishVoice?"All skills":"Alle Skills",233,116,272,56,true,font);
  button(23,englishVoice?"Clock":"Uhr",148,179,158,54,false,font);
  button(38,"Quiz",318,179,158,54,false,font);
  button(61,displayCycle.enabled?(englishVoice?"Random on":"Random an"):(englishVoice?"Random off":"Random aus"),148,241,158,54,displayCycle.enabled);
  button(62,englishVoice?"Companion":"Begleiter",318,241,158,54,false,font);
  button(2,englishVoice?"Settings":"Einstellungen",148,303,158,54);
  button(26,"App",318,303,158,54);
  if(private81){
   button(30,"Social",166,367,124,52);
   button(63,englishVoice?"Close":"Schließen",300,367,128,52);
  }else button(63,englishVoice?"Close":"Schließen",233,371,202,52);
 }else if(page==19){
  label("Skills",233,57,28,mint,224);
  button(70,skills19[0],153,121,144,54);
  button(71,skills19[1],313,121,144,54);
  button(72,skills19[2],149,184,158,54);
  button(74,skills19[4],317,184,158,54);
  button(187,englishVoice?"Together":"Miteinander",233,247,326,54,true,font);
  if(private81){
   button(73,skills19[3],119,310,106,52);
   button(99,"Social",233,310,106,52);
   button(98,"News",347,310,106,52);
  }
  if(!private81)button(99,"Skill Studio",233,310,264,48);
  back(377);
 }else if(page==20){
  label("Random",233,51,28);
  const char* names[]={"Pomodoro","Würfel","Social Quiz",MiniSkills::pack.text[0],"Magic Ball","Münzwurf","Memory","Reaktion","Glücksrad"};
  if(!MiniSkills::pack.mask)extraMenu=false;
  button(85,MiniSkills::pack.mask?(extraMenu?String("Social ")+String(extraMenu)+" · >":String("Social Skills >")):"Gesicht - fest",233,99,258,37);
  int y=99;unsigned pos=0;
  for(int i=1;i<=(extraMenu?9:5);i++){
   if(!extraMenu&&(i==3||i==5))continue;
   unsigned bit=extraMenu?1u<<(i-1):1u<<i;
   if(extraMenu&&!(MiniSkills::pack.mask&bit))continue;
   if(extraMenu&&pos++/4!=extraMenu-1)continue;
   unsigned row=pos?((pos-1)%4):0;if(extraMenu)extraIndex[row]=bit;
   y+=extraMenu?42:50;
   button(extraMenu?116+row:(i==5?86:80+i),extraMenu?names[i-1]:skills19[i],233,y,302,extraMenu?38:45);
   panel.drawRoundRect(100,y-10,20,20,4,mint);
   if((extraMenu?draftExtra:unsigned(draftMask))&bit){
    panel.drawLine(104,y,109,y+5,mint);panel.drawLine(109,y+5,117,y-6,mint);
   }
  }
  label(String(draftSeconds)+localText(" Sekunden"),233,299);
  panel.fillRoundRect(95,327,276,6,3,muted);
  panel.fillCircle(95+(draftSeconds-5)*276/115,330,12,mint);
  button(89,englishVoice?"Off":"Aus",160,382,104,50);
  button(90,"Start",292,382,136,50,true);
  button(1,"<",122,62,46,40);
 }else{
  title("Wohlbefinden");heart(214,127);
  auto &s=LocalBehavior::emotion;
  label(s.energy<35?"Zeit zum Ausruhen":s.joy<60?"Streichle mein Display":s.bond<50?"Besuche mich öfter":"Lust auf ein Quiz?",233,183,28);
  label(String(localText("Zuletzt: "))+localText(cause30()),233,236);
  label(s.curiosity<55?"Quiz weckt meine Neugier.":"Ein Gruß stärkt den Kontakt.",233,270);
  button(74,"Sechs Werte",233,327,242,48);
  back(387);
 }
}
