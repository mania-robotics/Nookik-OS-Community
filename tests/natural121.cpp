// SPDX-License-Identifier: MPL-2.0
#include "../core/Natural121.h"
#include <cassert>
int main(){
 Natural121::Gate g;
 for(int i=0;i<249;i++)assert(!g.feed(false));
 assert(g.feed(false)&&!g.valid());
 g={};for(int i=0;i<4;i++)assert(!g.feed(true));
 assert(g.valid());
 for(int i=0;i<41;i++)assert(!g.feed(false));
 assert(g.feed(false));
 g={};for(int i=0;i<599;i++)assert(!g.feed(true));
 assert(g.feed(true));
}
