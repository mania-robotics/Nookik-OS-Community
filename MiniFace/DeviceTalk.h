// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Dialog.h"
// Only called by the authenticated local companion. No raw chat history.
namespace DeviceTalk {
int pose=-1;
uint32_t until=0;
bool voicing=false;
int current(uint32_t now){
  if(voicing && speech.load()<0)voicing=false;
  if(!voicing && int32_t(now-until)>=0)pose=-1;
  return pose;
}
String response(int id,const String &detail){
  switch(id){
    case 1:return String(localText("Hallo"))+(detail.length()?" "+detail:String(""))+localText("! Lust auf eine kleine Idee?");
    case 3:return detail.length()?localText("Du heißt ")+detail+".":String(localText("Trage deinen Namen unter Mein Gesprächsprofil ein."));
    case 4:return detail.length()?localText("Dein Hobby ist ")+detail+".":String(localText("Welches Hobby hast du? Trag es im Gesprächsprofil ein."));
    case 5:return localText("Das klingt schwer. Möchtest du einen Moment mit mir durchatmen?");
    case 6:return localText("Wie schön! Hast du Lust auf eine gemeinsame Idee?");
    case 9:return localText("In Ordnung. Ich bin hier.");
    case 10:return localText("Bis bald!");
    case 11:{
      time_t t=time(nullptr);tm local{};
      if(t<1704067200||!localtime_r(&t,&local))return localText("Meine Uhr wird noch gestellt.");
      char buf[40];snprintf(buf,sizeof(buf),localText("Es ist %d Uhr %02d."),local.tm_hour,local.tm_min);return buf;
    }
    case 12:return localText("Sehr gerne!");
    case 13:return localText("Frag nach meiner Stimmung oder der Uhrzeit. Oder erzähl mir, wie es dir geht.");
    case 14:return localText("Ich bin etwas müde. Zeit für eine Pause.");
    case 15:return localText("Ich bin richtig gut gelaunt!");
    case 16:return localText("Mir geht es gut. Ich bin neugierig auf deinen Tag.");
    case 17:return localText("Lass uns kurz still sein. Atme in deinem eigenen Tempo.");
    case 18:return detail.length()?localText("Wie wäre es mit fünf Minuten für ")+detail+"?":String(localText("Zeichne meinen Gesichtsausdruck mit drei Strichen."));
    case 19:return localText("Kannst du mein Zwinkern nachmachen?");
    case 20:return localText("Finde etwas in deiner Nähe, das genauso rund ist wie mein Display.");
    case 21:return localText("Lausche für zehn Sekunden. Welches Geräusch ist am leisesten?");
    default:return localText("Das habe ich noch nicht verstanden. Frag mich nach einer Idee oder sag Hilfe.");
  }
}
int answer(const char* c,char *out){
  // Two decimal intent digits, pending question, voice flag, optional UTF-8 hex.
  size_t len=strlen(c);
  if(len<4||len>132||len%2||!isdigit(c[0])||!isdigit(c[1])||
     c[2]<'0'||c[2]>'2'||(c[3]!='0'&&c[3]!='1'))return 400;
  int intent=(c[0]-'0')*10+c[1]-'0';
  if(intent>Dialog17::Help)return 400;
  if(speech.load()>=0||greetingPending||SocialMood::visible)return 409;
  String detail;
  for(size_t i=4;i<len;i+=2){
    if(!isxdigit(c[i])||!isxdigit(c[i+1]))return 400;
    char pair[]={c[i],c[i+1],0};int v=strtol(pair,nullptr,16);
    if(v<32||v==127||v==34||v==92)return 400;
    detail+=(char)v;
  }
  int values[6];LocalBehavior::readFeelings(values);
  int result=Dialog17::decide(intent,c[2]-'0',values[1],values[0],LocalBehavior::profile.trait());
  String text=response(result&255,detail);
  pose=(result>>8)&255;until=millis()+4200;
  UI::activity=millis();
  voicing=!englishVoice&&c[3]=='1'&&speaker&&volumePct.load()&&FeedBank::ready.load()&&NoticeVoice::letterAudio(text);
  if(voicing){
    stopVoice=false;audioError=false;NoticeVoice::active=true;speech=0;xTaskNotifyGive(speaker);
  }
  snprintf(out,416,"{\"answer\":\"%s\",\"next\":%d,\"pose\":%d,\"spoken\":%d}",text.c_str(),result>>16,pose,voicing);
  return 200;
}
}
