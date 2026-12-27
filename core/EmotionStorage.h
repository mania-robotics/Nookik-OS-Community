// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "EmotionState.h"

// One atomic NVS integer: version tag and six percentages, independent of struct layout.
namespace EmotionStorage {
inline uint64_t pack(const Emotion::State& s){
  uint64_t word=0xE601;
  const int values[]={s.joy,s.energy,s.curiosity,s.bond,s.sociability,s.attention};
  for(int v:values)word=(word<<8)|Emotion::limit(v);
  return word;
}
inline bool unpack(uint64_t word, Emotion::State& s){
  if((word>>48)!=0xE601)return false;
  int v[6];
  for(int i=5;i>=0;--i){
    v[i]=word&255;
    if(v[i]>100)return false;
    word>>=8;
  }
  s.joy=v[0];s.energy=v[1];s.curiosity=v[2];s.bond=v[3];s.sociability=v[4];s.attention=v[5];
  return true;
}
}
