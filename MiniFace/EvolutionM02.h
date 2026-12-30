// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Evolution75.h"
#include "Relationship77.h"
namespace R77 {
History history;
Ritual habits;
bool warning=false;
uint32_t nowSec(){auto t=time(nullptr);return t>=1704067200?uint32_t(t):0;}
uint32_t today(int& s){
 time_t t=nowSec();tm lt{};
 if(!t||!localtime_r(&t,&lt))return 0;
 s=slot(lt.tm_hour);
 return (t+(lt.tm_isdst>0?7200:3600))/86400;
}
template<class T> void restore(const char* key,T& data){
 if(storageOK&&prefs.getBytesLength(key)==sizeof data)prefs.getBytes(key,&data,sizeof data);
}
template<class T> bool writeData(const char* key,const T& data){
 return storageOK&&prefs.putBytes(key,&data,sizeof data)==sizeof data;
}
void reset(){
 habits=Ritual{};
 if(storageOK&&prefs.isKey("habit77"))prefs.remove("habit77");
}
void saveQuiz(){warning=!writeData("quiz77",history);}
}
namespace Evo75 {
Evolution75::Book book;
bool issue=false;
void apply(){
 uint8_t v[8];for(int i=0;i<8;i++)v[i]=book.value(i);
 Personality63::set(v);
}
void boot(bool replace=false){
 R77::restore("quiz77",R77::history);
 if(replace)R77::reset();else R77::restore("habit77",R77::habits);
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
void habit(int k){
 if(issue||!book.enabled)return;
 int s=0;auto d=R77::today(s);
 if(R77::habits.mark(d,s,k)&&!R77::writeData("habit77",R77::habits))issue=true;
}
String suggestion(){
 if(issue||!book.enabled)return "";
 int s=0;auto d=R77::today(s);
 int k=R77::habits.favourite(d,s);
 if(k<0)return "";
 const char* de[]={"Dein Zug","Teamquiz","Grußkarten","Streicheln","Kitzeln","Füttern","Quiz"};
 const char* en[]={"Your Turn","Team quiz","Greeting cards","Stroking","Tickling","Feeding","Quiz"};
 if(englishVoice)return String(en[k])+" is becoming our "+(s==0?"morning":s==1?"afternoon":"evening")+" ritual. Shall we do it again?";
 return String(de[k])+" gehört inzwischen zu unserem "+(s==0?"Vormittag":s==1?"Nachmittag":"Abend")+". Hast du wieder Lust darauf?";
}
void mark(uint32_t date,int k){
 habit(k);
 auto next=book;
 if(!issue&&next.record(date,k))commit(next);
}
int command(const char* action,char* out){
 if(*action){
  auto next=book;
  if(!strcmp(action,"reset")){
   if(prefs.isKey("evo75")&&!prefs.remove("evo75"))return 500;
   R77::reset();Personality63::set(book.base);boot();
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
