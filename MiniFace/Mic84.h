// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Voice84.h"
#include "Listening90.h"
namespace Mic84 {
static Voice84::Meter meter;
static bool probe101=false;
static bool on=false,available=false;
static unsigned error=0,runs=0;
static uint32_t started=0,last=0;
#ifdef ARDUINO
Listening90::Settings config90;
bool auto90=false,loaded90=false;
uint32_t wait90=0;
bool quiet90(){
 uint32_t day=0;
 return config90.blocked(UI::time31(time(nullptr),day),UI::nightNow52());
}
#endif
static int16_t frame[640];
bool reg(uint8_t addr,uint8_t val){
 Wire.beginTransmission(0x40);Wire.write(addr);Wire.write(val);
 return Wire.endTransmission()==0;
}
void stop(){
 probe101=false;
#ifdef ARDUINO
 if(auto90){wait90=millis()+1250;auto90=false;}
#endif
#ifdef NK_CONTROL85
 Control85::cancel();
#endif
 if(!on)return;
 on=false;
 if(i2s_channel_disable(sound.rxChan())!=ESP_OK)error=4;
 bool ok=reg(0x4b,255);ok=reg(0x4c,255)&&ok;ok=reg(1,127)&&ok;ok=reg(6,7)&&ok;
 if(!ok)error=4;
 memset(frame,0,sizeof frame);meter=Voice84::Meter{};
}
bool busy(){
#ifdef ARDUINO
 if(quiet90()||(!auto90&&!Net::online))return true;
#else
 if(UI::nightNow52()||!Net::online)return true;
#endif
 return speech.load()>=0||greetingPending||!speaker||Net::ota;
}
void start(){
 if(on)return;
 error=0;
 if(!available||!sound.rxChan()){error=1;return;}
 if(busy()){error=2;return;}
 // Two microphones, standard Philips stereo. MCLK 4.096 MHz, 16 kHz, 16 bits.
 const uint8_t settings[][2]={{0,255},{0,65},{1,63},{10,48},{0x23,42},{0x22,10},
 {0x40,67},{0x41,112},{2,193},{7,32},{4,1},{5,0},{0x11,96},{0x12,0},
 {0x4c,255},{0x4b,0},{0x43,0x18},{0x44,0x18},{0x47,8},{0x48,8},
 {1,0x34},{6,0},{0,0x71},{0,0x41}};
 on=true;
 for(auto &pair:settings)if(!reg(pair[0],pair[1])){stop();error=1;return;}
 if(i2s_channel_enable(sound.rxChan())!=ESP_OK){stop();error=1;return;}
 runs=audioRuns.load();last=started=millis();
}
#ifdef ARDUINO
bool store90(Listening90::Settings next){
 if(!storageOK||prefs.putUInt("listen90",next.encode())!=4)return false;
 config90=next;loaded90=true;return true;
}
void disable90(){
#ifdef ARDUINO
 {Stream121::Guard g;if(g.ok){Stream121::seen=0;Stream121::code[0]=0;Stream121::reset();}}
#endif
 stop();Control85::pending88.id=0;Control85::ask89=false;
 if(config90.enabled){
  config90.enabled=false;
  if(!store90(config90)){if(!prefs.remove("listen90"))error=4;}
 }
}
bool mute90(int x,int y){
#ifdef ARDUINO
 if(Stream121::stage&&abs(x-233)<136&&abs(y-380)<45){
  if(Stream121::stage==Stream121::Record)Stream121::finish();
  else{Stream121::Guard g;if(g.ok)Stream121::reset();}
  stop();return true;
 }
#endif
 if(!(on||config90.enabled)||abs(x-233)>57||abs(y-55)>30)return false;
 disable90();repaint=true;screen.fillScreen(0);return true;
}
unsigned countdown101(){
 if(!on||!Control85::active||!Control85::engine||Control85::engine->target<0)return 0;
 uint32_t elapsed=millis()-started;
 return elapsed>=3000?0:3-elapsed/1000;
}
void accept101(){
 using namespace Control85;
 if(!active||!engine||engine->target<0)return;
 cal87.quality=cal87.grade();
 if(cal87.quality>=3||busy()||!on||!cal87.ready()||millis()-started>=20000u||runs!=audioRuns.load()){result=-5;stop();return;}
 engine->gap=13;
 int id=engine->feed(frame,false,millis());
 result=id==-2?(save86()?-2:-4):-5;
 stop();
}
void badge90(){
 if(!on&&!config90.enabled)return;
 bool armed=on&&Control85::active&&Control85::engine&&Control85::engine->armed;
 uint16_t color=on?UI::mint:UI::muted;
 panel.fillRoundRect(183,34,100,42,18,UI::bg);
 if(on&&Control85::active&&!auto90&&Control85::engine&&Control85::engine->target>=0){
  static unsigned char wave[15]={};
  static uint32_t prev=0,session=0;
  if(session!=started){memset(wave,0,sizeof wave);session=started;}
  if(millis()-prev>=65){
   prev=millis();memmove(wave,wave+1,14);
   unsigned h=unsigned(sqrtf(float(meter.level))*0.7f);
   wave[14]=h>32?32:h;
  }
  for(int j=0;j<15;j++){
   int h=wave[j]+2;panel.fillRoundRect(189+j*6,55-h/2,4,h,1,color);
  }
  unsigned cd=countdown101();
  UI::label(cd?(cd==3?"3":cd==2?"2":"1"):!Control85::cal87.ready()?(englishVoice?"Quiet":"Ruhe"):Control85::engine->sample.n>=6?(englishVoice?"Save in app":"In App speichern"):(englishVoice?"Speak now":"Jetzt sprechen"),233,97,20,color,240);
  return;
 }
 panel.fillRoundRect(201,43,10,16,5,color);
 panel.drawFastHLine(198,61,16,color);panel.drawFastVLine(206,62,5,color);
 UI::label(on?(armed?"OK":"MIC"):"Zzz",246,55,20,color,62);
}
bool water92(){
 return page==91&&UI::CareUI::active==0&&UI::CareUI::book.cfg[8]&&!UI::CareUI::failed;
}
void service121(){
 using namespace Stream121;
 if(!stage)return;
 uint32_t now=millis();
 if(!live(now)||!Net::online||Net::ota||page||quiet90()||!touchOK||Profiles61::current.paused()||Profiles61::current.id==1||now-Stream121::started>60000||(stage==Record&&!on)){
  Guard g;if(g.ok)reset();if(auto90)stop();return;
 }
 if(stage!=Record&&on)stop();
 if(stage==Ready&&speech.load()<0&&!greetingPending&&speaker){
  stage=Speaking;stopVoice=false;audioError=false;clip31=121;speech=0;xTaskNotifyGive(speaker);
 }else if(stage==Speaking&&speech.load()<0){Guard g;if(g.ok)reset();}
}
void draw121(uint32_t now){
 int s=Stream121::stage.load();
 if(s==Stream121::Record){
  for(int j=-7;j<=7;++j){
   int h=2+int(fminf(24,sqrtf(float(meter.level))*.6f)*fabsf(sinf(now*.011f+j*.52f)));
   panel.drawFastVLine(233+j*10,320-h,2*h,UI::mint);
  }
 }else if(s!=Stream121::Speaking){
  for(int j=-1;j<=1;++j)panel.fillCircle(233+j*26,320,4+((now/230)%3==unsigned(j+1)?5:0),UI::mint);
 }
 panel.fillRoundRect(107,352,252,54,24,UI::mint);
 UI::label(s==Stream121::Record?(englishVoice?"Done speaking":"Fertig gesprochen"):(englishVoice?"Stop":"Stopp"),233,379,20,UI::bg,242);
}
void service90(){
 if(Stream121::stage!=0)return;
 bool visible92=water92()&&on&&auto90;
 bool armed92=visible92&&Control85::engine&&Control85::engine->armed;
 if(UI::CareUI::mic92!=visible92||UI::CareUI::again92!=armed92){
  UI::CareUI::mic92=visible92;UI::CareUI::again92=armed92;
  if(page==91)repaint=true;
 }
 if(!loaded90&&storageOK){
  loaded90=true;config90.decode(prefs.getUInt("listen90",0));
 }
 if(!config90.enabled)return;
 uint32_t now=millis();
 if(!touchOK||(page&&!water92())||Net::ota||quiet90()||speech.load()>=0||greetingPending||
    (Control85::ask89&&Control85::pending88.current(now))){
  if(auto90)stop();
  wait90=now+800;return;
 }
 if(on||(wait90&&int32_t(now-wait90)<0))return;
 wait90=now+5000;
 if(!Control85::load86())return;
 auto &e=*Control85::engine;
 if(!(e.mask&1)||!(e.mask&(254u|256u|(Control85::skills89()<<9))))return;
 auto90=true;start();
 if(!on){auto90=false;return;}
 Control85::cal87={};e.reset(-1);e.wakeOnly=true;
 Control85::active=true;Control85::result=-1;
}
#endif
void tick(){
 if(!on)return;
 uint32_t now=millis();
 uint32_t limit=20000;
#ifdef NK_CONTROL85
  if(Control85::active){
#ifdef ARDUINO
   if(auto90)limit=0;
   else
#endif
   {
   if(now-Control85::ping>4000){stop();return;}
   if(Control85::engine->target<0)limit=300000;
   }
  }
#endif
#ifdef NK_CONTROL85
 if(limit&&now-started>=limit&&Control85::active&&Control85::engine&&Control85::engine->target>=0){Control85::result=-8;stop();return;}
#endif
 if((limit&&now-started>=limit)||busy()||runs!=audioRuns.load()){stop();return;}
 if(now-last>1200){stop();error=3;return;}
 for(unsigned i=0;i<5;i++){
  size_t got=0;
  if(i2s_channel_read(sound.rxChan(),frame,sizeof frame,&got,0)!=ESP_OK||!got)break;
  last=now;
  if(now-started>=350)meter.feed(frame,got/2);
#ifdef NK_CONTROL85
  if(Control85::active&&got==sizeof frame&&now-started>=350){
   auto &cal=Control85::cal87;
   auto &stats=Control85::stats87;
   auto &e=*Control85::engine;
   if(e.target>=0&&now-started<2200u){memset(frame,0,sizeof frame);continue;}
   if(!cal.ready()){
    cal.calibrate(meter.level);
    memset(frame,0,sizeof frame);
    continue;
   }
   if(e.armed&&now-e.since>=6000){++stats.expired;e.reset(-1);cal.next();}
   bool clipped=false;
   for(auto x:frame)if(x>=32500||x<=-32500){clipped=true;break;}
   bool loud=cal.measure(meter.level,clipped);
#ifdef ARDUINO
   if(Stream121::stage==Stream121::Record){
    Stream121::feed(frame,loud);
    memset(frame,0,sizeof frame);
    if(Stream121::stage!=Stream121::Record){stop();return;}
    continue;
   }
#endif
   // Enrolment ends only on explicit acceptance. Keep both sides of a pause.
   if(e.target>=0){
    if(loud)e.feed(frame,true,now);
    memset(frame,0,sizeof frame);
    continue;
   }
   bool done=cal.complete();
   e.installed=Control85::skills89();
#ifdef NK_HYDRATION92
   bool second92=e.armed&&now-e.since<6000;
#endif
   int id=e.feed(frame,loud,now);
#ifdef ARDUINO
   if(id==0&&auto90&&!page&&!probe101&&!Profiles61::current.paused()&&Profiles61::current.id!=1&&Stream121::begin(now)){
    cal.next();e.reset(-1);memset(frame,0,sizeof frame);continue;
   }
   if(probe101){
    if(id==0)Control85::result=0;
    if(id>0||id==-6){Control85::result=id>0?id:-7;stop();return;}
    if(done)cal.next();
    continue;
   }
#endif
#ifdef NK_HYDRATION92
   if(auto90&&water92()&&id!=-1){
    if(done)cal.next();
    if(id==0&&second92){stop();UI::CareUI::act(2);return;}
    if(id!=0)e.reset(-1);
    continue;
   }
#endif
   if(done){stats.record(id);cal.next();}
   if(id!=-1)Control85::result=(id==-2&&!Control85::save86())?-4:id;
   if(id==-6){
    Control85::ask89=true;Control85::pending88.offer(e.suggestion,now);
    stop();return;
   }
   if(id==5){
    // Leave the current consent window intact for "Wach auf".
    Control85::run(id);
   }else if(id==-2||id>0){stop();if(id>0)Control85::run(id);return;}
  }
#endif
  memset(frame,0,sizeof frame);
 }
}
int request(const char* cmd,char* out){
 #ifdef ARDUINO
 if(config90.enabled&&strcmp(cmd,"read"))return 409;
#endif
 if(!strcmp(cmd,"start"))start();
 else if(!strcmp(cmd,"stop"))stop();
 else if(strcmp(cmd,"read"))return 400;
 tick();
 snprintf(out,400,"{\"mic84\":[%u,%u,%u,%u,%u,%u,%u]}",unsigned(on),meter.level,meter.floor,meter.peak,unsigned(meter.active),error,unsigned(meter.frames>=16));
 return 200;
}
}
