// SPDX-License-Identifier: MPL-2.0
#include "QuizBank.h"
#include "Adaptive78.h"
#include <cassert>
#include <cstdio>
int main(){
 using namespace Learn78;
 constexpr int t=1800000000;
 Model m;
 int ids[5]{};
 for(int topic=0;topic<=15;topic++)for(int lvl=1;lvl<=3;lvl++){
  m.cfg.topic=topic;m.cfg.manual=lvl;
  for(int n=0;n<5;n++){
   int i=m.pick(43+n*71,1000,t,ids,n,n==0);
   assert(i>=0&&i<1000);
   if(topic)assert(i>=40&&meta[i-40][0]==topic);
   for(int a=0;a<n;a++)assert(ids[a]!=i&&(i<40||mate[i-40]!=ids[a]));
   ids[n]=i;printf("%d ",i);
  }
 }
 m.cfg=Settings{};
 for(int i=0;i<3;i++)m.cfg.answer(true);
 assert(m.cfg.level==2);
 m.cfg.answer(false);assert(m.cfg.level==1);
 m.due[42]=-(t+86400);
 assert(m.pick(42,1000,t+86399,ids,0,true)!=42);
 assert(m.pick(13,1000,t+86400,ids,0,true)==42);
 for(auto &d:m.due)d=t+2419200;
 assert(m.pick(1,1000,t+2419199,ids,0,true)==-1);
 assert(m.pick(1,40,t+2419200,ids,0,true)>=0);
}
