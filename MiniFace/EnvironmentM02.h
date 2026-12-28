// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Environment56.h"
namespace Env56 {
using namespace Environment56;
Sense sense;
uint8_t mode=0,address=0;
uint32_t last=0;
bool loaded=false,attempted=false;
bool readReg(uint8_t addr,uint8_t reg,uint8_t* dst,size_t n){
 Wire.beginTransmission(addr);Wire.write(reg);
 if(Wire.endTransmission(false)!=0||Wire.requestFrom(addr,n)!=n)return false;
 return Wire.readBytes(dst,n)==n;
}
bool writeReg(uint8_t reg,uint8_t v){
 Wire.beginTransmission(address);Wire.write(reg);Wire.write(v);
 return Wire.endTransmission()==0;
}
void release(){
 if(address)writeReg(8,0);
 address=0;sense.reset();
}
void load(){
 if(!loaded&&storageOK){
  mode=prefs.getUChar("env56",0);if(mode>3)mode=0;
  loaded=true;
 }
}
bool configure(uint8_t value){
 if(value>3||!storageOK)return false;
 if(value!=mode&&prefs.putUChar("env56",value)!=1)return false;
 mode=value;release();attempted=false;return true;
}
void tick(uint32_t now){
 load();
 if(!mode||!touchOK)return;
 if(!address){
  if(attempted&&now-last<15000)return;
  attempted=true;last=now;
  for(uint8_t a=0x6a;a<=0x6b;a++){
   uint8_t id=0;
   if(!readReg(a,0,&id,1)||id!=5)continue;
   address=a;
   // QMI8658A: auto-increment, little endian, +/-2g, 62.5 Hz, accelerometer only.
   if(!writeReg(8,0)||!writeReg(2,0x40)||!writeReg(3,7)||!writeReg(8,1))release();
   break;
  }
  return;
 }
 if(now-last<100)return;
 if(now-last>1500)sense.reset();
 last=now;uint8_t b[6];
 if(!readReg(address,0x35,b,6)){release();return;}
 int v[3];
 for(int i=0;i<3;i++)v[i]=int16_t(b[2*i]|(int(b[2*i+1])<<8))*1000/16384;
 sense.sample(v[0],v[1],v[2],mode);
}
int status(){return !mode?Off:!address?Missing:sense.status;}
int api(const char* args,char* out){
 load();
 if(*args){
  if(args[1]||*args<'0'||*args>'3')return 400;
  if(!configure(*args-'0'))return 409;
 }
 int temp=-9999;
 time_t now=time(nullptr);
 if(mode&&Weather::state==Weather::Available&&now>=1704067200&&Weather::stamp<=now+600&&Weather::stamp>=now-7200)temp=Weather::tenths;
 snprintf(out,400,"{\"env56\":[%d,%d,%d]}",int(mode),status(),temp);
 return 200;
}
const char* description(){
 const char* de[]={"Meine Bewegungserkennung ist aus.","Ich bekomme gerade keine Sensordaten.","Lass mich kurz ruhig stehen, damit ich meine Ausgangslage finde.","Ich stehe gerade ruhig.","Ich spüre Bewegung.","Meine Lage hat sich verändert."};
 const char* en[]={"Motion sensing is off.","I have no sensor reading right now.","Keep me still for a moment while I find my starting position.","I'm still right now.","I can feel movement.","My position has changed."};
 return englishVoice?en[status()]:de[status()];
}
}
