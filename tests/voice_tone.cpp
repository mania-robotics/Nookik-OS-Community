// SPDX-License-Identifier: MPL-2.0
#include "core/EmotionState.h"
#include "core/VoiceTone.h"
#include <cassert>
int main(){
  Emotion::State state{};
  auto tone=[&](){return voiceToneIndex(state.expression(true));};
  assert(tone()==-1);
  state.curiosity=78; assert(tone()==1);
  state.joy=78; assert(tone()==0);
  state.joy=30; assert(tone()==3);
  state.energy=22; assert(tone()==2);
  state.energy=8; assert(tone()==-1);
  assert(voiceToneIndex(state.expression(false))==-1);
  assert(phraseRow(-1,true)==8 && phraseRow(-1,false)==-1);
  for(int n=0;n<4;++n)assert(phraseRow(n,true)==n+4 && phraseRow(n,false)==n);
  ReactionGate gate;
  assert(gate.enter(0,100,true)==-1);
  assert(gate.enter(1,60001,true)==1);
  assert(gate.enter(2,61000,true)==-1);
  assert(gate.enter(3,130000,false)==-1);
  assert(gate.enter(3,130001,true)==-1);
  assert(gate.enter(0,130002,true)==0);
}
