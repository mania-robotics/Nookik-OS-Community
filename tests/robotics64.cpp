// SPDX-License-Identifier: MPL-2.0
#include "../core/Robotics64.h"
#include <cassert>
int main(){
 using namespace Robotics64;
 Session s;
 assert(!s.live(1));
 strcpy(s.key,"0123456789abcdef0123456789abcdef");
 s.start=0xfffffff0;
 assert(s.allows(s.key,25)&&!s.allows("",25)&&!s.allows("0123456789abcdef0123456789abcde0",25));
 assert(!s.accept(25,true));
 s.grants=Events;
 assert(!s.accept(25,false)&&s.accept(25,true));
 assert(!s.accept(3024,true)&&s.accept(3025,true));
 assert(!s.live(s.start+ttl));
 assert(cue("person_seen")==4&&cue("wave_seen")==1&&cue("sound_heard")==5&&!cue("move"));
 s.clear();assert(!s.live(40)&&!s.grants);
}
