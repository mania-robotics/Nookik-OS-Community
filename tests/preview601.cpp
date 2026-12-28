// SPDX-License-Identifier: MPL-2.0
#include "../core/Face.h"
#include <cassert>
#include <cstdio>
static uint16_t a[Face::W*Face::H], b[Face::W*Face::H];
int main(){
 for(int gesture=1;gesture<=9;++gesture){
  Face live,control;live.buf=a;control.buf=b;
  live.body.play(gesture,1000,true);
  int changed=0,peak=0;
  for(unsigned ms=0;ms<Body59::duration(gesture);ms+=40){
   live.body.step(1000+ms,2,0,0,0,true);
   live.frame(1000+ms,-1,0);control.frame(1000+ms,-1,0);
   int diff=0;
   for(int i=0;i<Face::W*Face::H;++i)diff+=a[i]!=b[i];
   if(diff>peak)peak=diff;
   if(diff>1000)++changed;
   if(gesture==3&&ms==880){assert(live.p[0]<.1f&&live.p[5]>1.2f);}
  }
  printf("gesture %d: %d changed frames, peak %d pixels\n",gesture,changed,peak);
  assert(changed>10);
  live.body.step(9000,2,0,0,0,true);
  assert(!live.body.kind&&live.index==0);
 }
}
