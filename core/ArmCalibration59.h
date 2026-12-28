// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "ArmPort59.h"
// Offline geometry check for a future adapter. No physical transport.
// All angles use signed tenths of a degree in the joint's own reference frame.
namespace Arm59 {
struct Joint {
 int low=0,neutral=0,raised=0,high=0;
 bool valid()const{
  return low>=-3600&&high<=3600&&low<high&&neutral>=low&&neutral<=high&&
     raised>=low&&raised<=high&&neutral!=raised;
 }
 int mapPercent(uint8_t percent)const{
  return neutral+(raised-neutral)*int(percent)/100;
 }
};
struct Plan {int left=0,right=0;bool valid=false;};
struct Calibration {
 Joint left,right;
 Plan project(const Target& t,uint32_t now)const{
  if(!left.valid()||!right.valid()||!t.valid(now)||t.preview)return {};
  return {left.mapPercent(t.left),right.mapPercent(t.right),true};
 }
};
}
