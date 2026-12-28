// SPDX-License-Identifier: MPL-2.0
#include "../core/ArmCalibration59.h"
#include <cassert>
int main(){
 using namespace Arm59;
 Calibration c;
 Target t{100,50,50,4,false};
 assert(!c.project(t,110).valid);
 // Synthetic mirrored joints only. These numbers are not a hardware profile.
 c.left={-300,0,200,300};c.right={-500,50,-150,100};
 auto p=c.project(t,110);assert(p.valid&&p.left==100&&p.right==-50);
 for(unsigned i=0;i<=100;i++){
  t.left=t.right=i;p=c.project(t,111);
  assert(p.valid&&p.left>=0&&p.left<=200&&p.right>=-150&&p.right<=50);
 }
 assert(!c.project(t,251).valid);
 t.preview=true;assert(!c.project(t,125).valid);
 t.preview=false;t.right=101;assert(!c.project(t,110).valid);
 t.right=50;c.left.raised=301;assert(!c.project(t,110).valid);
}
