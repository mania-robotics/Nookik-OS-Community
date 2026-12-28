// SPDX-License-Identifier: MPL-2.0
// Paired API only. No account data or date of birth.
namespace Profiles61 {
inline void apply(){
 auto &c=LocalBehavior::care;
 c.profile=current.v[0];c.large=current.v[1];UI::plan31.contrast=current.v[2];
 life51=current.v[3];UI::RhythmUI::data.frequency=current.v[4];
}
inline void boot(){
 if(!storageOK)return;
 UI::RhythmUI::load();
 State saved;
 if(prefs.getBytesLength("life61")==sizeof(saved)&&prefs.getBytes("life61",&saved,sizeof(saved))==sizeof(saved)&&saved.valid()&&saved.id){
  current=saved;apply();
 }
}
inline void capture(){
 if(!current.id)return;
 auto &c=LocalBehavior::care;
 if(current.id==1&&c.profile==2)c.profile=0;
 uint8_t vals[]={uint8_t(c.profile),uint8_t(c.large),uint8_t(UI::plan31.contrast),life51,uint8_t(UI::RhythmUI::data.frequency)};
 State next=current;
 for(int i=0;i<5;i++)if(vals[i]!=current.v[i]){
  next.v[i]=vals[i];next.custom|=1u<<i;
 }
 if(current.id&&memcmp(&current,&next,sizeof(next))&&next.valid()&&prefs.putBytes("life61",&next,sizeof(next))==sizeof(next))current=next;
}
inline int api(const char* args,char*out){
 if(Net::ota)return 409;
 capture();
 if(*args){
  if(page||speech.load()>=0)return 409;
  State next;
  for(int i=0;i<9;i++){
   unsigned x=0;
   if(!SkillPack::number(args,x,3,i==8?0:'/')||x>127)return 400;
   if(i==0)next.id=x;else if(i==1)next.custom=x;else next.v[i-2]=x;
  }
  if(!next.id||!next.valid())return 400;
  if(prefs.putBytes("life61",&next,sizeof(next))!=sizeof(next))return 409;
  current=next;apply();
 }
 auto &c=LocalBehavior::care;
 snprintf(out,400,"{\"profile61\":[%u,%u,%u,%u,%u,%u,%u,%u,%u]}",unsigned(current.id),unsigned(current.custom),
 unsigned(c.profile),unsigned(c.large),unsigned(UI::plan31.contrast),unsigned(life51),unsigned(UI::RhythmUI::data.frequency),unsigned(current.v[5]),unsigned(current.v[6]));
 return 200;
}
}
