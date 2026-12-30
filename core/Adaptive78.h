// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
#include "QuizBank.h"
#include "Bank78.h"
namespace Learn78 {
struct Settings {
 uint8_t level=1,topic=0,streak=0,manual=0;
 void answer(bool ok){
  if(!ok){if(level)level--;streak=0;}
  else if(++streak>=3){if(level<2)level++;streak=0;}
 }
};
struct Model {
 Settings cfg;
 // Positive = correct until epoch, negative = retry from epoch.
 int32_t due[1000]={};
 int pick(int seed,int limit,uint32_t now,const int* used,int count,bool review)const{
  int best=-1,high=-999;
  if(now<1704067200)return -1;
  for(int j=0;j<limit;j++){
   int i=(seed+j*137)%limit;
   if(due[i]>0&&uint32_t(due[i])>now)continue;
   if(due[i]<0&&-int64_t(due[i])>now)continue;
   bool skip=false;
   for(int a=0;a<count;a++)if(i==used[a]||(i>=40&&mate[i-40]==used[a]))skip=true;
   if(skip)continue;
   int t=i<40?0:meta[i-40][0],l=i<40?1:meta[i-40][1];
   int diff=l-(cfg.manual?cfg.manual-1:cfg.level);
   int score=(review&&due[i]<0?100:0)+(cfg.topic&&cfg.topic==t?12:0)-5*(diff<0?-diff:diff);
   if(i>=40&&due[mate[i-40]]&& (due[mate[i-40]]<0||uint32_t(due[mate[i-40]])>now))score-=35;
   if(score>high){high=score;best=i;}
  }
  return best;
 }
};
}
