// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <Wire.h>
// Lab only. H2.5 = SDA, H2.4 = SCL. No UART0, no connection to Wire.
// Separate physical servo power cut-off required: PCA retains PWM on MCU reset.
namespace ShouldersM02 {
constexpr int sda=44, scl=43;
constexpr uint8_t address=0x40;
static bool started=false, active=false;
static uint32_t since=0;
static bool put(uint8_t r,uint8_t v){
 Wire1.beginTransmission(address);Wire1.write(r);Wire1.write(v);
 return Wire1.endTransmission()==0;
}
static bool matches(uint8_t r,uint8_t v){
 Wire1.beginTransmission(address);Wire1.write(r);
 return !Wire1.endTransmission(false)&&Wire1.requestFrom(address,(size_t)1)==1&&Wire1.read()==v;
}
static bool off(){
 active=false;
 if(!started)return true;
 bool a=put(0xfd,16);
 return a&&matches(9,16)&&matches(13,16);
}
static bool init(){
 if(!started){
  if(!Wire1.begin(sda,scl,100000))return false;
  started=true;Wire1.setTimeOut(15);
 }
 if(!off()||!put(0,0x10)||!put(1,4)||!put(0xfe,121)||!put(0,0))return false;
 delay(2);
 return matches(0,0)&&matches(1,4)&&matches(0xfe,121)&&off();
}
static bool pulse(uint8_t ch,int us){
 if(active||ch>1||us<1450||us>1550||!init())return false;
 const unsigned ticks=(us*4096UL+10000)/20000;
 const uint8_t r=6+4*ch;
 if(!put(r,0)||!put(r+1,0)||!put(r+2,ticks&255)||!put(r+3,ticks>>8)||
    !matches(r+3,ticks>>8)){off();return false;}
 since=millis();active=true;return true;
}
static void tick(bool abort){
 if(active&&(abort||uint32_t(millis()-since)>=450))
  if(!off())Serial.println("SG90 OFF FAILED - CUT V+");
}
#if defined(NOOKIK_SG90_BENCH) && NOOKIK_SG90_BENCH && ARDUINO_USB_CDC_ON_BOOT
// Only local USB console, never Social, network, automatic gestures or boot.
static void command(bool allowed){
 char cmd[24]={};
 size_t n=0;uint32_t t=millis();
 while(uint32_t(millis()-t)<200&&n<sizeof(cmd)-1){
  tick(!allowed);
  if(!Serial.available()){delay(1);continue;}
  int c=Serial.read();
  if(c=='\n'){
   bool ok=false;
   if(!strcmp(cmd,"STOP"))ok=off();
   else if(allowed&&!active){
    if(!strcmp(cmd,"CHECK"))ok=init();
    for(int i=0;i<2;i++)for(int j=-1;j<=1;j++){
     char expected[16];snprintf(expected,sizeof(expected),"TEST %c %d",i?'L':'R',1500+j*50);
     if(!strcmp(cmd,expected))ok=pulse(i,1500+j*50);
    }
   }
   Serial.println(ok?"SG90 OK":"SG90 ERROR - CUT V+");return;
  }
  if(c<32||c>126)break;
  cmd[n++]=char(c);
 }
 Serial.println("SG90 INVALID");
}
#endif
}
