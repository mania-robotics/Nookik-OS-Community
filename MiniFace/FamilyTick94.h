// SPDX-License-Identifier: MPL-2.0
void familyTick94(){
 namespace F=UI::Family94;
 F::load();uint32_t now=millis();
 bool quiet=UI::nightNow52()||Control85::nap||LocalBehavior::care.quiet||Net::ota||!touchOK;
 if(F::working&&F::done){
  F::working=false;F::due=now+30000;F::status=2;
  if(F::discard){F::due=0;F::status=0;}
  else if(F::safe98(F::body[0])){
   F::safeState=F::count==1&&F::result[0]&&strchr("apxrn0",F::result[0])?F::result[0]:'?';
   if(page==98)repaint=true;
  }
  else if(F::count==-2){F::close94();F::status=4;F::due=now+300000;}
  else if(F::count<0)F::status=3;
  else if(F::body[0]=='p'){
   FC94::Prompt next94;
   if(next94.decode(F::result,F::count)){
    if(strcmp(next94.id,F::item.id)){F::close94();F::item=next94;}
    F::validUntil=now+65000;
   }else if(F::count==1&&F::result[0]=='0')F::close94();
   else {F::close94();F::status=3;}
  }else if(F::body[0]=='v'){
   if(!quiet&&page==94&&speaker&&volumePct.load()&&speech.load()<0&&!greetingPending&&
      !NoticeVoice::active.load()&&int32_t(F::validUntil-now)>0){
    F::playing=true;stopVoice=false;clip31=94;speech=0;xTaskNotifyGive(speaker);
   }else F::status=3;
  }else if(F::count==1&&F::result[0]=='1'){F::close94();F::due=now+2000;}
  else F::status=3;
  if(page==94)repaint=true;
 }
 if(F::pcm&&!F::working&&!F::playing){memset(F::pcm,0,FC94::limit);free(F::pcm);F::pcm=nullptr;}
 if(!F::token[0])return;
 if(quiet||!Net::online||(F::item.id[0]&&int32_t(F::validUntil-now)<=0)){F::close94();if(quiet||!Net::online)return;}
 if(F::working||F::playing||speech.load()>=0||greetingPending)return;
 if(!page&&F::item.id[0]&&millis()-UI::activity>1600&&(!Mic84::on||Mic84::auto90)&&!SocialMood::visible){
  if(Mic84::auto90)Mic84::stop();
  page=94;UI::activity=now;F::guard=now+650;repaint=true;
 }
 if((!page||page==94)&&(!F::due||int32_t(now-F::due)>=0)){
  F::due=now+30000;F::start('p');
 }
}
