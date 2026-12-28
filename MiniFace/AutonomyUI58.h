// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Autonomy58.h"
namespace Life58 {
using namespace Autonomy58;
Record data;
int active=-1,period=-1;
uint32_t start=0,checked=0,today=0;
bool loaded=false,error=false;
void load(){
 if(loaded||!storageOK)return;
 loaded=true;
 if(!prefs.isKey("hobbies58")){data.seed=1+esp_random()%65535;return;}
 Record tmp;
 if(prefs.getBytesLength("hobbies58")==sizeof tmp&&prefs.getBytes("hobbies58",&tmp,sizeof tmp)==sizeof tmp&&tmp.valid())data=tmp;
 else error=true;
}
bool save(const Record& next){
 if(!storageOK||!next.valid()||prefs.putBytes("hobbies58",&next,sizeof next)!=sizeof next){error=true;return false;}
 data=next;error=false;return true;
}
void cancel(){
 if(active>=0&&!page)screen.fillScreen(0);
 active=-1;
}
int pick(int date,int p){
 return choose(date,p,data.seed,data.mask,data.scores,LocalBehavior::profile.trait(),
  UI::Duo::history47.favourite(),LocalBehavior::emotion.curiosity,data.previous);
}
void tick(uint32_t now,bool safe){
 load();
 if(!safe||!loaded||!data.enabled||error||now-UI::activity<90000u||LocalBehavior::emotion.energy<35){cancel();return;}
 if(active<0&&now-checked<1000)return;
 checked=now;
 auto c=UI::RhythmUI::calendar();
 if(!allowed(c.h,c.day,data.day,data.done,(now-UI::activity)/1000,LocalBehavior::emotion.energy,1)){cancel();return;}
 int p=slot(c.h);
 if(active<0){active=pick(c.day,p);today=c.day;period=p;start=now;return;}
 if(today!=c.day||period!=p||now-start>14000){cancel();return;}
 if(now-start>=12000){
  Record next=data;
  if(next.day!=today){next.day=today;next.done=0;}
  next.done|=1<<p;next.scores=finish(next.scores,active);next.previous=active;
  save(next);cancel();
 }
}
int api(const char* args,char* out){
 load();
 if(!strcmp(args,"x")){
  if(prefs.isKey("hobbies58")&&!prefs.remove("hobbies58"))return 409;
  cancel();data=Record{};data.seed=1+esp_random()%65535;error=false;
 }else if(*args){
  if(error)return 409;
  unsigned on,m;
  if(!SkillPack::number(args,on,1,'/')||!SkillPack::number(args,m,2,0)||on>1||!m||m>15)return 400;
  Record next=data;next.enabled=on;next.mask=m;
  if(!save(next))return 409;
  cancel();
 }
 auto c=UI::RhythmUI::calendar();
 snprintf(out,400,"{\"life58\":[%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d]}",data.enabled,data.mask,data.scores,
  c.day==data.day?data.done:0,active,pick(c.day,0),pick(c.day,1),pick(c.day,2),pick(c.day,3),slot(c.h),int(error));
 return 200;
}
int triangle(int t){int a=t%200;return a>100?200-a:a;}
void draw(uint32_t now){
 int t=(now-start)/40,u=triangle(t*2),x=233;
 uint16_t gold=0xfda6,green=UI::mint;
 const char* de[]={"Gärtnern","Ballspiel","Zeichnen","Sternenschau"};
 const char* en[]={"Gardening","Ball play","Sketching","Stargazing"};
 if(active==0){
  int y=367-t/5;
  panel.fillRect(230,y,6,372-y,green);
  panel.fillRoundRect(211,365,44,21,6,gold);
  for(int j=0;j<2;j++)if(t>45+60*j)panel.fillCircle(246-j*26,353-j*15,10,green);
  if(t>170){for(int j=0;j<4;j++)panel.fillCircle(x+(j==0?11:j==1?-11:0),y+(j==2?11:j==3?-11:0),9,0xfab5);panel.fillCircle(x,y,7,gold);}
  else panel.fillCircle(x,y,7,green);
 }else if(active==1){
  x=143+u*18/10;
  int b=triangle(t*6)-50,y=320+b*b/55;
  panel.fillRoundRect(x-18,382,36,4,2,green);panel.fillCircle(x,y,15,gold);panel.fillCircle(x-4,y-5,4,UI::white);
 }else if(active==2){
  const int xs[]={176,176,233,290,290,176,290,176,290},ys[]={380,333,299,333,380,380,333,333,380};
  for(int i=0;i<8&&t>=i*34;i++){
   int f=t-i*34;if(f>34)f=34;
   x=xs[i]+(xs[i+1]-xs[i])*f/34;int y=ys[i]+(ys[i+1]-ys[i])*f/34;
   panel.drawLine(xs[i],ys[i],x,y,green);if(f<34)panel.fillCircle(x,y,5,gold);
  }
 }else{
  for(int i=0;i<7;i++){
   int a=136+32*i,y=312+(i*37)%57,r=3+triangle(t*3+i*37)/14;
   panel.drawLine(a-r,y,a+r,y,gold);panel.drawLine(a,y-r,a,y+r,gold);panel.fillCircle(a,y,2,UI::white);
  }
 }
 UI::label(englishVoice?en[active]:de[active],233,408,18,green,184);
}
}
