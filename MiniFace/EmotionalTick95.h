// SPDX-License-Identifier: MPL-2.0
void emotionalTick95(){
 namespace E=UI::Emotional95;
 E::load();uint32_t now=millis();
 if(page==95&&E::mode==3&&int32_t(now-E::showUntil)>=0){E::mode=4;repaint=true;}
 if(!E::loaded||E::fault||Net::ota)return;
 static uint32_t last=0;if(now-last<1000)return;last=now;
 int m,d=E::today(m);
 bool quiet=UI::nightNow52()||Control85::nap||LocalBehavior::care.quiet;
 if(page==95&&E::automatic&&(quiet||d!=E::asked)){E::close();return;}
 if(quiet||page||!touchOK||!LocalBehavior::present||
    speech.load()>=0||greetingPending||Mic84::on&&!Mic84::auto90||
    SocialMood::visible||SocialMood::pending.length()||now-UI::activity<3000)return;
 if(!E::data95.due(d,m)){
  if(!E::refresh96(d))return;
  int k=E::pc.due(m);
  if(!k||!E::change96(10,d,m))return;
  if(Mic84::auto90)Mic84::stop();
  E::open(true);E::mode=k==1?9:k==2?10:12;
  if(k==1){face.body.play(7,now,true);if(E::pc.sound)UI::voice31(englishVoice?92:91);}
  return;
 }
 E::edit95=E::data95;if(!E::edit95.rate(d,0)||!E::save())return;
 if(Mic84::auto90)Mic84::stop();
 E::open(true);
}
