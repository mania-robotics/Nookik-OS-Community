// SPDX-License-Identifier: MPL-2.0
// Included in UI after the menu drawing primitives.
namespace Play {
#include "Knowledge79.h"
#include "Notes79.h"
Learn78::Progress progress79;
uint32_t task79=0;
uint32_t today79(){int s=0;return R77::today(s);}
namespace Learn78 {
Model model;
bool loaded=false;
void key(char* buf,int i){snprintf(buf,12,"learn78_%02d",i);}
void load(){
 if(loaded)return;
 loaded=true;R77::restore("know79",progress79);
 model.cfg.level=Profiles61::current.v[5]==1?0:1;
 R77::restore("cfg78",model.cfg);
 if(model.cfg.topic>15||model.cfg.level>2||model.cfg.manual>3)model.cfg=Settings{};
 for(int i=0;i<40;i++)model.due[i]=R77::history.until[i];
 for(int i=0;i<20;i++){
  char buf[12];key(buf,i);
  if(storageOK&&prefs.getBytesLength(buf)==200)prefs.getBytes(buf,model.due+50*i,200);
 }
}
void record(int i,bool ok){
 auto now=R77::nowSec();
 if(!now){R77::warning=true;return;}
 model.due[i]=ok?int32_t(now+R77::span):-int32_t(now+86400);
 model.cfg.answer(ok);
 progress79.add(i,ok,task79);
 char buf[12];key(buf,i/50);
 R77::warning=!storageOK||prefs.putBytes(buf,model.due+i/50*50,200)!=200||!R77::writeData("cfg78",model.cfg)||!R77::writeData("know79",progress79);
}
const Quiz::Card& card(int id){
 if(id>=40)return extra[englishVoice?1:0][id-40];
 return (Pack42::active?Pack42::bank:englishVoice?Quiz::englishCards:Quiz::cards)[id];
}
}

Quiz::Game g;
bool automatic=false,reading=false;
uint32_t shown=0;
int lastSeed=-1;
bool empty77=false;
int daily(){
 time_t t=time(nullptr);tm lt{};
 if(t<1704067200||!localtime_r(&t,&lt))return -1;
 return ((t+(lt.tm_isdst>0?7200:3600))/86400)%1000;
}
void stop(){
 if(reading&&speech.load()>=0)stopVoice=true;
 reading=false;
}
void say(String text){
 if(!speaker||!volumePct.load()||speech.load()>=0||greetingPending||!FeedBank::ready.load())return;
 text.replace("\n"," ");
 if(!NoticeVoice::letterAudio(text))return;
 reading=true;stopVoice=false;audioError=false;NoticeVoice::active=true;speech=0;xTaskNotifyGive(speaker);
}
String prompt(){
 const auto &c=Learn78::card(g.id);
 return String(c.text)+" A. "+c.opts[0]+". B. "+c.opts[1]+". C. "+c.opts[2]+".";
}
void affect(int joy,int energy,int curiosity,int bond){
 auto &s=LocalBehavior::emotion;
 s.joy=Emotion::limit(s.joy+joy);s.energy=Emotion::limit(s.energy+energy);
 s.curiosity=Emotion::limit(s.curiosity+curiosity);s.bond=Emotion::limit(s.bond+bond);
 LocalBehavior::persistFeelings();
}
struct Round111 {Quiz::Game game;uint32_t task;};
unsigned quizKey111(){return 111000u+unsigned(englishVoice)+2*unsigned(Pack42::active);}
void remember111(){
 if(!storageOK||automatic||!g.total)return;
 studio111::Record<Round111> r{};
 r.state={g,task79};r.seal(quizKey111());
 if(prefs.putBytes("round111",&r,sizeof r)!=sizeof r)R77::warning=true;
}
bool continue111(){
 studio111::Record<Round111> r{};
 if(!storageOK||prefs.getBytesLength("round111")!=sizeof r||prefs.getBytes("round111",&r,sizeof r)!=sizeof r||!r.accepts(quizKey111()))return false;
 auto a=r.state.game;
 if(a.total<1||a.total>5||a.step<0||a.step>=a.total||a.id!=a.order[a.step]||a.choice< -1||a.choice>2)return false;
 for(int k=0;k<a.total;k++)if(a.order[k]<0||a.order[k]>=(Pack42::active?40:1000))return false;
 a.version=g.version+1;g=a;task79=r.state.task;page=18;repaint=true;automatic=false;shown=millis();empty77=false;return true;
}
void close(bool menu){
 remember111();
 empty77=false;task79=0;stop();g.start(0,0);automatic=false;page=menu?1:0;repaint=menu;
 if(!menu)screen.fillScreen(0);
}
void open(int total,bool passive=false,bool lesson=false){
 if(!passive&&!total&&!lesson&&continue111())return;
 int seed=total==1&&!passive?daily():int(esp_random()%1000);
 if(seed<0)return;
 if((total==5||passive)&&seed==lastSeed)seed=(seed+17)%1000;
 lastSeed=seed;
 int ids[5]={},n=0;
 Learn78::load();
 auto now=R77::nowSec();
 task79=0;
 if(lesson){
  auto d=today79();
  if(!d||d<=progress79.day)return;
  int x=progress79.task(Learn78::model,Pack42::active?40:1000,now,d);
  if(x>=0){ids[n++]=x;task79=d;}
 }
 while(!lesson&&n<total){
  int x=Learn78::model.pick(seed+n*71,Pack42::active?40:1000,now,ids,n,n==0);
  if(x<0)break;
  ids[n++]=x;
 }
 if(passive&&!n)return;
 empty77=total&&!n;
 page=18;repaint=true;automatic=passive;shown=millis();g.start(n,seed);
 for(int j=0;j<n;j++)g.order[j]=ids[j];
 g.id=ids[0];
 total=n;
 if(total&&!passive)affect(0,0,5,0);

}
void act(int id){
 if(automatic&&id!=1){if(id==47){automatic=false;g.version++;affect(0,0,5,0);}return;}
 bool passive=automatic;
 if(id==1){close(!passive);return;}
 if(id==45){automatic=false;shown=0;if(reading&&speech.load()>=0)stop();else if(g.total)say(prompt());return;}
 if(!g.total&&(id==48||id==49)){
  Learn78::load();auto &c=Learn78::model.cfg;
  if(id==48)c.topic=(c.topic+1)%16;else c.manual=(c.manual+1)%4;
  R77::warning=!R77::writeData("cfg78",c);
  g.version++;repaint=true;return;
 }
 if(!g.total){if(id==40)open(1);if(id==41)open(5);if(id==50)open(1,false,true);return;}
 if(id>=42&&id<=44&&g.answer(id-42,Learn78::card(g.id).key)){
  automatic=false;
  bool right=g.choice==Learn78::card(g.id).key,done=g.step+1==g.total;
  Learn78::record(g.id,right);
  Evo75::habit(6);
  affect(right?4:0,done&&g.total==5?-3:0,passive?5:0,done&&g.total==5?2:0);
  remember111();stop();shown=millis();return;
 }
 if(id==46&&g.advance()){
  stop();if(!g.total){if(storageOK)prefs.remove("round111");close(false);}else{remember111();shown=millis();}
 }
}
void tick(uint32_t now,bool touching){
 if(reading&&speech.load()<0)reading=false;
 if(page!=18)return;
 if(automatic&&now-shown>=displayCycle.seconds*1000u&&!touching){close(false);return;}
}
// Each option has at most two lines, measured by quiz/build.py.
void optionText(String t,int x,int y){
 int n=t.indexOf('\n');
 if(n<0)label(t,x,y,20,white,302);
 else{
  label(t.substring(0,n),x,y-12,20,white,302);
  label(t.substring(n+1),x,y+12,20,white,302);
 }
}
void draw(){
 if(!g.total){
  title("Nookik Quiz");
  Learn78::load();auto &cfg=Learn78::model.cfg;
  String topic=cfg.topic?Learn78::topics[cfg.topic-1][englishVoice?1:0]:(englishVoice?"Mixed":"Gemischt");
  String level=cfg.manual?(englishVoice?"Level ":"Stufe ")+String(cfg.manual):"Auto "+String(cfg.level+1);
  auto all=progress79.sum(progress79.tries),won=progress79.sum(progress79.hits);
  label(String(won)+"/"+String(all)+(englishVoice?" correct · Best ":" richtig · Rekord ")+String(progress79.best),233,104,19,mint);
  if(!today79())label(englishVoice?"Waiting for clock":"Warte auf Uhrzeit",233,157,20,muted);
  else if(empty77)label(englishVoice?"No open questions":"Keine offenen Fragen",233,157,20,muted);
  else if(progress79.day>=today79())label(englishVoice?"Lesson done":"Lernaufgabe erledigt",233,157,20,mint);
  else button(50,englishVoice?"Daily lesson":"Lernaufgabe",233,157,300,50,true,22);
  button(40,"Tagesfrage",142,223,174,52,false,19);
  button(41,"5 Fragen",324,223,164,52,false,19);
  button(48,topic,148,290,172,54,false,18);
  button(49,level,327,290,153,54,false,18);
  label(String(progress79.days)+(englishVoice?" lessons":" Lernaufgaben"),233,343,18,muted);
  back();return;
 }
 auto &c=Learn78::card(g.id);
 if(automatic){Bulletin36::question(c.text);return;}
 if(g.choice>=0){
  bool ok=c.key==g.choice;
  label(R77::warning?(englishVoice?"Not saved":"Nicht gespeichert"):ok?"Richtig!":"Die Lösung",233,80,28,ok?mint:0xfde9);
  optionText(c.opts[c.key],233,130);
  const char* line=notes79[englishVoice?1:0][g.id];
  for(int y=182;*line&&y<=317;y+=27){
   const char* end=strchr(line,'\n');
   char part[108]={};size_t len=end?size_t(end-line):strlen(line);
   memcpy(part,line,len<107?len:107);
   label(part,233,y,20,white,346);
   if(!end)break;
   line=end+1;
  }
  label(String(g.score)+localText(" von ")+String(g.step+1)+localText(" richtig"),233,351,20,muted);
  button(46,g.step+1==g.total?"Fertig":"Weiter",233,405,188,54,true);return;
 }
 label(String(c.cat)+"   "+String(g.step+1)+"/"+String(g.total),233,57,20,mint,270);
 String q=c.text;int y=96;
 while(q.length()){
  int n=q.indexOf('\n');label(n<0?q:q.substring(0,n),233,y,20,white,346);
  if(n<0)break;
  q=q.substring(n+1);y+=26;
 }
 for(int i=0;i<3;i++){
  int y=201+i*62;
  button(42+i,"",233,y,356,56,false);
  label(String(char('A'+i)),78,y,20,mint);
  optionText(c.opts[i],250,y);
 }
 button(1,"Zurück",172,389,126,52);
 button(45,reading?"Stopp":"Hören",302,389,116,52,true);
}
int api(const char *cmd,char *out){
 if(strcmp(cmd,"state")){
  if(page&&page!=18)return 409;
  if(!page&&(speech.load()>=0||SocialMood::visible||greetingPending))return 409;
  unsigned ver;int id;char extra;
  if(sscanf(cmd,"%u/%d%c",&ver,&id,&extra)!=2||ver!=g.version||!((id>=40&&id<=50)||id==1))return 409;
  if(!page&&id!=40&&id!=41&&id!=48&&id!=49&&id!=50)return 409;
  if(id==40&&daily()<0)return 409;
  activity=millis();
  if(id==50&&!page)open(1,false,true);else if(id>=48)act(id);else if(!page)open(id==40?1:5);
  else if(id==1)close(false);else act(id);
  repaint=page!=0;
 }
 Learn78::load();auto &cfg=Learn78::model.cfg;
 snprintf(out,416,"{\"quiz\":[%u,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%u,%u,%u,%u,%u,%d,%d,%d]}",g.version,g.id,g.step,page==18?g.total:0,g.choice,g.score,reading,automatic,cfg.topic,cfg.manual,cfg.level,Pack42::active?40:1000,progress79.sum(progress79.tries),progress79.sum(progress79.hits),progress79.streak,progress79.best,progress79.days,progress79.focus(),progress79.day>=today79(),task79!=0);
 return 200;
}
}
