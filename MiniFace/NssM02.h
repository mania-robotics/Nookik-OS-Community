// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Nss.h"
// The UI owns activity. This read-only integration cannot inject actions.
namespace NssM02 {
nss::Monitor monitor;
void observe(bool clockNow,bool weatherNow,bool feelingsNow,bool interrupted){
 int i=-1;
 if(!page)i=clockNow?1:weatherNow?3:feelingsNow?4:0;
 if(page==18)i=2;
 if(page==16)i=3;
 if(page==17)i=4;
 if(page==34)i=5;
 if(page==47){
  const auto stage=UI::Duo::s.stage;
  i=stage==Together46::Home?6:stage<=Together46::Matched?16:stage<=Together46::Result?17:18;
 }
 if(page==23&&MiniSkills::selected>=0&&MiniSkills::selected<9)i=7+MiniSkills::selected;
 const nss::Profile p{nss::m02Caps,nss::Weather|nss::Postcode|nss::News|nss::EmotionRead|nss::Expression,uint16_t(MiniSkills::pack.mask)};
 bool random=!page?displayCycle.running:page==18?UI::Play::automatic:page==23?MiniSkills::passive:page==34&&UI::News35::passive;
 static bool prior=false;
 if(prior&&(interrupted||page!=23))MiniSkills::save111();
 prior=page==23&&!interrupted&&!MiniSkills::passive;
 monitor.update(i,p,random?nss::Random:nss::Touch,interrupted);
}
int status(const char *arg,char *out){
 const auto &j=monitor.current;
 if(!strcmp(arg,"status")){
  snprintf(out,400,"{\"nss\":\"1.0\",\"count\":%u,\"installed\":%u,\"index\":%u,\"state\":%u,\"goal\":%lu}",nss::count,MiniSkills::pack.mask,unsigned(j.index),unsigned(j.state),(unsigned long)j.goal);
  return 200;
 }
 if(*arg<'0'||*arg>'9'||strlen(arg)>2)return 400;
 unsigned i=0;
 while(*arg){if(*arg<'0'||*arg>'9')return 400;i=i*10+(*arg++-'0');}
 if(i>=nss::count)return 400;
 auto &m=nss::modules[i];
 snprintf(out,400,"{\"id\":\"%s\",\"requires\":%u,\"optional\":%u,\"permissions\":%u,\"triggers\":%u,\"bit\":%u}",m.id,unsigned(m.required),unsigned(m.optional),unsigned(m.permissions),unsigned(m.triggers),unsigned(m.bit));
 return 200;
}
}
