// SPDX-License-Identifier: MPL-2.0
void careTick91(){
 using namespace UI::CareUI;
 static uint32_t last=0;
 if(Net::ota||millis()-last<1000)return;
 last=millis();load();
 if(!loaded||failed)return;
 using namespace UI::Medication;
 uint32_t day=0;time_t now=time(nullptr);int m=UI::time31(now,day);
 if(m<0){close();leave93();return;}
 auto b=book;
 if(b.tick92(now,day,m)&&!save(b))return;
 int k=tick93(now,day,m);
 if(UI::nightNow52()||Control85::nap||LocalBehavior::care.quiet){close();leave93();return;}
 if(page==93){
  if(fault93)return;
  if(k==selected93&&k>=0&&state93.events[k].due==key93){repaint=true;return;}
  leave93();
 }
 if(page==98&&UI::Help98::mode>=3&&(k>=0||book.next(now)>=0))UI::Help98::close();
 if(page==95&&(k>=0||book.next(now)>=0))UI::Emotional95::close();
 if(k>=0&&page==94)UI::Family94::close94();
 if(k>=0&&page==91)close();
 int i=book.next(now);
 if(k<0&&i<0){close();return;}
 if(page==91&&active!=i)close();
 if(page==91||!touchOK||speech.load()>=0||greetingPending||SocialMood::visible||
    SocialMood::pending.length()||Family33::playing.load()||millis()-UI::activity<1500||
    (Mic84::on&&!Mic84::auto90))return;
 if(page==18&&UI::Play::automatic)UI::Play::close(false);
 if(page==34&&UI::News35::passive){UI::News35::passive=false;page=0;}
 if(page==23&&MiniSkills::passive){MiniSkills::passive=false;page=0;}
 if(page)return;
 if(Mic84::auto90)Mic84::stop();
 if(k>=0){open93(k);return;}
 active=i;page=91;UI::activity=millis();repaint=true;
 if(book.voice&&!UI::plan31.mute&&speaker&&volumePct.load()&&!NoticeVoice::active.load()){
  stopVoice=false;audioError=false;clip31=englishVoice?92:91;speech=0;xTaskNotifyGive(speaker);
 }
}
