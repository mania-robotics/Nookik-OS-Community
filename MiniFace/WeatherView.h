// SPDX-License-Identifier: MPL-2.0
#pragma once
// Included inside UI, after the display primitives.
void weatherView(uint32_t now,bool automatic=false){
  using namespace Weather;
  const char* names[]={"Sonnig","Klare Nacht","Heiter","Wolkige Nacht","Bewölkt",
                       "Regen","Schnee","Gewitter","Nebel","Windig","Schneeregen"};
  bool ok=Net::online && SocialLink::paired && state==Available && time(nullptr)-stamp<=7200;
  int k=ok?kind:4;
  bool night=k==1||k==3;
  float t=(now%60000)*.001f;
  int x=233+int(5*sinf(2*t)),y=155+int(5*cosf(2*t));
  label(ok?names[k]:"Wetter",233,58,28,white);
  if(k<=3){
    int cx=k>=2?x+51:x,cy=k>=2?y-31:y,r=k>=2?36:62;
    if(night){
      panel.fillCircle(cx,cy,r,0xffcf);
      for(int i=0;i<6;i++)panel.fillCircle(105+i*49,94+(i%3)*15,2+int(1.7f*sinf(t*3+i)),white);
    }else{
      for(int i=0;i<12;i++){
        float a=t*.22f+i*.523599f;
        panel.fillCircle(cx+int((r+13)*cosf(a)),cy+int((r+13)*sinf(a)),4,0xfd45);
      }
      panel.fillCircle(cx,cy,r,0xff09);
    }
  }
  if(k>=2){
    uint16_t c=k==7?0x9d9f:0xdfff;
    panel.fillCircle(x-48,y+4,37,c);panel.fillCircle(x-6,y-16,48,c);
    panel.fillCircle(x+43,y,40,c);
    panel.fillRoundRect(x-79,y-4,158,46,22,c);
  }
  for(int s:{-1,1}){
    int ex=x+25*s;
    panel.fillCircle(ex+9*s,y+14,ok && tenths>=250?9:6,ok && tenths<=0?0x5d5f:0xfcb7);
    if(now%3400<200)panel.fillRoundRect(ex-10,y-4,20,5,2,bg);
    else{
      panel.fillRoundRect(ex-12,y-20,24,31,12,0x06dc);
      panel.fillRoundRect(ex-9,y-17,18,25,9,bg);
      panel.fillCircle(ex+4,y-11,4,white);
    }
  }
  for(int i=-10;i<=10;i++)panel.fillCircle(x+i,y+19-i*i/18,2,bg);
  if(k==5||k==6||k==10)for(int i=0;i<7;i++){
    int v=(now/(k==6?24:12)+i*17)%42;
    int a=x-63+i*21+int(4*sinf(t*4+i)),b=y+51+v;
    if(k==6||(k==10&&i%2)){
      panel.fillCircle(a,b,3,white);panel.drawFastHLine(a-5,b,11,white);panel.drawFastVLine(a,b-5,11,white);
    }else panel.fillRoundRect(a,b,5,10,2,0x36ff);
  }
  if(k==7){
    panel.fillTriangle(x,y+47,x-14,y+74,x+12,y+65,0xff09);
    panel.fillTriangle(x-6,y+66,x+13,y+64,x-9,y+94,0xff09);
  }
  if(k==8||k==9)for(int i=0;i<3;i++)
    panel.fillRoundRect(x-60+int(18*sinf(t*(k==8?1:4)+i)),y+52+i*12,120-i*15,4,2,muted);
  if(ok){
    String temp=String(tenths/10.0f,1);temp.replace('.',',');
    label(temp+" °C",233,274,28,tenths>=250?0xff09:tenths<=0?0x65ff:mint);
    time_t ts=stamp; tm lt{};localtime_r(&ts,&lt);
    char text[48];snprintf(text,sizeof(text),"DWD / Bright Sky  %02d:%02d",lt.tm_hour,lt.tm_min);
    if(hasRange()){
      auto daily=[](int value){
        String n=String(value/10.0f,1);n.replace('.',',');return n+"°";
      };
      panel.fillRoundRect(79,296,149,43,20,0x1149);
      panel.fillRoundRect(238,296,149,43,20,0x4146);
      label(localText("Tief ")+daily(low),153,317,20,0x75ff,140);
      label(localText("Hoch ")+daily(high),312,317,20,0xff09,140);
    }
    if(automatic && Inbox::icon)label("DWD / Bright Sky",233,427,20,muted,200);else label(text,233,359,20,muted);
  }else{
    label(!Net::online?"WLAN verbinden":!SocialLink::paired?"Social koppeln":
          state==Missing?"PLZ in Social eintragen":state==Waiting?"Wetter wird geladen":"Wetter nicht verfügbar",233,284,20,mint);
    label(state==Missing?"Profil / Wetter":"DWD / Bright Sky",233,325,20,muted);
  }
  if(!automatic)back(405);
}
