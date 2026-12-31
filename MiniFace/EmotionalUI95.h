// SPDX-License-Identifier: MPL-2.0
#ifdef NOOKIK_CC97
#include "ConnectUI97.h"
#endif
namespace Emotional95 {
EC95::Book data95,edit95;
bool loaded=false,fault=false,automatic=false;
int mode=0,index=0,pos=0,sequence[6]={},rating=0,asked=0;
uint32_t until=0,showUntil=0,guard=0;
void load(){
 if(loaded||!storageOK)return;
 loaded=true;
 if(prefs.isKey("ec95"))fault=prefs.getBytesLength("ec95")!=sizeof(data95)||
  prefs.getBytes("ec95",&data95,sizeof(data95))!=sizeof(data95)||!data95.valid();
}
int today(int &m){
 uint32_t date=0;m=time31(time(nullptr),date);
 return m<0?0:Health92::serial(date);
}
bool save(){
 if(!storageOK||!edit95.valid()||prefs.putBytes("ec95",&edit95,sizeof(edit95))!=sizeof(edit95)){
  fault=true;repaint=true;return false;
 }
 data95=edit95;return true;
}
void close(){
 if(page==95){page=0;screen.fillScreen(0);repaint=true;}
 mode=0;automatic=false;
}
void respond(int v){
 if(!v||nightNow52()||LocalBehavior::care.quiet||Net::ota||page)return;
 rating=v;until=millis()+3500;
 face.body.play(EC95::cue(v),millis(),true);
 if(data95.voice&&!plan31.mute&&volumePct.load()&&speaker&&speech.load()<0&&!greetingPending&&!NoticeVoice::active.load()){
  initiativeGain54=EC95::gain(v);clip31=englishVoice?92:91;stopVoice=false;speech=0;xTaskNotifyGive(speaker);
 }
}
void open(bool autoAsk){
 load();int m;asked=today(m);
 page=95;activity=millis();guard=activity+500;automatic=autoAsk;mode=autoAsk?1:0;repaint=true;
}
#ifdef NOOKIK_PC96
PC96::Plan pc;
bool ready96=false,error96=false;

bool refresh96(int d){
 if(!storageOK)return false;
 if(!ready96){
  ready96=true;
  error96=prefs.isKey("pc96")&&(prefs.getBytesLength("pc96")!=sizeof(pc)||prefs.getBytes("pc96",&pc,sizeof(pc))!=sizeof(pc));
 }
 return !error96&&pc.roll(d);
}
bool save96(const PC96::Plan &x){
 if(!x.valid()||prefs.putBytes("pc96",&x,sizeof(x))!=sizeof(x))return false;
 pc=x;return true;
}
bool change96(int op,int d,int m){
 if(!refresh96(d))return false;
 auto x=pc;return x.apply(op,m)&&save96(x);
}
void stats96(int d,int *s){
 CareUI::load();
 auto &w=CareUI::book.week;
 for(int i=0;i<7;i++){
  int j=i-(d-w.last);
  if(j>=0&&j<7&&!CareUI::failed){s[0]+=w.ml[j];s[1]+=w.moves[j];}
  auto &x=pc.days[i];s[2]+=x.games;s[3]+=x.contact;s[4]+=x.pause>=0;
  j=i-(d-data95.day);
  if(j>=0&&j<14&&!fault){
   auto &e=data95.diary[j];s[5]+=e.note[0]!=0;s[6]+=e.rating>0;
   if(i<3&&e.rating>0&&e.rating<=2)++s[7];
  }
  if(i<3&&x.sleep==1)++s[8];
  if(i>0&&i<4&&(x.shown&2)&&x.pause<0)++s[9];
 }
}
int request96(const char *cmd,char *out){
 load();int m,d=today(m);
 if(!storageOK||Net::ota||!d)return 409;
 if(!strcmp(cmd,"erase")){
  if(prefs.isKey("pc96")&&!prefs.remove("pc96"))return 409;
  pc=PC96::Plan{};error96=false;ready96=true;if(mode>=8)close();
 }
 if(!refresh96(d))return 409;
 auto x=pc;int op=0,n=0;
 if(strcmp(cmd,"read")&&strcmp(cmd,"erase")){
  if(sscanf(cmd,"cfg,%2d,%4d,%4d,%1d,%1d%n",&x.profile,&x.morning,&x.pause,&x.social,&x.sound,&n)==5&&n&&!cmd[n]){
   if(!x.valid())return 400;
   if(x.pause!=pc.pause)x.days[0].later=-1;
  }else if(sscanf(cmd,"%2d%n",&op,&n)==1&&n&&!cmd[n]&&op>=1&&op<=8){
   if(!x.apply(op,m))return 409;
  }else return 400;
  if(!save96(x))return 409;
  if(mode>=8)close();
 }
 int s[10]={};stats96(d,s);
 int k=snprintf(out,400,"{\"pc\":[%d,%d,%d,%d,%d,%d,%d,%d",pc.profile,pc.morning,pc.pause,pc.social,pc.sound,pc.idea(),pc.days[0].sleep,pc.days[0].pause);
 for(int v:s)k+=snprintf(out+k,400-k,",%d",v);
 snprintf(out+k,400-k,"]}");return 200;
}
void draw96(int d){
 int s[10]={};stats96(d,s);bool en=englishVoice;
#ifdef NOOKIK_CC97
 if(mode==13)Connect97::draw();
 else
#endif
 if(mode==8){
  label(en?"My companion":"Meine Begleitung",233,112,22,mint);
#ifdef NOOKIK_CC97
  button(42,"Care Connect",233,337,220,38,true);
#endif
  button(30,en?"Morning":"Morgen",233,148,260,40);
  button(31,en?"My break":"Meine Pause",233,195,260,40);
  button(32,en?"Week":"Woche",233,242,260,40);
  button(33,en?"Contact":"Kontakt",233,289,260,40);
 }else if(mode==9){
#ifdef NOOKIK_CC97
  if(Connect97::active(1))label(String(en?"Sleep ":"Schlaf ")+String(Connect97::store.data[1].value)+" min",233,112,22,mint);
  else
#endif
  label(en?"Good morning!":"Guten Morgen!",233,112,24,mint);
  label(pc.pause<0?(en?"No planned break":"Keine Pause geplant"):String(en?"Break ":"Pause ")+hm31(pc.pause),233,153,20,white);
  label(en?"How did you sleep?":"Wie war dein Schlaf?",233,199,22,white);
  button(34,en?"Poor":"Schlecht",233,242,250,42);
  button(35,"Okay",233,289,250,42);
  button(36,en?"Good":"Gut",233,336,210,41);
 }else if(mode==10){
  label(en?"A little break?":"Eine kleine Pause?",233,128,22,mint);
  button(37,en?"Taken":"Gemacht",233,182,242,46);
  if(pc.idea()>=0)button(38,String(en?"Use ":"Übernehmen ")+hm31(pc.idea()),233,239,288,46);
  else if((pc.days[0].shown&2)&&pc.days[0].later==-1&&pc.days[0].pause<0)button(39,"+10 min",233,239,230,46);
  button(40,en?"Quiet today":"Heute Ruhe",233,304,242,48);
 }else if(mode==11){
  label(en?"Last seven days":"Letzte sieben Tage",233,120,21,mint);
  label(String(s[0])+" ml   "+String(s[1])+(en?" moves":" Bewegung"),233,166,20,white);
  label(String(s[2])+(en?" games   ":" Spiele   ")+String(s[3])+(en?" contact days":" Kontakttage"),233,211,20,white);
  label(String(s[4])+(en?" breaks   ":" Pausen   ")+String(s[5])+(en?" notes":" Notizen"),233,254,20,white);
  label(s[7]>=2||s[8]>=2||s[9]>=2?(en?"Want more quiet?":"Mehr Ruhe gewünscht?"):(en?"Take your time":"In deinem Tempo"),233,307,20,mint);
 }else{
  label(en?"Send a greeting?":"Einen Gruß senden?",233,146,23,mint);
  label("Nookik Social",233,200,22,white);
  label(en?"Open Family there":"Dort Familie öffnen",233,246,20,white);
  button(41,en?"Contact made":"Kontakt erfolgt",233,310,264,48);
 }
 button(1,en?"Close":"Schließen",233,389,192,42);
}
#endif

void draw(){
 panel.fillScreen(0);title(englishVoice?"My day":"Mein Tag");
 int m,d=today(m);
 if(!d||!loaded||fault){
  label(!d?(englishVoice?"Check clock":"Uhrzeit prüfen"):(englishVoice?"Check storage":"Speicher prüfen"),233,210,24,white);
  button(1,"OK",233,320,220);return;
 }
#ifdef NOOKIK_PC96
 if(mode>=8){if(refresh96(d))draw96(d);else button(1,"OK",233,240,200);return;}
#endif
 if(mode==0){
  label(englishVoice?"How are you?":"Wie geht es dir?",233,120,24,mint);
#ifdef NOOKIK_PC96
  button(29,"Proactive Care",233,344,230,38);
#endif
  button(2,englishVoice?"Check in":"Befinden",233,179,290,50,true);
  button(3,englishVoice?"Week":"Woche",233,240,290,50);
  button(4,englishVoice?"Memory game":"Merkspiel",233,292,290,44);
 }else if(mode==1){
  label(englishVoice?"How are you?":"Wie geht es dir?",233,118,24,mint);
  const char* de[]={"Sehr schlecht","Schlecht","Okay","Gut","Sehr gut"};
  const char* en[]={"Very bad","Bad","Okay","Good","Very good"};
  for(int i=0;i<5;i++)button(10+i,(englishVoice?en:de)[i],233,160+43*i,260,40,false,20);
 }else if(mode==2){
  label(englishVoice?"7 days · today last":"7 Tage · heute rechts",233,118,20,mint);
  for(int i=0;i<7;i++){
   int j=6-i-(d-data95.day),x=83+i*50;
   int n=j>=0&&j<14?data95.diary[j].rating:0;
   if(n)panel.fillRoundRect(x-14,280-n*24,28,n*24,5,mint);
   label(n?String(n):String("-"),x,307,20,white);
  }
 }else if(mode==3||mode==4){
  label(mode==3?(englishVoice?"Remember":"Merken"):(englishVoice?"Your turn":"Du bist dran"),233,125,24,mint);
  String s;
  for(int i=0;i<data95.level;i++){if(mode==3||i<pos)s+=String(sequence[i]);else s+="_";s+=" ";}
  label(s,233,196,28,white);
  if(mode==4)for(int i=0;i<3;i++)button(20+i,String(i+1),127+i*106,280,92,68,true,28);
 }else if(mode==5||mode==6){
  label(mode==5?(englishVoice?"Well done!":"Gut gemerkt!"):(englishVoice?"Try again?":"Noch eine Runde?"),233,174,24,mint);
  button(4,englishVoice?"Play again":"Nochmal",233,280,260,58,true);
 }else{
  label(rating<=2?(englishVoice?"I am here.":"Ich bin da."):rating==3?(englishVoice?"Thank you.":"Danke dir."):(englishVoice?"Glad to hear it!":"Das freut mich!"),233,160,24,mint);
  label(rating<=2?(englishVoice?"What might help?":"Was würde dir guttun?"):(englishVoice?"What stood out?":"Was bleibt von heute?"),233,216,20,white);
  label(englishVoice?"Diary in nookik.local":"Tagebuch in nookik.local",233,270,20,white);
 }
 button(1,mode==1?(englishVoice?"Skip":"Auslassen"):(englishVoice?"Done":"Fertig"),233,391,166,38);
}
void act(int id){
 if(int32_t(millis()-guard)<0)return;
 int m,d=today(m);
 if(!loaded||fault||!d||d!=asked){close();return;}
 if(id==1){
  if(mode==1){edit95=data95;if(!edit95.rate(d,0)||!save())return;}
  bool react=mode==7;close();if(react)respond(rating);return;
 }
#ifdef NOOKIK_PC96
 if(id==29){mode=8;repaint=true;return;}
 if(mode>=8){
  if(id==42)mode=13;
  else if(id>=30&&id<=33)mode=id-21;
  else if(id>=34&&id<=41){
   const int ops[]={1,2,3,4,5,8,7,6};
   if(change96(ops[id-34],d,m)){close();if(id<=36)respond(4);return;}
   mode=8;
  }
  repaint=true;return;
 }
#endif
 if(mode==0&&id==2)mode=1;
 else if(mode==0&&id==3)mode=2;
 else if((mode==0||mode==5||mode==6)&&id==4){
  for(int &v:sequence)v=1+int(esp_random()%3);
  pos=0;mode=3;showUntil=millis()+1200+data95.level*650;
 }else if(mode==4&&id>=20&&id<=22){
  bool ok=sequence[pos]==id-19;
  if(!ok||++pos==data95.level){edit95=data95;edit95.train(ok);if(!save())return;
#ifdef NOOKIK_PC96
 change96(9,d,m);
#endif
 mode=ok?5:6;}
 }else if(mode==1&&id>=10&&id<=14){
  edit95=data95;if(!edit95.rate(d,id-9)||!save())return;
  rating=id-9;mode=7;guard=millis()+400;
 }
 repaint=true;
}
int request(const char *s,char *out){
 load();
 if(!storageOK||Net::ota)return 409;
 int m,d=today(m),idx=0,n=0,a=0,b=0;
 if(!strcmp(s,"erase")){
  if(prefs.isKey("ec95")&&!prefs.remove("ec95"))return 409;
  data95=EC95::Book{};edit95=data95;fault=false;until=0;close();
 }else if(fault||!d||d<data95.day)return 409;
 else if(strcmp(s,"read")!=0){
  edit95=data95;edit95.advance(d);
  bool write=true;
  if(sscanf(s,"config,%4d,%1d%n",&a,&b,&n)==2&&n&&!s[n]){edit95.minute=a;edit95.voice=b;}
  else if(sscanf(s,"rate,%1d%n",&a,&n)==1&&n&&!s[n]){if(!edit95.rate(d,a))return 400;}
  else if(sscanf(s,"train,%1d%n",&a,&n)==1&&n&&!s[n]&&a>=0&&a<=1&&page!=95)edit95.train(a);
  else if(sscanf(s,"entry,%2d%n",&idx,&n)==1&&n&&idx>=0&&idx<17){
   if(!s[n])write=false;
   else{
    if(s[n]!=',')return 400;
    int used=0;
    if(sscanf(s+n+1,"%8d,%n",&a,&used)!=1||!used||a!=d)return 409;
    const char *text=s+n+1+used;
    char *dst=idx<14?edit95.diary[idx].note:edit95.life[idx-14];
    memset(dst,0,61);
    if(!Medication::decode93(text,dst,60)||*text)return 400;
   }
  }else return 400;
  if(write&&!save())return 409;
#ifdef NOOKIK_PC96
  if(!strncmp(s,"train,",6))change96(9,d,m);
#endif
  if(!strncmp(s,"rate,",5)){close();respond(a);}
 }
 edit95=data95;edit95.advance(d);
 char encoded[121];encoded[0]=0;if(!strncmp(s,"entry,",6))Medication::encode93(idx<14?edit95.diary[idx].note:edit95.life[idx-14],encoded);
 int k=snprintf(out,400,"{\"ec\":[%d,%d,%d,%d,%d",edit95.minute,edit95.voice,edit95.level,d,int(edit95.seen==d));
 for(auto &e:edit95.diary)k+=snprintf(out+k,400-k,",%d",e.rating);
 snprintf(out+k,400-k,"],\"text\":\"%s\"}",encoded);return 200;
}
}
