// SPDX-License-Identifier: MPL-2.0
// Called only after Companion authentication on the main loop.
namespace MomentAPI {
using namespace LocalBehavior;
int runMoment(const char* c,char *out){
 if(!strcmp(c,"enable"))return memory||save()?200:409;
 if(!strcmp(c,"clear")){
  if(prefs.isKey("moments14")&&!prefs.remove("moments14"))return 409;
  memset(&book,0,sizeof(book));memory=failed=active=false;present=true;second=0;return 200;
 }
 if(!memory)return 409;
 if(!strcmp(c,"greet")||!strcmp(c,"motion")||!strcmp(c,"noise")){
  if(speech.load()>=0)return 409;
  return signalLocal(*c=='g'?Behavior::Greeting:*c=='m'?Behavior::Motion:Behavior::Noise)?200:409;
 }
 if(!*c||!isdigit(c[1]))return 400;
 char *tail;
 unsigned long id=strtoul(c+1,&tail,10);
 if(*c=='r'){
  if(*tail||id>=book.count)return 409;
  auto &m=book.items[id];
  char hex[121]={};
  for(int i=0;i<60&&m.title[i];i++)snprintf(hex+i*2,3,"%02x",(unsigned char)m.title[i]);
  snprintf(out,320,"{\"item\":%u,\"at\":%u,\"wait\":%u,\"event\":%d,\"pose\":%d,\"star\":%d,\"hex\":\"%s\"}",m.id,m.at,m.wait,m.event,m.pose,m.star,hex);
  return 200;
 }
 for(unsigned i=0;i<book.count;i++){
  auto &m=book.items[i];if(m.id!=id)continue;
  if(*c=='t'&&*tail==':'){
   ++tail;
   if(strlen(tail)>120||strlen(tail)%2)return 400;
   char title[61]={};
   for(int j=0;*tail;j++,tail+=2){
    if(!isxdigit(tail[0])||!isxdigit(tail[1]))return 400;
    char pair[]={tail[0],tail[1],0};
    int b=strtol(pair,nullptr,16);if(b<32||b==127)return 400;
    title[j]=b;
   }
   memcpy(m.title,title,sizeof(title));
  }else if(*tail)return 400;
  else if(*c=='s'){if(!m.star&&book.stars()>=8)return 400;m.star=!m.star;}
  else if(*c=='d')book.erase(i);
  else if(*c=='p'){if(speech.load()>=0)return 409;play(m.pose,2800);return 200;}
  else return 400;
  return save()?200:409;
 }
 return 409;
}
}
