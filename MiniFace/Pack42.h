// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <Preferences.h>
#include <mbedtls/sha256.h>
namespace Pack42 {
constexpr size_t limit=12288;
static uint8_t *live=nullptr,*stage=nullptr;
static size_t used=0,bytes=0;
static bool active=false;
static uint16_t positions[packWords+200];
static Quiz::Card bank[40];
inline const char* text(int i,const char* fallback){
 return active&&positions[i]?reinterpret_cast<const char*>(live+positions[i]):fallback;
}
inline bool valid(uint8_t* b,size_t n,bool index){
 if(!b||n<50||n>limit||memcmp(b,packSchema,16)||b[16]<'a'||b[16]>'z'||b[17]<'a'||b[17]>'z')return false;
 uint8_t digest[32];
 if(mbedtls_sha256(b,n-32,digest,0)||memcmp(digest,b+n-32,32))return false;
 size_t pos=18;
 for(unsigned i=0;i<packWords+200;i++){
  size_t start=pos;
  while(pos<n-32&&b[pos]){
   auto ch=b[pos++];
   if((ch<32&&!(ch==10&&i>=packWords))||ch=='<'||ch=='&'||ch=='%'||ch=='"'||ch=='\\'||pos-start>400)return false;
   if(ch>=128){
    if((ch!=194&&ch!=195)||pos>=n-32||b[pos]<128||b[pos]>191)return false;
    pos++;
   }
  }
  if(pos>=n-32)return false;
  if(i>=packWords&&(i-packWords)%5==1&&pos>start){
   int lines=1;for(size_t j=start;j<pos;j++)if(b[j]==10)lines++;
   if(lines>3)return false;
  }
  if(index)positions[i]=pos>start?start:0;
  pos++;
 }
 return pos==n-32;
}
inline void select(bool on){
 active=on&&live;
 for(int i=0;i<40;i++){
  auto &c=bank[i];c=Quiz::englishCards[i];
  int k=packWords+i*5;
  c.cat=text(k,c.cat);c.text=text(k+1,c.text);
  for(int j=0;j<3;j++)c.opts[j]=text(k+2+j,c.opts[j]);
 }
}
inline void boot(Preferences& p){
 size_t n=p.getBytesLength("lang42");
 if(n&&n<=limit){
  auto buf=(uint8_t*)ps_malloc(n);
  if(buf&&p.getBytes("lang42",buf,n)==n&&valid(buf,n,true)){live=buf;bytes=n;}
  else free(buf);
 }
 select(p.getBool("use42",false));
}
inline int command(const char* c,Preferences& p,char* out){
 if(!strcmp(c,"info")){
  snprintf(out,400,"{\"code\":\"%c%c\",\"active\":%d,\"size\":%u}",live?live[16]:'-',live?live[17]:'-',active,(unsigned)bytes);return 200;
 }
 if(!strncmp(c,"read",4)&&live){
  unsigned at;
  if(sscanf(c+4,"%4x",&at)!=1||at>=bytes)return 400;
  strcpy(out,"{\"hex\":\"");unsigned i=0;
  for(;at+i<bytes&&i<190;i++)snprintf(out+8+i*2,3,"%02x",live[at+i]);
  strcpy(out+8+i*2,"\"}");return 200;
 }
 if(!strcmp(c,"begin")){
  free(stage);stage=(uint8_t*)ps_malloc(limit);used=0;return stage?200:409;
 }
 if(!strncmp(c,"add",3)){
  unsigned at=0;int len=strlen(c);
  if(!stage||len<10||c[7]!=':'||(len-8)%2||sscanf(c+3,"%4x",&at)!=1||at!=used||used+(len-8)/2>limit)return 400;
  for(int i=8;i<len;i+=2){
   if(!isxdigit(c[i])||!isxdigit(c[i+1]))return 400;
   unsigned v;if(sscanf(c+i,"%2x",&v)!=1)return 400;stage[used++]=v;
  }
  return 200;
 }
 if(!strcmp(c,"save")){
  if(!valid(stage,used,false))return 400;
  if(p.putBytes("lang42",stage,used)!=used)return 409;
  free(live);live=stage;stage=nullptr;bytes=used;valid(live,bytes,true);select(active);return 200;
 }
 if(!strcmp(c,"remove")){
  if(active||!p.remove("lang42"))return 409;
  free(live);live=nullptr;bytes=0;return 200;
 }
 return 400;
}
}
