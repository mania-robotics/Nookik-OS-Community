// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Evolution75.h"
namespace Evo75 {
Evolution75::Book book;
bool issue=false;
void apply(){
 uint8_t v[8];for(int i=0;i<8;i++)v[i]=book.value(i);
 Personality63::set(v);
}
void boot(bool replace=false){
 Evolution75::Book fresh;
 memcpy(fresh.base,Personality63::values(),8);
 book=fresh;issue=false;
 if(storageOK&&prefs.isKey("evo75")){
  Evolution75::Book old;
  if(!replace&&prefs.getBytesLength("evo75")==sizeof old&&prefs.getBytes("evo75",&old,sizeof old)==sizeof old&&old.valid()&&!memcmp(old.base,fresh.base,8))
    book=old;
  else if(replace)issue=!prefs.remove("evo75");
  else issue=true;
 }
 apply();
}
bool commit(const Evolution75::Book& next){
 if(!storageOK||!next.valid()||prefs.putBytes("evo75",&next,sizeof next)!=sizeof next){issue=true;return false;}
 book=next;apply();issue=false;return true;
}
void mark(uint32_t date,int k){
 auto next=book;
 if(!issue&&next.record(date,k))commit(next);
}
int command(const char* action,char* out){
 if(*action){
  auto next=book;
  if(!strcmp(action,"reset")){
   if(prefs.isKey("evo75")&&!prefs.remove("evo75"))return 500;
   Personality63::set(book.base);boot();
  }else{
   if(issue)return 409;
   if(!strcmp(action,"on"))next.enabled=1;
   else if(!strcmp(action,"off"))next.enabled=0;
   else if(!strcmp(action,"5")||!strcmp(action,"10")||!strcmp(action,"20"))next.limit=atoi(action);
   else return 400;
   if(!commit(next))return 500;
  }
 }
 int n=snprintf(out,400,"{\"evo75\":[%u,%u,%u",book.enabled,book.limit,issue);
 for(int i=0;i<8;i++)n+=snprintf(out+n,400-n,",%u,%d",book.base[i],book.value(i));
 for(int i=0;i<book.count;i++){
  const auto& c=book.log[i];
  n+=snprintf(out+n,400-n,",%lu,%u,%u,%u",(unsigned long)c.date,c.kind,c.from,c.to);
 }
 strcpy(out+n,"]}");return 200;
}
}
