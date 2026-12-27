// SPDX-License-Identifier: MPL-2.0
#include "core/Face.h"
#include <cassert>
int main(){
 Face a,b;
 a.gaze(9,-2,0xfffffff0u); b.gaze(9,-2,0xfffffff0u);
 for(unsigned i=0;i<60000;i+=10){
  unsigned now=0xfffffff0u+i;
  a.idleLook(now,false,false);b.idleLook(now,false,false);
  assert(a.tx==b.tx&&a.ty==b.ty);
  if(i<1600)assert(a.tx==9);
 }
 a.idleLook(62000,false,true);assert(!a.tx&&!a.ty);
 a.gaze(5,2,62001);a.idleLook(62002,true,false);assert(!a.tx&&!a.ty);
}
