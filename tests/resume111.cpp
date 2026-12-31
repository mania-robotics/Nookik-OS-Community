// SPDX-License-Identifier: MPL-2.0
#include <cassert>
#include <cstring>
#include <cstdint>
#include <cstdio>
#include <map>
#include <string>
#include <fstream>
using String=std::string;
bool storageOK=true,repaint=false;
int page=0;
uint32_t now111=0;
uint32_t millis(){return now111;}
struct Storage111 {
 std::map<String,String> values;
 bool isKey(const char*k){return values.count(k);}
 bool remove(const char*k){return values.erase(k);}
 String getString(const char*k,const char*d){return isKey(k)?values[k]:d;}
 size_t getBytesLength(const char*k){return isKey(k)?values[k].size():0;}
 size_t putBytes(const char*k,const void*p,size_t n){values[k]=String(static_cast<const char*>(p),n);return n;}
 size_t getBytes(const char*k,void*p,size_t n){
  if(getBytesLength(k)!=n)return 0;
  memcpy(p,values.at(k).data(),n);return n;
 }
} prefs;
#include "../MiniFace/MiniSkills.h"
int main(int argc,char**argv){
 using namespace MiniSkills;
 String wire="S2:3:8:3:0:Tea|-|-|-|-|";
 if(argc==2){std::ifstream in(argv[1]);assert(std::getline(in,wire));}
 receive(wire);assert(!failed&&pack.minutes==3);
 selected=3;duration=180000;started=0xfffffff0;running=true;now111=984;save111();
 reset();pack=SkillPack{};restore();selected=3;
 assert(resume111()&&!running&&duration==179000);
 local111=true;assert(!resume111());duration=500;save111();
 local111=false;assert(resume111()&&duration==179000);
 prefs.values.at("game111_3")[6]^=1;assert(!resume111());
 receive("S4:4:68:0:1:-|Q|A|B|C|");assert(!failed);
 selected=2;score=1;answer=0;save111();reset();selected=2;
 assert(resume111()&&score==1&&answer==0);
 selected=6;game.open(6,123);game.step(1,now111,7);save111();reset();game={};selected=6;
 assert(resume111()&&game.cell(0)>0);
 ++pack.rev;assert(!resume111());--pack.rev;
 clear();assert(!prefs.isKey("game111_6")&&prefs.isKey("slot111_3"));
}
