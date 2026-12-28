// SPDX-License-Identifier: MPL-2.0
#include "../core/Diary53.h"
#include <cassert>
int main(){
 Diary53::Book b;
 assert(b.valid()&&!b.add(20260229,0,0)&&!b.add(20261001,6,0));
 assert(b.add(20240229,0,1)&&!b.add(20240229,0,1)&&b.add(20240229,5,0));
 assert(b.days[0].level==1&&b.days[0].mask==33);
 b.days[0].star=1;
 for(int m=1;m<=3;m++)for(int i=1;i<=28;i++)assert(b.add(20260000+100*m+i,1,0)&&b.valid());
 assert(b.count==60&&b.days[59].date==20240229);
 b.erase(59);assert(b.valid()&&b.count==59&&!b.days[59].date);
 b.days[1].mask=64;assert(!b.valid());
}
