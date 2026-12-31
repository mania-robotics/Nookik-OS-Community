// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <time.h>

namespace ClockFace {
bool enabled=false;
bool valid=false;
void syncTime(){
  static bool started=false;
  if(Net::online && !started){
    configTzTime("CET-1CEST,M3.5.0/2,M10.5.0/3","de.pool.ntp.org","time.cloudflare.com");
    started=true;
  }
  valid=time(nullptr)>1704067200;
}

void draw(uint32_t now){
  using namespace UI;
  time_t epoch=time(nullptr);
  tm t{};
  localtime_r(&epoch,&t);
  panel.setRotation(face.turns);
  char date[24]={};
  if(valid){
    const char* days[]={"So","Mo","Di","Mi","Do","Fr","Sa"};

    snprintf(date,sizeof(date),"%s  %02d.%02d.",localText(days[t.tm_wday]),t.tm_mday,t.tm_mon+1);
  }
  float bob=sinf(now*.002f);
  MiniDisplay::Frame frame{panel.getFramebuffer(),int(face.turns),nullptr,0,-1};
  frame.clockFace(t.tm_hour,t.tm_min,t.tm_sec,int(4*bob),int(7*bob),date,valid,Net::online,Inbox::icon);
  if(Inbox::icon)Inbox::envelope();
  Mic84::badge90();panel.flush();
}
}
