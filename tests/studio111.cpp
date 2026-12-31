// SPDX-License-Identifier: MPL-2.0
#include "../core/Studio111.h"
#include <cassert>
int main(){
 studio111::Upload u;
 u.begin(42,0xfffffff0);
 assert(!u.append(1,0,"41",10));
 assert(u.append(42,0,"53343a",10));
 assert(!strcmp(u.data,"S4:"));
 assert(!u.append(42,0,"41",12));
 assert(!u.append(42,3,"41",60000));
 assert(!u.append(42,3,"00",15)&&!u.nonce);
 u.begin(7,0);
 for(unsigned i=0;i<720;++i)assert(u.append(7,i,"41",i));
 assert(!u.append(7,720,"41",999));
 studio111::Record<unsigned> r{};
 r.state=6;r.seal(5);
 assert(r.accepts(5)&&!r.accepts(4));
 ++r.state;assert(!r.accepts(5));
}
