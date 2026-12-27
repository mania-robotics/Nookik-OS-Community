// SPDX-License-Identifier: MPL-2.0
#include "core/Personality47.h"
#include <cassert>
int main(){
 using Evolution47::Memory;
 Memory a;
 assert(a.valid()&&a.favourite()==-1);
 assert(!a.finish(-1)&&!a.finish(3)&&!a.count);
 for(int i=0;i<3;i++){a.finish(i);assert(a.favourite()==-1);}
 for(int id=0;id<3;id++){
  Memory b;
  for(int n=1;n<=1000;n++){
   assert(b.finish(id)==(n%5==0));
   assert(b.valid()&&b.favourite()==(n<3?-1:id));
  }
  for(int n=0;n<10;n++)b.finish((id+1)%3);
  assert(b.favourite()==(id+1)%3);
  assert(b.recent[2]==(id+1)%3+1);
 }
 a.recent[0]=255;assert(!a.valid());
 a=Memory{};a.version=0;assert(!a.valid());
}
