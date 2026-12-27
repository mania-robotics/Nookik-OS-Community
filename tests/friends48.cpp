// SPDX-License-Identifier: MPL-2.0
#include "core/Friends48.h"
#include <cassert>
int main(){
 Friends48::Book book;
 auto &a=book.slots[0];
 assert(book.valid()&&!a.add(0,0)&&!a.add(7,0)&&!a.add(6,0));
 assert(a.add(1,0)&&a.add(3,0)&&a.add(6,11));
 assert(!a.add(6,10)&&!a.add(6,11)&&a.add(6,12));
 assert(a.count==4&&a.last[2]==3&&!book.slots[1].count);
 for(int i=0;i<500;i++)a.add(4,0);
 assert(a.count==255&&book.valid());
 a.last[1]=7;assert(!book.valid());
}
