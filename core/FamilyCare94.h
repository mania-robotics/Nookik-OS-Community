// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
#include <string.h>
namespace FC94 {
constexpr int limit=192000;
inline bool key(const char *s){
 if(strlen(s)!=32)return false;
 for(int i=0;i<32;i++)if(!(s[i]>='a'&&s[i]<='f')&&!(s[i]>='0'&&s[i]<='9'))return false;
 return true;
}
struct Prompt {
 char id[33]={};int kind=0,flags=0;
 bool decode(const char *s,int n){
  if(n!=34||s[32]<'0'||s[32]>'3'||s[33]<'0'||s[33]>'3')return false;
  char tmp[33]={};memcpy(tmp,s,32);
  if(!key(tmp))return false;
  memcpy(id,tmp,33);kind=s[32]-'0';flags=s[33]-'0';return true;
 }
};
}
