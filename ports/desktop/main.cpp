// SPDX-License-Identifier: MPL-2.0
#include "Runtime.h"
#include "Face.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
// Portable, deterministic reference port: convert a 400x300 frame to 240x180 PPM.
struct Desktop final:nookik::Board{
 uint32_t clock=0;
 uint64_t word=0;
 uint32_t nowMs() override{return clock;}
 int localHour() override{return 12;}
 bool load(uint64_t& w) override{w=word;return word!=0;}
 bool save(uint64_t w) override{word=w;return true;}
 void rgb565(uint16_t* p,int w,int h) override{
  printf("P6\n240 180\n255\n");
  for(int y=0;y<180;y++)for(int x=0;x<240;x++){
   auto pixel=p[(y*h/180)*w+x*w/240];
   putchar((pixel>>11)*255/31);putchar(((pixel>>5)&63)*255/63);putchar((pixel&31)*255/31);
  }
 }
};
int main(int argc,char** argv){
 Desktop d;nookik::Runtime os(d);os.begin();
 for(int i=1;i<argc;i++){
  if(!strcmp(argv[i],"stroke"))os.input(9,true,0);
  else if(!strcmp(argv[i],"tickle"))os.input(10,true,0);
  else if(!strcmp(argv[i],"wait")){d.clock+=300000;os.advance(true,0);}
  else return 2;
 }
 static uint16_t pixels[Face::W*Face::H];Face face;face.buf=pixels;
 d.clock+=900;os.render(face,-1,os.emotion.expression(true));return ferror(stdout)?1:0;
}
