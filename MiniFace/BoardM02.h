// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Runtime.h"
struct M02 final:nookik::Board{
 uint32_t nowMs() override{return millis();}
 int localHour() override{
  time_t epoch=time(nullptr);tm local{};
  return epoch>1704067200&&localtime_r(&epoch,&local)?local.tm_hour:-1;
 }
 bool load(uint64_t& w) override{
  if(!storageOK||!prefs.isKey("feelings1"))return false;
  w=prefs.getULong64("feelings1",0);return true;
 }
 bool save(uint64_t w) override{return storageOK&&prefs.putULong64("feelings1",w)==sizeof(w);}
 void rgb565(uint16_t* p,int w,int h) override{
  screen.draw16bitRGBBitmap((LCD_WIDTH-w)/2-1,(LCD_HEIGHT-h)/2-1,p,w,h);
 }
};
M02 m02;
nookik::Runtime os4(m02);
DisplayCycle& displayCycle=os4.rotation;
