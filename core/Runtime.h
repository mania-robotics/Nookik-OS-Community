// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "EmotionStorage.h"
#include "Persona74.h"
#include "DisplayCycle.h"
namespace nookik {
struct Board {
 virtual uint32_t nowMs()=0;
 virtual int localHour()=0;
 virtual bool load(uint64_t&)=0;
 virtual bool save(uint64_t)=0;
 // The port owns scaling, orientation and offsets. Pixels are borrowed.
 virtual void rgb565(uint16_t* pixels,int width,int height)=0;
 virtual ~Board()=default;
};
struct ExtensionV1 {
 static constexpr unsigned version=1;
 virtual void service(){}
 virtual unsigned api() const=0;
 // A nonblocking implementation returns zero or a greeting type 1..4.
 virtual unsigned poll(uint32_t now)=0;
 virtual void accepted()=0;
 virtual ~ExtensionV1()=default;
};
struct Runtime {
 Board& board;
 Emotion::State emotion;
 DisplayCycle rotation;
 uint32_t updated=0;
 uint64_t persisted=0;
 ExtensionV1* extension=nullptr;
 explicit Runtime(Board& b):board(b){}
 bool begin(){
  updated=board.nowMs();uint64_t w=0;
  if(!board.load(w))return true;
  if(!EmotionStorage::unpack(w,emotion))return false;
  persisted=w;return true;
 }
 bool checkpoint(){
  auto w=EmotionStorage::pack(emotion);
  if(w==persisted)return true;
  if(!board.save(w))return false;
  persisted=w;return true;
 }
 bool advance(bool present,int trait){
  uint32_t steps=(board.nowMs()-updated)/300000u;
  if(!steps)return false;
  emotion.evolve(Behavior::Inspect,steps,board.localHour(),present,trait);
  updated+=steps*300000u;return true;
 }
 void input(int event,bool present,int trait){
  if(!present)return;
  emotion.evolve(event==15?9:event,0,-1,true,trait);
  if(event==15)emotion.energy=Emotion::limit(emotion.energy+12);
 }
 bool attach(ExtensionV1& e){
  if(e.api()!=ExtensionV1::version)return false;
  extension=&e;return true;
 }
 unsigned poll(bool present,int trait){
  if(!extension||!present)return 0;
  unsigned signal=extension->poll(board.nowMs());
  if(signal<1||signal>4)return 0;
  auto before=emotion;
  input(Behavior::Social,true,trait);
  int cue74=Persona74::current.apply(Behavior::Social,before,emotion);
  if(!checkpoint()){emotion=before;return 0;}
  Persona74::cue=cue74;
  extension->accepted();return signal;
 }
 template<class Renderer> void render(Renderer& r,float speech,int pose){
  r.frame(board.nowMs(),speech,pose);
  board.rgb565(r.buf,r.width(),r.height());
 }
};
}
