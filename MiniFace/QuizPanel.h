// SPDX-License-Identifier: MPL-2.0
// Included in UI after the menu drawing primitives.
namespace Play {
Quiz::Game g;
bool automatic=false,reading=false;
uint32_t shown=0;
int lastSeed=-1;
int daily(){
 time_t t=time(nullptr);tm lt{};
 if(t<1704067200||!localtime_r(&t,&lt))return -1;
 return ((t+(lt.tm_isdst>0?7200:3600))/86400)%40;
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
 const auto &c=(Pack42::active?Pack42::bank:englishVoice?Quiz::englishCards:Quiz::cards)[g.id];
 return String(c.text)+" A. "+c.opts[0]+". B. "+c.opts[1]+". C. "+c.opts[2]+".";
}
void affect(int joy,int energy,int curiosity,int bond){
 auto &s=LocalBehavior::emotion;
 s.joy=Emotion::limit(s.joy+joy);s.energy=Emotion::limit(s.energy+energy);
 s.curiosity=Emotion::limit(s.curiosity+curiosity);s.bond=Emotion::limit(s.bond+bond);
 LocalBehavior::persistFeelings();
}
void close(bool menu){
 stop();g.start(0,0);automatic=false;page=menu?1:0;repaint=menu;
 if(!menu)screen.fillScreen(0);
}
void open(int total,bool passive=false){
 int seed=total==1&&!passive?daily():int(esp_random()%40);
 if(seed<0)return;
 if((total==5||passive)&&seed==lastSeed)seed=(seed+17)%40;
 lastSeed=seed;
 page=18;repaint=true;automatic=passive;shown=millis();g.start(total,seed);
 if(Profiles61::current.v[5]){
  for(int i=0;i<5;i++)g.order[i]=Profiles61::question(Profiles61::current.v[5],seed,i);
  g.id=g.order[0];
 }
 if(total&&!passive)affect(0,0,5,0);

}
void act(int id){
 if(automatic&&id!=1){if(id==47){automatic=false;g.version++;affect(0,0,5,0);}return;}
 bool passive=automatic;
 if(id==1){close(!passive);return;}
 if(id==45){automatic=false;shown=0;if(reading&&speech.load()>=0)stop();else if(g.total)say(prompt());return;}
 if(!g.total){if(id==40)open(1);if(id==41)open(5);return;}
 if(id>=42&&id<=44&&g.answer(id-42,(Pack42::active?Pack42::bank:englishVoice?Quiz::englishCards:Quiz::cards)[g.id].key)){
  automatic=false;
  bool right=g.choice==(Pack42::active?Pack42::bank:englishVoice?Quiz::englishCards:Quiz::cards)[g.id].key,done=g.step+1==g.total;
  affect(right?4:0,done&&g.total==5?-3:0,passive?5:0,done&&g.total==5?2:0);
  stop();shown=millis();return;
 }
 if(id==46&&g.advance()){
  stop();if(!g.total)close(false);else shown=millis();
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
  label("40 Fragen",233,134,20,muted);
  if(daily()>=0)button(40,"Tagesfrage",233,201,304,70,true,28);
  else label("Warte auf Uhrzeit",233,201,20,mint);
  button(41,"5 Fragen",233,286,304,70,false,28);
  back();return;
 }
 auto &c=(Pack42::active?Pack42::bank:englishVoice?Quiz::englishCards:Quiz::cards)[g.id];
 if(automatic){Bulletin36::question(c.text);return;}
 if(g.choice>=0){
  bool ok=c.key==g.choice;
  int level=speech.load();
  unsigned turns=face.turns;face.turns=0;
  face.frame(millis(),level<0?-1:level*.001f,ok?1:3);face.turns=turns;
  panel.draw16bitRGBBitmap(33,6,face.buf,400,300);
  panel.fillRect(0,274,466,192,bg);
  label(ok?"Richtig!":"Die Lösung",233,285,28,ok?mint:0xfde9);
  optionText(c.opts[c.key],233,324);
  label(String(g.score)+localText(" von ")+String(g.step+1)+localText(" richtig"),233,363,20,muted);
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
  if(sscanf(cmd,"%u/%d%c",&ver,&id,&extra)!=2||ver!=g.version||!((id>=40&&id<=47)||id==1))return 409;
  if(!page&&id!=40&&id!=41)return 409;
  if(id==40&&daily()<0)return 409;
  activity=millis();
  if(!page)open(id==40?1:5);
  else if(id==1)close(false);else act(id);
  repaint=page!=0;
 }
 snprintf(out,416,"{\"quiz\":[%u,%d,%d,%d,%d,%d,%d,%d]}",g.version,g.id,g.step,page==18?g.total:0,g.choice,g.score,reading,automatic);
 return 200;
}
}
