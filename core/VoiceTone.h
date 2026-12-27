// SPDX-License-Identifier: MPL-2.0
#pragma once
// Row in the generated voice bank, or -1 for the original neutral clip.
constexpr int voiceToneIndex(int pose){
  return pose==1 ? 0 : pose==3 ? 1 : pose==7 ? 2 : pose==6 ? 3 : -1;
}

constexpr int phraseRow(int tone,bool english){
  return english ? (tone<0 ? 8 : tone+4) : tone;
}
struct ReactionGate {
  int previous=-2;
  unsigned last=0;
  int enter(int tone,unsigned now,bool allowed){
    if(previous==tone)return -1;
    bool initial=previous==-2;
    previous=tone;
    if(initial||tone<0||!allowed||now-last<60000u)return -1;
    last=now;
    return tone;
  }
};
