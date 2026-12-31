// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
#include <string.h>
namespace studio111 {
// Untrusted input is staged separately. Nothing is executed from the wire.
struct Upload {
 char data[721]{};
 unsigned used=0,nonce=0;
 uint32_t since=0;
 void clear(){memset(data,0,sizeof data);nonce=used=since=0;}
 void begin(unsigned token,uint32_t now){clear();nonce=token;since=now;}
 bool live(unsigned token,uint32_t now)const{return token&&token==nonce&&now-since<60000;}
 static int digit(char c){return c>='0'&&c<='9'?c-'0':c>='a'&&c<='f'?c-'a'+10:-1;}
 bool append(unsigned token,unsigned offset,const char *hex,uint32_t now){
  if(!live(token,now)||offset!=used)return false;
  unsigned n=strlen(hex);
  if(!n||n%2||n>144||used+n/2>720)return false;
  for(unsigned i=0;i<n;i+=2){
    int a=digit(hex[i]),b=digit(hex[i+1]);
    if(a<0||b<0||!(a||b)){clear();return false;}
    data[used++]=char(a*16+b);
  }
  return true;
 }
};
inline uint32_t stamp(const void *p,unsigned n){
 auto data=static_cast<const unsigned char*>(p);uint32_t h=2166136261u;
 while(n--)h=(h^*data++)*16777619u;
 return h;
}
template<class T> struct Record {
 uint32_t binding;
 T state;
 uint32_t checksum;
 void seal(unsigned context){binding=context;checksum=stamp(&state,sizeof state)^binding;}
 bool accepts(unsigned context)const{return binding==context&&checksum==(stamp(&state,sizeof state)^binding);}
};
}
