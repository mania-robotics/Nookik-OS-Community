// SPDX-License-Identifier: MPL-2.0
#pragma once
namespace Bulletin36 {
String wire,id,body;
std::atomic<int> stage{0};
uint32_t due=0,expires=0;
bool resumeCycle=false;
uint32_t elapsed=0;
int prior=0;
unsigned offset=0,next=0;
unsigned lines(const String& s,unsigned i,int y,int count,int size,int* measured=nullptr){
 for(int row=0;row<count&&i<s.length();row++){
  unsigned start=i,space=i;int w=0;
  while(i<s.length()){
   unsigned before=i;auto ch=letter(s,i);w+=*glyph(ch,size);
   if(w>336){i=space>start?space:before;break;}
   if(ch==' ')space=i;
  }
  if(measured){++*measured;continue;}
  label(s.substring(start,i),233,y+row*(size+5),size);
 }
 return i;
}
uint32_t boxStart=0,boxFrame=0;
bool animateBox(bool active,uint32_t now){
 static bool running=false;
 if(active&&!running)boxStart=boxFrame=now;
 running=active;
 if(!active||now-boxFrame<50)return false;
 boxFrame=now;
 return true;
}
float easeBox(float x){
 x=x<0?0:x>1?1:x;
 return x*x*(3-2*x);
}
void mysteryBox(uint32_t ms){
 // Orthographic turn, hinged lid, then a short bounce.
 float t=(ms%4600)/1000.f;
 float angle=4.712389f*easeBox(t/1.45f);
 float lid=1.96f*(easeBox((t-1.45f)/.48f)-easeBox((t-3.63f)/.49f));
 float rise=easeBox((t-1.8f)/.48f)-easeBox((t-3.14f)/.44f);
 int y=76+int(9*rise);
 if(rise>0){
   label("?",233,y+18-int(61*rise+5*sinf(rise*3.14159f)),28,0xff29);
   for(int x:{201,265}){
     int r=int(5*rise);
     panel.drawFastHLine(x-r,45,2*r+1,0xff29);
     panel.drawFastVLine(x,45-r,2*r+1,0xff29);
   }
 }
 int half=int(28*(fabsf(cosf(angle))+fabsf(sinf(angle)))+.5f);
 for(int i=0;i<4;i++){
   float a=angle+i*1.57079633f;
   float c=cosf(a),s=sinf(a);
   if(c<=0)continue;
   int x=233+int(roundf(28*(s-c))),w=int(roundf(28*(s+c)))-x+233;
   if(w<1)continue;
   panel.fillRoundRect(x,y,w,50,w>6?3:0,mix(0x1291,0x2597,int(c*15)));
   if(w>=29)label("?",x+w/2,y+25,28,white);
 }
 int x=233-half-2,dx=roundf((2*half+4)*cosf(lid)),dy=-roundf((2*half+4)*sinf(lid));
 for(int j=0;j<10;j++){
   int u=x+roundf(j*sinf(lid)),v=y-roundf(j*cosf(lid));
   panel.drawLine(u,v,u+dx,v+dy,mint);
   panel.drawLine(u+1,v,u+dx+1,v+dy,mint);
 }
}
void question(String s){
 s.replace("\n"," ");
 mysteryBox(millis()-boxStart);
 int rows=0,size=28;
 if(lines(s,0,0,5,size,&rows)<s.length()){
   rows=0;size=20;
   lines(s,0,0,7,size,&rows);
 }
 lines(s,0,233-(rows-1)*(size+5)/2,rows,size);
 label("Zum Antworten 1x tippen",233,388,20,mint,310);
 keys[nk++]={233,233,466,466,47};
}
void tick(uint32_t,bool){} void draw(){} void act(int){}
}
