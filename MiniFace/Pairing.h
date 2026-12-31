// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "ScanCodes.h"
#include "WebUI.h"
namespace Companion {
bool live=false,refreshName=false;
char pin[7]={}, token[33]={};
uint32_t deadline=0;
int tries=0;
void open(){
  refreshName=true;
  snprintf(pin,sizeof(pin),"%06lu",(unsigned long)(esp_random()%1000000));
  deadline=millis()+120000; tries=5;
}
bool revoke(){
  Mic84::disable90();
  if(!storageOK||(prefs.isKey("phone44")&&!prefs.remove("phone44")))return false;
  memset(token,0,sizeof token);pin[0]=0;tries=0;
  free(Pack42::stage);Pack42::stage=nullptr;Pack42::used=0;
  return true;
}
template<size_t N> void matrix(const uint32_t (&rows)[N],int scale,int margin){
  int w=(N+margin*2)*scale;
  panel.fillRect(233-w/2,189-w/2,w,w,0xffff);
  for(unsigned y=0;y<N;y++)for(unsigned x=0;x<N;x++)
    if(rows[y]&(1u<<(N-1-x)))
      panel.fillRect(233-w/2+(x+margin)*scale,189-w/2+(y+margin)*scale,scale,scale,0);
}
}
