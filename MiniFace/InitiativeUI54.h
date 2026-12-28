// SPDX-License-Identifier: MPL-2.0
#pragma once
namespace InitiativeUI54 {
using RhythmUI::tr;
Initiative54::State state;
bool loaded=false;
int kind=0,remembered=-1;
uint32_t shown=0,checked=0;
bool load(){
 if(!storageOK)return false;
 if(!loaded){
  Initiative54::State tmp;
  if(prefs.isKey("initiative54")&&(prefs.getBytesLength("initiative54")!=sizeof tmp||
     prefs.getBytes("initiative54",&tmp,sizeof tmp)!=sizeof tmp||!tmp.valid()))return false;
  state=tmp;loaded=true;
 }
 return true;
}
bool save(const Initiative54::State &next){
 if(!next.valid()||prefs.putBytes("initiative54",&next,sizeof next)!=sizeof next)return false;
 state=next;return true;
}
bool enabled(){return load()&&(state.flags&1);}
void end(bool accept){
 int old=kind;kind=0;
 if(old>=3){
  auto next=state;next.penalty=Initiative54::feedback(state.penalty,accept);save(next);
  if(accept){page=47;Duo::home47();Duo::act(old-1);repaint=true;}
 }
 screen.fillScreen(0);
}
bool tap54(int x,int y,uint32_t now){
 if(!kind||page||SocialMood::visible)return false;
 if(now-shown>=14000||nightNow52()||LocalBehavior::care.quiet||!LocalBehavior::present){kind=0;return true;}
 if(y>=345&&y<=412&&x>=103&&x<=363)end(x<233);
 return true;
}
void tick(uint32_t now,bool safe){
 if(!safe||!enabled()||LocalBehavior::care.quiet||!LocalBehavior::present||LocalBehavior::emotion.energy<=22){
  if(kind&&!page)screen.fillScreen(0);
  kind=0;return;
 }
 if(kind){if(now-shown>=14000)end(false);return;}
 if(now-checked<1000)return;
 checked=now;
 time_t ts=time(nullptr);uint32_t day=0;int m=time31(ts,day);
 if(m<0||day<state.day||ts/60<state.last)return;
 auto next=state;
 if(day!=next.day){next.day=day;next.count=0;}
 namespace D=DiaryUI53;
 if(state.flags&4)D::load();
 remembered=-1;
 if(D::on&&!D::error&&(state.flags&4)){
  for(int i=0;i<D::book.count;i++){
   auto d=D::book.days[i];if(d.date>=day)continue;
   remembered=__builtin_ctz(unsigned(d.mask));if(d.star)break;
  }
 }
 int k=Initiative54::decide(state.flags,state.pace,state.limit,state.from,state.to,m,
  int(ts/60-state.last),next.count,(now-activity)/1000,LocalBehavior::emotion.energy,
  LocalBehavior::emotion.curiosity,Duo::history47.favourite(),remembered>=0,state.penalty,1);
 if(!k)return;
 next.count++;next.last=ts/60;
 if(!save(next))return;
 kind=k;shown=now;Duo::pending=false;
 if(k==1&&(state.flags&16)&&state.volume&&!plan31.mute&&volumePct.load()&&speaker){
#ifdef COMMUNITY_VOICE_11
  voiceTone=phraseRow(voiceToneIndex(LocalBehavior::emotion.expression(true)),englishVoice);
#endif
  initiativeGain54=state.volume;clip31=0;stopVoice=false;audioError=false;speech=0;xTaskNotifyGive(speaker);
 }
}
void draw(uint32_t now){
 int y=305+int((now-shown)/160%12);if(y>311)y=622-y;
 panel.fillCircle(151,y-35,4,mint);panel.fillCircle(162,y-25,7,mint);
 panel.fillRoundRect(53,y-18,360,54,24,mint);
 const char* memories[]={tr("Unser Spiel: Dein Zug","Our game: Your turn"),tr("Unser Teamquiz","Our team quiz"),tr("Unsere Grußkarte","Our card"),tr("Du hast mich gestreichelt","You stroked me"),tr("Du hast mich gekitzelt","You tickled me"),tr("Du hast mich gefüttert","You fed me")};
 const char* games[]={tr("Dein Zug?","Your turn?"),tr("Teamquiz?","Team quiz?"),tr("Eine Grußkarte?","Make a card?")};
 label(kind==1?tr("Schön, dich zu sehen!","Good to see you!"):kind==2?memories[remembered]:games[kind-3],233,y+9,20,bg,336);
 panel.fillRoundRect(110,351,118,48,21,mint);
 panel.fillRoundRect(238,351,118,48,21,white);
 label(kind>=3?tr("Los!","Play!"):tr("Danke","Thanks"),169,375,18,bg,106);
 label(tr("Später","Later"),297,375,18,bg,106);
}
}
