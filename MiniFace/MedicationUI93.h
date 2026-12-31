// SPDX-License-Identifier: MPL-2.0
namespace Medication {
Med93::Store state93,draft93;
bool ready93=false,fault93=false,confirm93=false;
int selected93=-1;
uint32_t key93=0,guard93=0;
void load93(){
 if(ready93||!storageOK)return;
 ready93=true;
 if(prefs.isKey("med93")){
  fault93=prefs.getBytesLength("med93")!=sizeof(state93)||prefs.getBytes("med93",&state93,sizeof(state93))!=sizeof(state93);
  for(auto &p:state93.plans)if(p.name[16]||p.dose[14]||p.note[22]||!p.valid())fault93=true;
 }
}
bool enabled93(){load93();return fault93||state93.any();}
bool commit93(){
 draft93.revision++;
 if(!storageOK||prefs.putBytes("med93",&draft93,sizeof(draft93))!=sizeof(draft93)){
  fault93=true;repaint=true;return false;
 }
 state93=draft93;return true;
}
void leave93(){
 if(page==93){page=0;screen.fillScreen(0);repaint=true;}
 selected93=-1;confirm93=false;
}
bool legacy93(){return CareUI::book.enabled&&CareUI::book.slots[1].minute>=0;}
int tick93(time_t now,int day,int minute){
 load93();
 if(!ready93||fault93||!state93.any()||!day)return -1;
 tm local{};
 if(!localtime_r(&now,&local))return -1;
 draft93=state93;
 if(draft93.tick(now,day,minute,(local.tm_wday+6)%7)&&!commit93())return -1;
 return state93.next(now,day,minute);
}
void open93(int k){
 selected93=k;key93=state93.events[k].due;confirm93=false;guard93=millis()+650;
 page=93;repaint=true;activity=millis();
}
void draw93(){
 panel.fillScreen(0);
 if(fault93||selected93<0){title(englishVoice?"Storage error":"Speicherfehler");button(4,"OK",233,300,200);return;}
 const auto &p=state93.plans[selected93/3];auto &e=state93.events[selected93];
 label(englishVoice?(e.repeat?"Follow-up":"Reminder"):(e.repeat?"Erneut":"Erinnerung"),233,65,20,mint);
 label(String(selected93/3+1)+" · "+hm31(p.times[selected93%3]),233,96,20,white);
 label(p.name,233,128,20,white,360);
 label(p.dose,233,157,20,mint,360);
 if(confirm93){
  label(englishVoice?"Already taken?":"Schon eingenommen?",233,211,24,white);
  button(5,englishVoice?"Yes, log it":"Ja, eintragen",233,278,320,58,true,24);
  button(6,englishVoice?"Back":"Zurück",233,350,240,54);
 }else{
  label(p.note,233,184,20,white,398);
  button(2,englishVoice?"Taken":"Eingenommen",233,235,320,56,true,24);
  uint32_t day=0;int m=time31(time(nullptr),day);
  if(!e.repeat&&m-p.times[selected93%3]<20&&m<1430)
   button(3,englishVoice?"In 10 minutes":"In 10 Minuten",233,301,290,52);
  button(4,englishVoice?"Skip":"Überspringen",233,363,240,52);
 }
}
void act93(int id){
 if(fault93){leave93();return;}
 if(selected93<0||Net::ota||int32_t(millis()-guard93)<0)return;
 if((id==2&&!confirm93)||(id==6&&confirm93)){
  confirm93=id==2;guard93=millis()+650;repaint=true;return;
 }
 int a=confirm93?(id==5?1:0):(id==3?2:id==4?3:0);
 if(!a)return;
 time_t now=time(nullptr);uint32_t day=0;int m=time31(now,day);
 draft93=state93;
 if(!draft93.respond(selected93,key93,a,now,day,m)){leave93();return;}
 if(commit93())leave93();
}
void encode93(const char *s,char *dst){
 const char *digits="0123456789abcdef";
 while(*s){unsigned char c=*s++;*dst++=digits[c>>4];*dst++=digits[c&15];}*dst=0;
}
bool decode93(const char *&s,char *dst,int cap){
 int n=0;
 while(*s&&*s!=','){
  if(n>=cap||!s[1])return false;
  auto val=[](char c){return c>='0'&&c<='9'?c-'0':c>='a'&&c<='f'?c-'a'+10:-1;};
  int a=val(s[0]),b=val(s[1]);if(a<0||b<0||a*16+b<32||a*16+b==127)return false;
  dst[n++]=char(a*16+b);s+=2;
 }
 dst[n]=0;return true;
}
int request93(const char *s,char *out){
 load93();CareUI::load();
 if(!storageOK||Net::ota)return 409;
 if(!strcmp(s,"erase")){
  if(prefs.isKey("med93")&&!prefs.remove("med93"))return 409;
  state93=Med93::Store{};draft93=state93;fault93=false;leave93();strcpy(out,"{\"ok\":1}");return 200;
 }
 if(fault93||CareUI::failed)return 409;
 int i=0,n=0;
 if(sscanf(s,"log%2d%n",&i,&n)==1&&n&&s[n]==0&&i>=0&&i<16){
  int len=snprintf(out,400,"{\"rev\":%u,\"log\":[",unsigned(state93.revision));
  for(int j=i;j<16&&j<i+2&&state93.log[j].stamp;j++){
   auto &e=state93.log[j];char name[33],dose[29];encode93(e.name,name);encode93(e.dose,dose);
   len+=snprintf(out+len,400-len,"%s[%u,%d,%d,%d,%d,\"%s\",\"%s\"]",j==i?"":",",unsigned(e.stamp),e.date,e.minute,e.action,e.slot,name,dose);
  }
  strcpy(out+len,"]}");return 200;
 }
 if(*s<'0'||*s>'3')return 400;
 i=*s++-'0';
 if(*s){
  unsigned rev=0;Med93::Plan p;
  if(sscanf(s,",%10u,%1d,%8d,%8d,%3d,%4d,%4d,%4d,%4d,%4d,%2d,%n",&rev,&p.enabled,&p.start,&p.end,&p.days,p.times,p.times+1,p.times+2,&p.stock,&p.low,&p.units,&n)!=11||!n)return 400;
  s+=n;
  if(!decode93(s,p.name,16)||*s++!=','||!decode93(s,p.dose,14)||*s++!=','||!decode93(s,p.note,22)||*s)return 400;
  if(rev!=state93.revision||(p.enabled&&legacy93()))return 409;
  uint32_t d=0;int m=time31(time(nullptr),d);
  draft93=state93;
  if(!draft93.set(i,p,d,m)||!commit93())return 409;
 }
 const auto &p=state93.plans[i];char name[33],dose[29],note[45];
 encode93(p.name,name);encode93(p.dose,dose);encode93(p.note,note);
 snprintf(out,400,"{\"rev\":%u,\"legacy\":%d,\"p\":[%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,\"%s\",\"%s\",\"%s\"]}",unsigned(state93.revision),int(legacy93()),p.enabled,p.start,p.end,p.days,p.times[0],p.times[1],p.times[2],p.stock,p.low,p.units,name,dose,note);
 return 200;
}
}
