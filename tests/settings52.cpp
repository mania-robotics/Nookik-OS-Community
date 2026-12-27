// SPDX-License-Identifier: MPL-2.0
#include <cassert>
#include <cstdio>
#include <atomic>
#include "../core/Day31.h"
#include "../core/Companion30.h"
#include "../core/Adaptive49.h"
#include "../core/Personality47.h"
#include "../core/Friends48.h"
#include "../MiniFace/SkillPack.h"
bool storageOK=true,repaint=false;
int page=0;
std::atomic<int> speech{-1};
int millis(){return 100;}
struct Storage{
 bool putBool(const char*,bool){return true;}
 bool isKey(const char*){return true;}
 bool remove(const char*){return true;}
} prefs;
namespace Net{bool ota=false;}
namespace MiniSkills{bool passive=false;}
namespace LocalBehavior{C30::State care;bool careError=false;void saveCare(){}}
namespace UI{
 int activity=0;
 void action(int){}
 namespace Play{bool automatic=false;}
 namespace News35{bool passive=false;}
 Day31::Book plan31;
 bool failed31=false;
 void store31(){}
 namespace RhythmUI{
  Adaptive49::Rhythm data;
  bool saved=false,error=false;
  int lastSkill=-1;
  struct Cal{int h,day;};
  Cal calendar(){return {11,20261227};}
  void load(){}
  void save(){saved=true;}
 }
 namespace Duo{
  bool loaded=true,invitations=false,keep47=false,issue47=false;
  Evolution47::Memory history47;
  void save47(){}
  namespace Pals{
   Friends48::Book book;
   bool ready=true,saved=false,error=false;
   void open(){}
   void reset(){}
   void save(){saved=true;}
  }
 }
}
#include "../MiniFace/Settings52.h"
int main(){
 char out[400]={};
 auto call=[&](const char* q){return settings52(q,out);};
 assert(call("")==200&&strstr(out,"cfg"));
 assert(call("0/2")==200&&LocalBehavior::care.profile==2);
 assert(call("0/3")==400&&call("3/1x")==400&&call("1/")==400);
 assert(call("10/4319")==200&&UI::plan31.slots[0].minute==1439);
 assert(call("10/4320")==400&&call("14/0")==200);
 UI::plan31.slots[0].pending=true;assert(call("10/0")==409);
 UI::failed31=true;assert(call("4/1")==409&&!UI::plan31.contrast);
 assert(call("5/1")==200&&UI::Duo::invitations);
 assert(call("7/1")==409&&call("7/3")==200&&call("7/3")==200);
 assert(UI::RhythmUI::data.paused(11,20261227));
 assert(call("15/1")==200&&UI::RhythmUI::saved);
 assert(call("15/0")==200&&!UI::RhythmUI::saved);
 assert(call("18/45")==400&&call("18/44")==200&&page==44);
 assert(call("0/0")==409);
 Net::ota=true;assert(call("")==409);
}
