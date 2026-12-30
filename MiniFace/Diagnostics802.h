// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <esp_attr.h>
#include <esp_system.h>
namespace Diag802 {
// Fixed storage. One five-minute peak of available memory per window.
struct Trend82 {
 uint32_t peak=0,prior=0,base=0,falls=0;
 bool close(){
  if(!base)base=peak;
  falls=prior>peak+1024?falls+1:0;
  prior=peak;peak=0;
  return falls>=3 && base>prior+8192;
 }
};
struct Health82 {
 Trend82 ram,ps;
 uint32_t window=0,elapsed=0,last=0,flags=0,verdict=0,lowPS=0,windows=0;
 void tick(uint32_t now,uint32_t freeRam,uint32_t freePS,uint32_t block){
  uint32_t dt=now-last;last=now;
  if(!verdict)elapsed+=dt;
  if(dt>60000)flags|=16;
  if(freeRam<24576||block<8192)flags|=1;
  if(freePS<lowPS||!windows) {
   if(!lowPS||freePS<lowPS)lowPS=freePS;
  }
  if(freeRam>ram.peak)ram.peak=freeRam;
  if(freePS>ps.peak)ps.peak=freePS;
  if(now-window>=300000){
   window=now;windows++;
   if(ram.close())flags|=2;
   if(ps.close())flags|=4;
  }
  if(!verdict&&elapsed>=259200000)verdict=flags?2:1;
 }
};
static Health82 health;
struct Fault82 {uint32_t magic,count,reason,stage,seconds;};
RTC_NOINIT_ATTR static volatile Fault82 fault;
struct Boot {uint32_t magic,stage,seconds,boots;};
RTC_NOINIT_ATTR static volatile Boot rtc;
static uint32_t previous=0,priorSeconds=0,reads=0,acks=0,shorts=0,retries=0;
static uint32_t lost=0,mdnsFailures=0,firstHeap=0,lowBlock=0,peakGap=0;
static bool named=false;
void start(){
 if(rtc.magic==0x802ace41u && esp_reset_reason()!=ESP_RST_POWERON && rtc.stage<=8){
  previous=rtc.stage;priorSeconds=rtc.seconds;rtc.boots=rtc.boots+1;
 }else rtc.boots=1;
 unsigned why=esp_reset_reason();
 if(fault.magic!=0x820fed12u||why==ESP_RST_POWERON||fault.stage>8){
  fault.count=0;fault.reason=0;fault.stage=0;fault.seconds=0;fault.magic=0x820fed12u;
 }
 if(why==ESP_RST_PANIC||why==ESP_RST_INT_WDT||why==ESP_RST_TASK_WDT||why==ESP_RST_WDT||why==ESP_RST_BROWNOUT){
  fault.count=fault.count+1;fault.reason=why;fault.stage=previous;fault.seconds=priorSeconds;
 }
 rtc.stage=1;rtc.seconds=0;rtc.magic=0x802ace41u;
}
void sample(uint32_t now,bool connected){
 static bool online=false;
 static uint32_t last=0,sampled=0;
 if(online&&!connected)++lost;
 online=connected;
 if(last&&now-last>peakGap)peakGap=now-last;
 last=now;
 if(firstHeap&&now-sampled<10000)return;
 sampled=now;rtc.seconds=now/1000;
 if(!firstHeap)firstHeap=ESP.getFreeHeap();
 uint32_t block=ESP.getMaxAllocHeap();
 health.tick(now,ESP.getFreeHeap(),ESP.getFreePsram(),block);
 if(!lowBlock||block<lowBlock)lowBlock=block;
}
void report(char* out,unsigned resets,unsigned streak){
 snprintf(out,400,"{\"diag802\":[%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u],\"health82\":[%u,%u,%u,%u,%u,%u,%u,%u,%u]}",
 unsigned(millis()/1000),unsigned(esp_reset_reason()),unsigned(rtc.boots),previous,priorSeconds,
 firstHeap,unsigned(ESP.getFreeHeap()),unsigned(ESP.getMinFreeHeap()),unsigned(ESP.getMaxAllocHeap()),lowBlock,
 unsigned(ESP.getFreePsram()),reads,shorts,acks,streak,resets,lost,unsigned(named),mdnsFailures,peakGap,retries,
 health.elapsed/1000,health.flags,health.verdict,health.lowPS,health.windows,unsigned(fault.count),unsigned(fault.reason),unsigned(fault.stage),unsigned(fault.seconds));
}
}
