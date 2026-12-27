// SPDX-License-Identifier: MPL-2.0
#include "core/EmotionStorage.h"
#include <cassert>
int main(){
 using namespace EmotionStorage;
 Emotion::State a{},b{};
 for(int i=0;i<=100;i++){
   a.joy=i;a.energy=100-i;a.curiosity=i/2;a.bond=11;a.sociability=50;a.attention=68;
   assert(unpack(pack(a),b));
   assert(b.joy==i&&b.energy==100-i&&b.curiosity==i/2&&b.bond==11&&b.sociability==50&&b.attention==68);
 }
 auto saved=pack(b);
 assert(!unpack(0,b)&&!unpack(saved|255,b)&&pack(b)==saved);
}
