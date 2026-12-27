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
unsigned lines(const String& s,unsigned i,int y,int count,int size){
 for(int row=0;row<count&&i<s.length();row++){
  unsigned start=i,space=i;int w=0;
  while(i<s.length()){
   unsigned before=i;auto ch=letter(s,i);w+=*glyph(ch,size);
   if(w>336){i=space>start?space:before;break;}
   if(ch==' ')space=i;
  }
  label(s.substring(start,i),233,y+row*(size+5),size);
 }
 return i;
}
void question(String s){
 s.replace("\n"," ");
 panel.fillCircle(233,95,34,mint);
 label("?",233,95,28,bg);
 lines(s,0,150,7,28);
 label("Zum Antworten 1x tippen",233,388,20,mint,286);
 keys[nk++]={233,233,466,466,47};
}
void tick(uint32_t,bool){} void draw(){} void act(int){}
}
