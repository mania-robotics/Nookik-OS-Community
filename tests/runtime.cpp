// SPDX-License-Identifier: MPL-2.0
#include "core/Runtime.h"
#include <cassert>
struct Device final:nookik::Board{
 uint32_t clock=UINT32_MAX-200000;uint64_t data=0;bool writable=true;
 uint32_t nowMs() override{return clock;}
 int localHour() override{return 13;}
 bool save(uint64_t v) override{if(!writable)return false;data=v;return true;}
 bool load(uint64_t& v) override{v=data;return data!=0;}
 void rgb565(uint16_t*,int,int) override{}
};
struct Plugin final:nookik::ExtensionV1{
 unsigned v=2,event=1,acks=0;
 unsigned api()const override{return v;}
 unsigned poll(uint32_t)override{return event;}
 void accepted()override{acks++;event=0;}
};
int main(){
 Device d;Plugin p;nookik::Runtime os(d);
 assert(os.begin()&&!os.attach(p));
 assert(!os.poll(true,0));d.clock+=300000;assert(os.advance(true,0));
 p.v=1;assert(os.attach(p));assert(!os.poll(false,0));
 p.event=7;assert(!os.poll(true,0));p.event=4;
 auto joy=os.emotion.joy;d.writable=false;
 assert(!os.poll(true,0)&&os.emotion.joy==joy&&!p.acks);
 d.writable=true;assert(os.poll(true,0)==4&&os.emotion.joy==joy+4);
 assert(!os.poll(true,0)&&p.acks==1);
 nookik::Runtime copy(d);assert(copy.begin()&&copy.emotion.joy==os.emotion.joy);
}
