// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Voice84.h"
#include "Listening90.h"
namespace Mic84 {
static Voice84::Meter meter;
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
 stop();Control85::pending88.id=0;Control85::ask89=false;
 if(config90.enabled){
  config90.enabled=false;
  if(!store90(config90)){if(!prefs.remove("listen90"))error=4;}
 }
}
bool mute90(int x,int y){
 if(!(on||config90.enabled)||abs(x-233)>57||abs(y-55)>30)return false;
 disable90();repaint=true;screen.fillScreen(0);return true;
}
void badge90(){
 if(!on&&!config90.enabled)return;
 bool armed=on&&Control85::active&&Control85::engine&&Control85::engine->armed;
 uint16_t color=on?UI::mint:UI::muted;
 panel.fillRoundRect(183,34,100,42,18,UI::bg);
 panel.fillRoundRect(201,43,10,16,5,color);
 panel.drawFastHLine(198,61,16,color);panel.drawFastVLine(206,62,5,color);
 UI::label(on?(armed?"OK":"MIC"):"Zzz",246,55,20,color,62);
}
void service90(){
 if(!loaded90&&storageOK){
  loaded90=true;config90.decode(prefs.getUInt("listen90",0));
 }
 if(!config90.enabled)return;
 uint32_t now=millis();
 if(!touchOK||page||Net::ota||quiet90()||speech.load()>=0||greetingPending||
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
   if(!cal.ready()){
    cal.calibrate(meter.level);
    memset(frame,0,sizeof frame);
    continue;
   }
   if(e.armed&&now-e.since>=6000){++stats.expired;e.reset(-1);cal.next();}
   bool clipped=false;
   for(auto x:frame)if(x>=32500||x<=-32500){clipped=true;break;}
   bool loud=cal.measure(meter.level,clipped);
   bool done=cal.complete(),learning=e.target>=0;
   if(done&&learning){
    cal.quality=cal.grade();
    if(cal.quality>=3){Control85::result=-5;stop();return;}
   }
   e.installed=Control85::skills89();
   int id=e.feed(frame,loud,now);
   if(done){if(!learning)stats.record(id);cal.next();}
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
