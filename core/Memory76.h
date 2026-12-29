// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Evolution75.h"
namespace Memory76 {
struct Recall {
 unsigned cursor=0;
 uint32_t last=0;
 int pick(const Evolution75::Book& b,int line,uint32_t today){
  if(!b.enabled||!b.count||!b.valid()||!Diary53::dateOK(today)||b.log[0].date>today)return -1;
  if(line==23)return int(cursor++%b.count);
  if(last>=today||(line!=27&&line!=33))return -1;
  for(int i=0;i<b.count;i++){
   const auto& c=b.log[i];
   if(c.date<today&&(line==33?c.kind<=1:c.kind==4)){
    last=today;return i;
   }
  }
  return -1;
 }
};
inline const char* phrase(unsigned k,bool english){
 static const char* const de[]={"Bei „Dein Zug“ ist meine Spiellust gewachsen.", "Unser Teamquiz hat mich neugieriger gemacht.", "Nach unserer Grußkarte hatte ich mehr Lust zu plaudern.", "Als du mich gestreichelt hast, bin ich fürsorglicher geworden.", "Dein Kitzeln hat meinen Humor geweckt.", "Als du mich gefüttert hast, wollte ich mehr Zeit mit dir verbringen."};
 static const char* const en[]={"Playing Your Turn made me more playful.", "Our team quiz made me more curious.", "Our greeting card made me want to chat more.", "When you stroked me, I grew more caring.", "Your tickles brought out my sense of humor.", "When you fed me, I wanted to spend more time with you."};
 return k<6?(english?en[k]:de[k]):"";
}
}
