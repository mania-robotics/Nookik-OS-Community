// SPDX-License-Identifier: MPL-2.0
#include <cassert>
#include <cstdio>
#include "../core/Profiles61.h"
#include "../core/Day31.h"
#include "../core/Companion30.h"
#include "../core/Adaptive49.h"
#include "../MiniFace/SkillPack.h"
bool storageOK=true;
int page=0;
uint8_t life51=2;
struct {int load(){return -1;}} speech;
struct Storage{
 Profiles61::State blob;
 bool fail=false;
 size_t getBytesLength(const char*){return sizeof(blob);}
 size_t getBytes(const char*,void*p,size_t n){memcpy(p,&blob,n);return n;}
 size_t putBytes(const char*,const void*p,size_t n){if(fail)return 0;memcpy(&blob,p,n);return n;}
}prefs;
namespace Net{bool ota=false;}
namespace LocalBehavior{C30::State care;}
namespace UI{
 Day31::Book plan31;
 namespace RhythmUI{Adaptive49::Rhythm data;void load(){}}
}
#include "../MiniFace/Profiles61UI.h"
int main(){
 using namespace Profiles61;
 char out[416];
 UI::plan31.slots[2].minute=701;
 LocalBehavior::care.album=13;
 assert(api("1/0/0/1/0/2/2/1/0",out)==400);
 assert(api("1/0/0/1/0/2/2/1/1",out)==200);
 assert(current.paused()&&LocalBehavior::care.large);
 life51=0;capture();assert(current.custom==8);
 current={};life51=2;boot();assert(current.id==1&&life51==0);
 page=4;assert(api("3/0/1/1/1/1/1/2/0",out)==409);page=0;
 prefs.fail=true;assert(api("3/0/1/1/1/1/1/2/0",out)==409&&current.id==1);
 prefs.fail=false;assert(api("3/0/1/1/1/1/1/2/0",out)==200);
 assert(!current.paused()&&life51==1&&UI::plan31.contrast);
 assert(UI::plan31.slots[2].minute==701&&LocalBehavior::care.album==13);
 for(int m=0;m<3;m++)for(int s=0;s<40;s++){
  bool seen[40]={};
  for(int i=0;i<5;i++){int q=question(m,s,i);assert(q>=0&&q<40&&!seen[q]);seen[q]=true;}
 }
}
