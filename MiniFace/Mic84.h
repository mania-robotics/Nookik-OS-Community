// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Voice84.h"
namespace Mic84 {
static Voice84::Meter meter;
static bool on=false,available=false;
static unsigned error=0,runs=0;
static uint32_t started=0,last=0;
static int16_t frame[640];
bool reg(uint8_t addr,uint8_t val){
 Wire.beginTransmission(0x40);Wire.write(addr);Wire.write(val);
 return Wire.endTransmission()==0;
}
void stop(){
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
bool busy(){return speech.load()>=0||greetingPending||!speaker||UI::nightNow52()||Net::ota||!Net::online;}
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
void tick(){
 if(!on)return;
 uint32_t now=millis();
 uint32_t limit=20000;
#ifdef NK_CONTROL85
  if(Control85::active){
   if(now-Control85::ping>4000){stop();return;}
   if(Control85::engine->target<0)limit=300000;
  }
#endif
 if(now-started>=limit||busy()||runs!=audioRuns.load()){stop();return;}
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
 if(!strcmp(cmd,"start"))start();
 else if(!strcmp(cmd,"stop"))stop();
 else if(strcmp(cmd,"read"))return 400;
 tick();
 snprintf(out,400,"{\"mic84\":[%u,%u,%u,%u,%u,%u,%u]}",unsigned(on),meter.level,meter.floor,meter.peak,unsigned(meter.active),error,unsigned(meter.frames>=16));
 return 200;
}
}
