// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
#include "Nss.h"
#include <string.h>
struct SkillPack {
 unsigned rev=0,mask=0,minutes=0,correct=0,count=1;
 char wheel[6][13]={};
 char text[5][28]={};
 struct Extra{char line[4][28]={};unsigned answer=0;} extra[4];
 static bool number(const char*&p,unsigned&v,unsigned digits,char end){
  v=0;unsigned n=0;
  while(*p>='0'&&*p<='9'){if(++n>digits)return false;v=v*10+(*p++-'0');}
  if(!n||*p!=end)return false;
  p++;return true;
 }
 bool utf=false;
 bool field(const char*&p,char*out,unsigned max){
  unsigned n=0;
  while(*p!='|'){
   unsigned char c=*p++;
   if(n>=max||c<32||c==127)return false;
   if(c>=128){
    unsigned char b=*p;
    if(!utf||n+2>max||(c!=195&&c!=194)||b<128||b>191||
       (c==194&&(b<161||b==173)))return false;
    out[n++]=c;out[n++]=*p++;
   }else out[n++]=c;
  }
  p++;out[n]=0;return n>0;
 }
 bool parse(const char*p){
  if(!p||strlen(p)>720||(strncmp(p,"S2:",3)&&strncmp(p,"S3:",3)&&strncmp(p,"S4:",3)))return false;
  utf=p[1]=='4';bool extended=utf||p[1]=='3';
  p+=3;count=1;
  if(!number(p,rev,9,':')||!rev||!number(p,mask,3,':')||mask>(extended?511u:15u)||!nss::compatible(mask)||
    !number(p,minutes,3,':')||minutes>120||!number(p,correct,1,':')||correct>3||
    bool(mask&8)!=bool(minutes)||bool(mask&4)!=bool(correct))return false;
  if(mask&256)for(int i=0;i<6;i++)if(!field(p,wheel[i],12))return false;
  for(int i=0;i<5;i++)if(!field(p,text[i],i==1?27:17))return false;
  while(*p){
   if(count>=5||!correct)return false;
   auto &item=extra[count++-1];
   if(!number(p,item.answer,1,'|')||!item.answer||item.answer>3)return false;
   for(int i=0;i<4;i++)if(!field(p,item.line[i],i==0?27:17))return false;
  }
  return true;
 }
 const char* line(unsigned q,unsigned i)const{return q?extra[q-1].line[i]:text[i+1];}
 unsigned solution(unsigned q)const{return q?extra[q-1].answer:correct;}
};
