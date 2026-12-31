// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Studio111.h"
namespace LocalStudio111 {
studio111::Upload staging;
bool active=false,loaded=false;
unsigned version=0;
void sync(){
 if(!storageOK)return;
 if(SocialLink::paired){
  if(active){MiniSkills::reset();MiniSkills::pack=SkillPack{};MiniSkills::local111=false;MiniSkills::restore();active=false;if(page==23)page=0;}
  loaded=false;if(staging.nonce)staging.clear();return;
 }
 if(loaded)return;
 loaded=true;
 auto text=prefs.getString("studio111","");
 SkillPack p;
 if(p.parse(text.c_str())){MiniSkills::pack=p;MiniSkills::local111=true;active=true;version=p.rev;}
}
int request(const char *arg,char *out){
 sync();
 if(!storageOK||SocialLink::paired||Net::ota||page==23||(!active&&MiniSkills::pack.mask))return 409;
 if(!strcmp(arg,"begin")){
  staging.begin(esp_random()|1u,millis());
  snprintf(out,400,"{\"nonce\":%u,\"version\":%u,\"mask\":%u}",staging.nonce,version,MiniSkills::pack.mask);return 200;
 }
 unsigned token=0,offset=0;int pos=0;
 if(sscanf(arg,"%u:%u:%n",&token,&offset,&pos)!=2||pos<=0||!staging.live(token,millis()))return 409;
 auto body=arg+pos;
 if(!strcmp(body,"commit")){
  SkillPack next;
  if(staging.used!=offset||strncmp(staging.data,"S4:",3)||!next.parse(staging.data)||next.rev<=version||next.rev>999999999u)return 400;
  if((next.mask!=4&&next.mask!=8&&next.mask!=256)||next.count!=1)return 400;
  if(prefs.putString("studio111",staging.data)!=staging.used)return 409;
  MiniSkills::reset();MiniSkills::pack=next;MiniSkills::rotate&=next.mask;
  version=next.rev;MiniSkills::local111=true;active=true;staging.clear();
  snprintf(out,400,"{\"version\":%u,\"mask\":%u}",version,next.mask);return 200;
 }
 if(!staging.append(token,offset,body,millis()))return 400;
 snprintf(out,400,"{\"offset\":%u}",staging.used);return 200;
}
}
