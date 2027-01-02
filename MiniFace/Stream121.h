// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Natural121.h"
#include <esp_https_server.h>
#include <esp_heap_caps.h>
namespace Stream121 {
enum Stage {Idle,Record,Drain,Think,Ready,Speaking};
static std::atomic<int> stage{Idle};
static uint32_t linked=0,started=0,seq=0;
static std::atomic<uint32_t> seen{0};
static char code[33]={};
static int16_t *pcm=nullptr;
static std::atomic<unsigned> samples{0};
static unsigned cursor=0;
static Natural121::Gate gate;
static SemaphoreHandle_t lock=nullptr;
struct Guard{
 bool ok;
 Guard():ok(lock&&xSemaphoreTake(lock,pdMS_TO_TICKS(5))==pdTRUE){}
 ~Guard(){if(ok)xSemaphoreGive(lock);}
};
bool live(uint32_t now){return seen.load()&&now-seen.load()<4000&&now-linked<1800000;}
void reset(){
 if(stage==Speaking&&speech.load()>=0){stopVoice=true;return;}
 if(pcm&&samples)memset(pcm,0,samples.load()*2);
 samples=0;cursor=0;stage=Idle;++seq;
}
bool begin(uint32_t now){
 Guard g;
 if(!g.ok||!live(now)||stage!=Idle||!pcm)return false;
 ++seq;gate={};started=now;cursor=0;samples=0;stage=Record;return true;
}
void finish(){if(gate.valid())stage=Drain;else{Guard g;if(g.ok)reset();}}
void feed(const int16_t* stereo,bool loud){
 if(stage!=Record)return;
 unsigned base=samples.load();
 for(int i=0;i<320;i++)pcm[base+i]=abs(int(stereo[i*2]))>=abs(int(stereo[i*2+1]))?stereo[i*2]:stereo[i*2+1];
 samples=base+320;
 if(gate.feed(loud))finish();
}
int link(char *out){
 if(!lock)lock=xSemaphoreCreateMutex();
 Guard g;if(!g.ok||stage!=Idle)return 409;
 if(!pcm)pcm=(int16_t*)heap_caps_malloc(640000,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
 if(!pcm)return 409;
 for(int i=0;i<4;i++)snprintf(code+i*8,9,"%08lx",(unsigned long)esp_random());
 linked=millis();seen=0;
 snprintf(out,320,"{\"code\":\"%s\"}",code);return 200;
}
esp_err_t api(httpd_req_t* r){
 char auth[34]={},turn[16]={};
 if(httpd_req_get_hdr_value_str(r,"X-Voice",auth,sizeof auth)!=ESP_OK||r->content_len>8192||r->content_len%2)return httpd_resp_send_err(r,HTTPD_400_BAD_REQUEST,"request");
 static uint8_t block[8192];
 unsigned n=0;
 while(n<r->content_len){
  int got=httpd_req_recv(r,(char*)block+n,r->content_len-n);
  if(got<=0)return ESP_FAIL;
  n+=got;
 }
 char state[64]={};
 bool valid=false;
 {
  Guard g;
  if(g.ok&&code[0]&&strlen(auth)==32&&!memcmp(auth,code,32)&&millis()-linked<1800000){
   seen=millis();valid=true;
   if(httpd_req_get_hdr_value_str(r,"X-Turn",turn,sizeof turn)==ESP_OK&&strtoul(turn,nullptr,10)==seq&&stage==Think){
    char end[4]={};httpd_req_get_hdr_value_str(r,"X-End",end,sizeof end);
    if(*end=='2'||samples+n/2>320000)reset();
    else{
     memcpy(pcm+samples.load(),block,n);samples=samples+n/2;
     if(*end=='1'&&samples)stage=Ready;
    }
   }
   n=0;
   int phase=stage.load();
   if(phase==Record||phase==Drain){
    unsigned count=samples.load()-cursor;
    if(count>4096)count=4096;
    n=count*2;memcpy(block,pcm+cursor,n);cursor+=count;
    if(phase==Drain&&cursor==samples){
     memset(pcm,0,cursor*2);cursor=0;samples=0;stage=Think;phase=Think;
    }
   }
   snprintf(state,sizeof state,"%u,%d,%d",unsigned(seq),phase,int(englishVoice));
  }
 }
 if(!valid)return httpd_resp_send_err(r,HTTPD_401_UNAUTHORIZED,"link");
 httpd_resp_set_type(r,"application/octet-stream");httpd_resp_set_hdr(r,"Cache-Control","no-store");
 httpd_resp_set_hdr(r,"X-State",state);
 return httpd_resp_send(r,(const char*)block,n);
}
}
