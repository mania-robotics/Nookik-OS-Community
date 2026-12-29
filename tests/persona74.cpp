#include "../core/Persona74.h"
#include <cassert>
int main(){
 Persona74::Pack pack={{95,65,82,75,98,60,90,70,3,1,25,0,29,9},14};
 assert(pack.valid());
 Emotion::State before,next;
 next.evolve(10,0,12,true,0);
 assert(pack.apply(10,before,next)==8&&next.joy==87);
 next.energy=20;assert(pack.apply(10,before,next)==0);
 pack.bytes[8]=8;assert(!pack.valid());
 pack.length=57;assert(!pack.valid());
}
