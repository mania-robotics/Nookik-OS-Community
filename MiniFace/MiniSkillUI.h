// SPDX-License-Identifier: MPL-2.0
namespace Store20 {
using namespace MiniSkills;
#include "GameDisplay22.h"
const char* name(int i){
  return i>=4?gameTitles[i-4]:i==0?"Pomodoro":i==1?"Würfel":i==2?"Social Quiz":pack.text[0];
}
void tick(){
 if(!announce||!speaker||!volumePct.load()||speech.load()>=0||greetingPending||NoticeVoice::active||!FeedBank::ready.load()||Net::ota)return;
 for(int i=0;i<9;i++)if(announce&(1u<<i)){
   String message=String(localText("Ich habe Skill "))+name(i)+localText(" geladen.");
   if(!NoticeVoice::letterAudio(message))return;
   announce&=~(1u<<i);
   stopVoice=false;audioError=false;NoticeVoice::active=true;speech=0;xTaskNotifyGive(speaker);return;
 }
}
void draw(){
  if(page==22){
    label(failed?"Sync fehlgeschlagen":synced?"Social Skills":"Noch kein Abgleich",233,65,20);
    button(107,"Jetzt synchronisieren",233,111,270,42);
    if(!pack.mask){
      label("Noch keine Skills",233,178,28);
      label("In Social unter Skills",233,232);
      label("ein Gerät auswählen.",233,264);
    }
    int y=164;unsigned pos=0;
    unsigned pages=(__builtin_popcount(pack.mask)+3)/4;if(section22>=pages)section22=0;
    for(int i=0;i<9;i++)if(pack.mask&(1u<<i)){
      if(pos++/4!=section22)continue;
      button(120+i,name(i),233,y,284,40,false,20);y+=44;
    }
    if(pages>1)button(109,String(section22+1)+"/"+String(pages)+localText(" · Weiter"),233,340,212,37);
    back(389);return;
  }
  int i=selected;
  if(i<0||i>8||!(pack.mask&(1u<<i))){page=22;draw();return;}
  if(i==2&&question>=pack.count){title("Quiz");label(englishVoice?"No open questions":"Keine offenen Fragen",233,220,22,mint);back(389);return;}
  if(i==2&&passive){Bulletin36::question(pack.line(question,0));return;}
  title(i==3?"Timer":name(i));
  if(i>=4)drawGame();else if(i==2){
    label(pack.line(question,0),233,137,20,white,344);
    for(int k=0;k<3;k++)button(110+k,String(char(65+k))+"  "+pack.line(question,k+1),233,186+k*49,290,44,answer==k);
    if(answer>=0)button(113,String(localText(answer+1==int(pack.solution(question))?"Richtig":"Falsch"))+" "+String(score)+"/"+String(pack.count)+(question+1<pack.count?" >":localText(" Ende")),233,334,250,42);
    else label(String(question+1)+" / "+String(pack.count),233,333);
  }else if(i==1){
    unsigned elapsed=rolling?millis()-started:SkillRuntime::rollMs;
    if(elapsed>=SkillRuntime::rollMs)rolling=false;
    panel.fillRoundRect(159,136,148,148,28,card);
    panel.fillRoundRect(159,132,148,148,28,white);
    for(unsigned k=0;k<6;k++){
      unsigned xy=SkillRuntime::pip(answer<0?5:answer,elapsed,k);
      if(xy)panel.fillCircle(xy&1023,xy>>10,12,bg);
    }
    button(105,rolling?String("..."):answer<0?String("Würfeln"):String(localText("Wurf "))+String(answer)+localText(" · nochmal"),233,320,246,52,true,20);
  }else{
    if(i==3)label(name(i),233,134);
    unsigned elapsed=millis()-started;
    if(running&&!SkillRuntime::remaining(duration,elapsed)){running=false;duration=0;}
    unsigned sec=running?(duration-elapsed+999)/1000:duration/1000;
    char out[20];snprintf(out,sizeof(out),"%02u:%02u",sec/60,sec%60);
    label(sec?out:"Geschafft!",233,203,28);
    button(105,running?"Pause":"Start",155,290,134,54,true);
    button(106,"Reset",312,290,134,54);
  }
  if(!passive)button(114,(rotate&(1u<<i))?"Random an":"Random aus",233,51,162,36);
  back(389);
}
void act(int id){
  if(passive&&selected==2&&id==47){passive=false;return;}
  passive=false;
  if(id==107&&page==22){due=0;SocialLink::due=0;synced=0;return;}
  if(id==114&&selected>=0){rotate^=1u<<selected;if(storageOK)prefs.putUShort("rotation22",rotate);return;}
  if(id==1){if(page==23){save111();reset();}page=page==22?19:22;return;}
  if(page==22){
    bool viaRandom77=id>=120&&id<=128&&displayCycle.running;
    if(id==109){section22++;return;}
    if(id>=120&&id<=128)id-=20;
    const nss::Profile templates{nss::m02Caps,0,uint16_t(pack.mask)};
    if(id<100||id>108||!templates.allows(7+id-100,viaRandom77?nss::Random:nss::Touch))return;
    if(selected!=id-100||id==102){reset();selected=id-100;if(selected>=4)game.open(selected,esp_random());duration=(selected==3?pack.minutes:25)*60000u;}
    if(!viaRandom77&&resume111()){page=23;return;}
    if(selected==2){
     while(question<pack.count&&!R77::history.available(R77::hash(pack.line(question,0)),R77::nowSec()))question++;
     if(question>=pack.count){if(viaRandom77){page=0;screen.fillScreen(0);return;}}
    }
    page=23;return;
  }
  if(selected>=4){if(id>=129&&id<=137)game.step(id==129?9:id-129,millis(),esp_random());return;}
  if(selected==2&&question<pack.count&&id>=110&&id<=112&&answer<0){
    answer=id-110;
    if(unsigned(answer+1)==pack.solution(question)){
     if(R77::history.add(R77::hash(pack.line(question,0)),R77::nowSec()))R77::saveQuiz();
     else R77::warning=true;
    }
    Evo75::habit(6);score+=SkillRuntime::point(pack.solution(question),answer+1);
  }
  if(selected==2&&id==113&&answer>=0){
    answer=-1;do{question++;}while(question<pack.count&&!R77::history.available(R77::hash(pack.line(question,0)),R77::nowSec()));
    if(question>=pack.count){if(storageOK)prefs.remove("game111_2");reset();page=22;}
  }
  if(selected==1&&id==105&&!rolling){
    do{answer=SkillRuntime::roll(esp_random());}while(!answer);
    started=millis();rolling=true;
  }
  if(selected!=0&&selected!=3)return;
  if(id==106){running=false;duration=(selected==3?pack.minutes:25)*60000u;}
  if(id==105){
    if(running){unsigned elapsed=millis()-started;duration=SkillRuntime::remaining(duration,elapsed);running=false;}
    else{if(!duration)duration=(selected==3?pack.minutes:25)*60000u;started=millis();running=true;}
  }
}
}
