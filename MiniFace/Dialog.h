// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Conversation55.h"
// Local dialog policy. Low byte = response, next = expression, third = pending question.
namespace Dialog17 {
enum Intent { Unknown, Hello, Feeling, Name, Hobby, Sad, Happy, Idea, Yes, No, Bye, Time, Thanks, Help };
inline int decide(int intent,int pending,int energy,int joy,int trait){
 int answer=Conversation55::step(intent,pending,energy,joy,trait);
 if(answer>=0)return answer;
 int reply=intent,pose=3,next=0;
 switch(intent){
 case Hello:pose=1;next=1;break;
 case Feeling:reply=energy<25?14:joy>=70?15:16;pose=reply==14?7:reply==15?1:3;break;
 case Sad:pose=6;next=2;break;
 case Happy:pose=4;next=1;break;
 case Yes:if(pending==2){reply=17;pose=5;break;}
          if(pending!=1){reply=0;break;}
          // fall through
 case Idea:reply=18+(trait>=0&&trait<=3?trait:0);pose=2;break;
 case No:reply=pending?9:0;pose=1;break;
 case Thanks:case Bye:pose=2;break;
 case Name:case Hobby:case Time:case Help:break;
 default:reply=0;
 }
 return reply|(pose<<8)|(next<<16);
}
}
