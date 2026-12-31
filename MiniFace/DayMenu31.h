// SPDX-License-Identifier: MPL-2.0
Day31::Book plan31;
int selected31=0,lastClip31=0,points31=0;
uint32_t rise31=0;
bool failed31=false;
const char *tasks31[]={"Trinken","Pause","Quiz","Anrufen","Termin"};
void store31(){failed31=!storageOK||prefs.putBytes("day31",&plan31,sizeof(plan31))!=sizeof(plan31);}
String hm31(int m){char buf[12];snprintf(buf,sizeof(buf),"%02d:%02d",m/60,m%60);return String(buf);}
int time31(time_t epoch,uint32_t &day){
 tm t{};if(epoch<1704067200||!localtime_r(&epoch,&t))return -1;
 day=(t.tm_year+1900)*10000+(t.tm_mon+1)*100+t.tm_mday;return 60*t.tm_hour+t.tm_min;
}
void voice31(int e){
 if(plan31.mute||!speaker||!volumePct.load()||speech.load()>=0||greetingPending||Net::ota||NoticeVoice::active.load())return;
#ifdef COMMUNITY_VOICE_11
 voiceTone=phraseRow(voiceToneIndex(LocalBehavior::emotion.expression(LocalBehavior::present)),englishVoice);
#endif
 stopVoice=false;audioError=false;speech=0;clip31=e;xTaskNotifyGive(speaker);
}
void react31(int e){
 if(e==9||e==10||e==15)Bond52::mark(e==9?3:e==10?4:5);
 int v[6];LocalBehavior::readFeelings(v);int before=wellness();
 LocalBehavior::affect(e);
 if(e==15||!LocalBehavior::present)return;
 points31=wellness()-before;rise31=millis();lastClip31=e;voice31(e);
}
void bubble31(uint32_t now){
 int dt=now-rise31,y=392-dt*320/1950,x=233+int(19*sinf(dt*.004f));
 panel.fillCircle(x,y,34,0x126b);panel.drawCircle(x,y,34,mint);
 panel.fillCircle(x-14,y-20,4,white);
 label((points31>0?String("+"):String(""))+String(points31),x,y+2,28,white,60);
}
Night52::Schedule night52,draft52;
bool editing52=false,nightError52=false;
bool nightNow52(){
 uint32_t day=0;
 return night52.asleep(time31(time(nullptr),day));
}
bool storeNight52(const Night52::Schedule &s){
 if(!s.valid()||!storageOK||prefs.putUInt("night52",s.encode())!=4)return false;
 night52=s;return true;
}
void dayDraw31(){
 if(page!=31)editing52=false;
 if(editing52){
  title(englishVoice?"Night hours":"Nachtzeiten");
  for(int i=0;i<2;i++){
   int y=136+i*68;
   label(englishVoice?(i?"Wake":"Sleep"):(i?"Aufstehen":"Schlafen"),233,y-24,20,mint);
   button(20+i*4,"-1h",96,y+10,64,42);
   button(21+i*4,"-5",163,y+10,58,42);
   label(hm31(i?draft52.to:draft52.from),233,y+10,20);
   button(22+i*4,"+5",303,y+10,58,42);
   button(23+i*4,"+1h",370,y+10,64,42);
  }
  button(28,draft52.enabled?(englishVoice?"Night on":"Nacht an"):(englishVoice?"Night off":"Nacht aus"),233,275,250,42);
  if(!draft52.valid()||nightError52)label(nightError52?"Speicherfehler":englishVoice?"Times must differ":"Zeiten müssen abweichen",233,320,20);
  button(1,englishVoice?"Back":"Zurück",160,368,120,46);
  button(29,englishVoice?"Save":"Speichern",304,368,150,46,true);
  return;
 }
 uint32_t date=0;time_t now=time(nullptr);int m=time31(now,date);
 auto &s=plan31.slots[selected31];int font=LocalBehavior::care.large?28:20;
 if(page==27){
  title(failed31?"Speicherfehler":m<0?"Zeit fehlt":String(localText("Mein Tag "))+hm31(m));
  uint32_t d=0;int stamp=time31(Weather::stamp,d);
  label(Weather::state==Weather::Available&&stamp>=0?String(Weather::tenths/10.0,1)+" C  "+hm31(stamp)+(now-Weather::stamp>7200?localText(" alt"):""):"Wetter fehlt",233,128,20,mint);
  for(int i=0;i<5;i++){
   auto &a=plan31.slots[i];
   String state=a.pending?localText("Jetzt"):a.snooze?localText("Später"):a.mode?hm31(a.minute):a.hits==3?localText("Idee"):"-";
   button(i+2,String(localText(tasks31[i]))+"  "+state,233,171+44*i,286,41,a.pending,font);
  }
  button(1,"Zurück",164,390,118,46);button(8,"Optionen",300,390,132,46);
 }else if(page==28){
  title(tasks31[selected31]);
  label(hm31(s.minute),233,133,28,mint);
  button(2,"-1 h",104,186,82,50);button(3,"+1 h",190,186,82,50);
  button(4,"-5 min",279,186,90,50);button(5,"+5 min",374,186,94,50);
  button(6,s.mode==2?"Täglich":s.mode?"Einmal":"Aus",233,248,264,52,true,font);
  button(7,"Löschen",233,311,224,48);back(378);
 }else if(page==29){
  title(localText("Jetzt"));label(tasks31[selected31],233,149,28,mint);
  button(2,"Erledigt",233,222,284,60,true,font);
  button(3,"In 10 Minuten",233,296,284,52,false,font);button(4,"Ändern",233,365,222,50);
 }else if(page==30){
  title("Dein Rhythmus");label(tasks31[selected31],233,145,28,mint);
  label(String(localText("Täglich um "))+hm31(s.minute)+"?",233,201,28);
  button(2,"Ja",233,271,230,54,true);button(3,"Nein",233,339,214,54);
 }else{
  title("Mein Tag");
  button(2,"Jetzt gemacht",233,137,284,46);
  button(3,plan31.mute?"Stimme aus":"Stimme an",233,194,284,46);
  button(4,englishVoice?"Replay":"Nochmal",149,251,134,46);
  button(10,englishVoice?"Check in":"Befinden",307,251,158,46,true);
  button(5,plan31.contrast?"Kontrast hoch":"Kontrast normal",233,304,276,44);
  button(1,"Zurück",160,369,116,46);
  button(9,englishVoice?"Night hours":"Nachtzeiten",304,369,158,46,true);
  if(page==32){nk=0;panel.fillScreen(bg);title("Jetzt gemacht");
    for(int i=0;i<5;i++)button(i+2,tasks31[i],233,137+i*47,256,43);
    back(380);
  }
 }
}
void dayAct31(int id){
 if(page==31&&editing52){
  if(id==1){editing52=false;return;}
  if(id>=20&&id<=27){
   const int delta[]={-60,-5,5,60};
   int &m=id<24?draft52.from:draft52.to;
   m=(m+1440+delta[id%4])%1440;
  }
  if(id==28)draft52.enabled=!draft52.enabled;
  if(id==29&&draft52.valid()){nightError52=!storeNight52(draft52);editing52=nightError52;}
  return;
 }
 if(page==31&&id==10){Emotional95::open(false);return;}
 if(page==31&&id==9){editing52=true;draft52=night52;nightError52=false;return;}
 if(id==1){page=page==27?24:27;return;}
 if(page==27){
  if(id==8){page=31;return;}
  if(id<2||id>6)return;
  selected31=id-2;auto &s=plan31.slots[selected31];
  page=s.pending?29:!s.mode&&s.hits==3?30:28;return;
 }
 if(page==32&&id>=2&&id<=6){
  selected31=id-2;uint32_t day=0;int m=time31(time(nullptr),day);
  auto &a=plan31.slots[selected31];if(m>=0)a.learn(m);
  page=a.hits==3&&!a.mode?30:27;store31();return;
 }
 auto &s=plan31.slots[selected31];
 if(page==28){
   if(id>=2&&id<=5){int step[]={-60,60,-5,5};s.minute=(s.minute+step[id-2]+1440)%1440;s.snooze=0;}
   if(id==6){s.mode=(s.mode+1)%3;s.snooze=0;s.hits=0;}
   if(id==7){s=Day31::Slot{};page=27;}
 }else if(page==29){
   s.pending=false;
   if(id==3)s.snooze=time(nullptr)+600;
   if(id==2)s.finish();
   page=id==4?28:27;
 }else if(page==30){
   s.hits=id==2?0:-1;s.mode=id==2?2:0;page=27;
   uint32_t date=0;time31(time(nullptr),date);s.done=date;
 }else if(page==31){
   if(id==2)page=32;
   if(id==3)plan31.mute=!plan31.mute;
   if(id==4&&lastClip31)voice31(lastClip31);
   if(id==5)plan31.contrast=!plan31.contrast;
 }
 store31();
}
void dayTick31(){
 static bool loaded=false;
 if(!loaded){
  loaded=true;
  if(storageOK&&prefs.isKey("night52"))night52.decode(prefs.getUInt("night52",night52.encode()));
  if(storageOK&&prefs.getBytesLength("day31")==sizeof(plan31))prefs.getBytes("day31",&plan31,sizeof(plan31));
 }
 static uint32_t prev=0;if(millis()-prev<1000)return;prev=millis();
 uint32_t date=0;time_t now=time(nullptr);int m=time31(now,date);if(m<0)return;
 if(page==27)repaint=true;
 for(int i=0;i<5;i++){
  auto &a=plan31.slots[i];if(a.tick(now,date,m))store31();
  if(a.pending&&!page&&!Net::ota&&speech.load()<0&&!Inbox::icon&&!SocialMood::visible){
    page=29;selected31=i;repaint=true;
  }
 }
}
