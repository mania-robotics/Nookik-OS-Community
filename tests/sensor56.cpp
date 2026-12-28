// SPDX-License-Identifier: MPL-2.0
#include <cassert>
#include <cstdio>
#include <ctime>
#include <cstdint>
#include <cstring>
struct Bus {
 int writes=0,probes=0,offset=0,n=0,reg=0,addr=0,id=2;
 bool broken=false;
 uint8_t bytes[64]={};
 void beginTransmission(uint8_t a){addr=a;n=0;}
 void write(uint8_t b){if(!n++)reg=b;else{writes++;bytes[reg]=b;}}
 int endTransmission(bool=true){probes++;return addr!=0x6b;}
 size_t requestFrom(uint8_t,size_t len){return broken?0:len;}
 size_t readBytes(uint8_t* dst,size_t len){
  if(reg==0)*dst=id;else memcpy(dst,bytes+reg,len);
  return len;
 }
} Wire;
struct Settings{
 uint8_t value=0;
 uint8_t getUChar(const char*,int){return value;}
 size_t putUChar(const char*,uint8_t v){value=v;return 1;}
}prefs;
bool storageOK=true,touchOK=true,englishVoice=false;
namespace Weather{int state=0,Available=1,tenths=162;long stamp=0;}
#include "../MiniFace/EnvironmentM02.h"
int main(){
 using namespace Env56;
 char out[400];
 tick(10);assert(!Wire.probes&&status()==Off);
 assert(api("4",out)==400&&api("11",out)==400);
 assert(api("2",out)==200);tick(100);
 assert(status()==Missing&&!Wire.writes);
 Wire.id=5;tick(300);assert(!Wire.writes);
 tick(15200);assert(address==0x6b&&Wire.bytes[8]==1&&Wire.bytes[2]==64&&Wire.bytes[3]==7);
 Wire.bytes[0x3a]=64;
 for(int i=1;i<=16;i++)tick(15200+100*i);
 assert(status()==Still);
 Wire.bytes[0x36]=32;tick(16900);assert(status()==Moving);
 Weather::state=1;Weather::stamp=time(nullptr);assert(api("",out)==200&&strstr(out,",162]"));
 Weather::stamp-=9000;assert(api("",out)==200&&strstr(out,"-9999"));
 Wire.broken=true;tick(17000);assert(status()==Missing&&!sense.ready);
 Wire.broken=false;tick(33000);assert(status()==Settling);
 assert(api("0",out)==200&&!Wire.bytes[8]&&status()==Off);
 int old=Wire.probes;tick(55000);assert(Wire.probes==old);
}
