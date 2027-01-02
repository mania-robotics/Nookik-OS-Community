// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <Preferences.h>
#include "Together46.h"
#include "Personality47.h"
#include "Friends48.h"
#include "Adaptive49.h"
#include "Relationship52.h"
#include "Night52.h"

#include "DisplayCycle.h"
#include "MenuTimeout.h"
#include "QuizBank.h"
#include "QuizRules.h"
#include "PanelRules.h"

Preferences prefs;
uint8_t life51=2;
std::atomic<int> volumePct{PanelRules::defaultVolume};
Arduino_Canvas panel(466,466,&screen,0,0,1);
bool touchOK=false, storageOK=false;
#include "BoardM02.h"
#include "EvolutionM02.h"
int page=0, savedPct=PanelRules::defaultVolume;
bool repaint=false;
unsigned touchResets=0,busFaults=0;
void paintMenu();
#include "NetworkMenu.h"
#include "Pairing.h"
#include "LocalBehavior.h"
#include "SocialLink.h"
#include "MiniDisplay.h"


bool brightnessError=false;
int brightnessPct=PanelRules::defaultLight, savedBrightness=PanelRules::defaultLight;
void applyBrightness(){
  screen.setBrightness((brightnessPct*255+50)/100);
}
void beginSettings() {
  storageOK=prefs.begin("nookikos",false);
  if(storageOK) {
    life51=prefs.getUChar("life51",2);
    if(life51>2)life51=2;
    displayCycle.enabled=prefs.getBool("random",false);
    displayCycle.configure(prefs.getUChar("skillMask",23)&23,prefs.getUChar("skillSecs",15));
    int stored=prefs.getUChar("brightness",PanelRules::defaultLight);
    if(stored>=5 && stored<=100) brightnessPct=savedBrightness=stored;
    savedPct=prefs.getUChar("volume",PanelRules::defaultVolume);
    if(savedPct>100) savedPct=PanelRules::defaultVolume;
    volumePct=savedPct;
  }
  LocalBehavior::restore();
  applyBrightness();
}
void beginMenu() {
  for(int n=0;n<3;n++){
    Wire.beginTransmission(0x5a);
    if(Wire.endTransmission()==0){touchOK=panel.begin(GFX_SKIP_OUTPUT_BEGIN);break;}
    ++Diag802::reads;
    if(n<2){++Diag802::retries;delay(12);}
  }
}

// CST9217 single contact, mirrored on both axes as in Waveshare 08_ES8311.
bool contact(int &x,int &y) {
  uint8_t b[15];
  Wire.beginTransmission(0x5a);
  Wire.write(0xd0); Wire.write(0);
  if(Wire.endTransmission(false)!=0 || Wire.requestFrom((uint8_t)0x5a,sizeof b)!=sizeof b) {++Diag802::reads;++busFaults;return false;}
  if(Wire.readBytes(b,sizeof b)!=sizeof b){++Diag802::shorts;++busFaults;return false;}
  Wire.beginTransmission(0x5a);
  Wire.write(0xd0); Wire.write(0); Wire.write(0xab);
  if(Wire.endTransmission()!=0){++Diag802::acks;++busFaults;return false;}
  busFaults=0;
  if(b[6]!=0xab || (b[5]&127)!=1 || (b[0]&15)!=6) return false;
  x=465-((b[1]<<4)|(b[3]>>4));
  y=465-((b[2]<<4)|(b[3]&15));
  if(x<0 || y<0 || x>465 || y>465) return false;
  for(unsigned i=0;i<face.turns;i++) {
    int t=x; x=y; y=465-t;
  }
  return true;
}


namespace UI {
constexpr uint16_t bg=0x0843, card=0x1168, muted=0x9dfa, mint=0x47b9, white=0xffff;
using Key=MiniDisplay::Key;
Key keys[32];
int nk=0, bank=0, focus=-1;
bool caps=false, visible=false, openNet=false;
String input, ssid;
uint32_t activity=0;
const uint8_t* glyph(unsigned char ch,int sz) {
  unsigned i=(ch<32?63:ch)-32;
  return sz==20?font20+offsets20[i]:font28+offsets28[i];
}
uint8_t letter(const String &s,unsigned &i) {
  uint8_t v=s[i++];
  if(v<128) return v;
  if((v==194||v==195) && i<s.length()) {
    uint8_t q=s[i++]; return (v==195?64:0)+q;
  }
  while(i<s.length() && (s[i]&192)==128) i++;
  return '?';
}
uint16_t mix(uint16_t a,uint16_t b,int t) {
  int r=((a>>11)*(15-t)+(b>>11)*t)/15;
  int g=(((a>>5)&63)*(15-t)+((b>>5)&63)*t)/15;
  int v=((a&31)*(15-t)+(b&31)*t)/15;
  return (r<<11)|(g<<5)|v;
}
void label(String s,int x,int y,int sz=20,uint16_t fg=white,int maxWidth=345) {
  // Match row count and baseline to the actual bitmap, including legacy sizes.
  sz=sz<=24?20:28;
  if(englishVoice){auto t=localText(s.c_str());if(t!=s.c_str())s=t;}
  unsigned i=0;
  int w=0;
  while(i<s.length()) w+=*glyph(letter(s,i),sz);
  if(w>maxWidth && sz==28) {label(s,x,y,20,fg,maxWidth);return;}
  if(w>maxWidth) {
    unsigned end=0;
    w=3*(*glyph('.',sz));
    while(end<s.length()){
      unsigned prev=end;
      int extra=*glyph(letter(s,end),sz);
      if(w+extra>maxWidth) {end=prev;break;}
      w+=extra;
    }
    s=s.substring(0,end)+"...";
  }
  x-=w/2; y+=sz*36/100;
  auto pixels=panel.getFramebuffer();
  i=0;
  while(i<s.length()){
    auto g=glyph(letter(s,i),sz);
    int adv=*g++;
    for(int row=0;row<sz+6;row++) for(int col=0;col<adv+4;col+=2) {
      uint8_t pair=*g++;
      if(!pair) continue;
      for(int j=0;j<2;j++){
        int a=j?pair&15:pair>>4;
        int px=x+col+j-2,py=y+row-sz;
        if(!a || unsigned(px)>=466 || unsigned(py)>=466)continue;
        int idx=face.turns==1?px*466+465-py:face.turns==2?(465-py)*466+465-px:face.turns==3?(465-px)*466+py:py*466+px;
        pixels[idx]=mix(pixels[idx],fg,a);
      }
    }
    x+=adv;
  }
}
void button(int id,String s,int x,int y,int w,int h=60,bool accent=false,int sz=20) {
  if(nk>=int(sizeof(keys)/sizeof(keys[0])))return;
  keys[nk++]={x,y,w,h,id};
  uint16_t color=focus==id?0x3650:accent?mint:card;
  panel.fillRoundRect(x-w/2,y-h/2,w,h,h/3,color);
  if(!accent) panel.drawRoundRect(x-w/2,y-h/2,w,h,h/3,0x224c);
  label(s,x,y,sz,accent&&focus!=id?bg:white,w-10);
}
int hit(int x,int y){
  return MiniDisplay::hit(keys,nk,x,y);
}
void title(String name) {
  for(int i=0;i<5;i++)panel.fillRoundRect(209+i*11,46-(i==2?10:i%2?7:4),6,i==2?20:i%2?14:8,3,mint);
  label(name,233,86,28,white,310);
}
void back(int y=381){button(1,"Zurück",233,y,202,56);}
const char *banks[]={"abcdefghijklmno","pqrstuvwxyz-_.@","1234567890!?+*/","#$%&()=,;:'\"~^!", "[]{}<>|\\_@-+.\x60:"};
String keyChar(int idx) {
  if(bank==5){
    static const char *extra[]={"ä","ö","ü","ß","§","Ä","Ö","Ü","é","è","á","à","ñ","ç","°"};
    return extra[idx];
  }
  char ch=banks[bank][idx];
  if(caps && ch>='a'&&ch<='z') ch-=32;
  return String(ch);
}
void keyboard(){
  label(ssid,233,47,20,mint,215);
  String mask;
  for(unsigned i=0;i<input.length();i++)mask+='*';
  String show=visible?input:mask;
  if(show.length()>9) {
    unsigned from=show.length()-9;
    if((show[from]&192)==128)++from;
    show=show.substring(from);
  }
  label(input.length()?show:"Passwort",203,91,20,white,218);
  button(9,visible?"Aus":"Zeig",363,94,66,46);
  for(int i=0;i<15;i++)button(30+i,keyChar(i),77+78*(i%5),153+64*(i/5),72,58,false,28);
  button(10,caps?"abc":"ABC",107,344,74,55);
  button(11,bank==0?"p-z":bank==1?"123":bank==2?"#+=":bank==3?"[ ]":bank==4?"äöü":"a-o",190,344,80,55);
  button(12,"Leer",274,344,76,55);
  button(13,"<",356,344,68,55,false,28);
  button(1,"Zurück",172,401,108,49);
  button(14,"OK",291,401,108,49,true);
}


void readLetter(){back();}
void familyDraw33(){title("Offline Edition");back();}
void familyAct33(int){page=1;}
#include "WeatherView.h"
namespace Bulletin36 { void question(String); }
#include "QuizPanel.h"
#include "News35.h"
#include "Bulletin36.h"
namespace Bond52 { void mark(int); const char* welcome(const char*); }
#include "SkillMenu.h"
#include "AdaptiveUI49.h"
#include "TogetherUI46.h"
#include "RelationshipUI52.h"
#include "InitiativeUI54.h"

#include "MiniSkillUI.h"
void feelingsView(){
    MiniDisplay::Frame f{panel.getFramebuffer(),int(face.turns),keys,0,focus};
    int values[6];LocalBehavior::readFeelings(values);
    const char *names[]={"Stimmung","Energie","Neugier","Vertrautheit","Kontaktfreude","Aufmerksamkeit"};
    const uint16_t tones[]={0xfcb7,0xfde9,0x4ff8,0xc49f,0x65ff,0x9f4d};
    f.title(values[1]<=22?"Zeit zum Ausruhen":values[2]>=78?"Spielen wir?":"Wie geht es Nookik?");
    for(int i=0;i<6;i++){
      int y=133+i*42;
      f.label(names[i],54,y,20,white,192,true);
      f.fillRoundRect(250,y-5,106,10,5,0x21ea);
      int w=(106*values[i]+50)/100;
      if(w)f.fillRoundRect(250,y-5,w,10,w<10?w/2:5,tones[i]);
      char n[5];snprintf(n,sizeof(n),"%d",values[i]);
      f.label(n,386,y,20,tones[i],44);
    }
}
void paint(){
  nk=0;
  panel.setRotation(face.turns);
  if(page==2||page==3||page==11){
    MiniDisplay::Frame frame{panel.getFramebuffer(),int(face.turns),keys,0,focus};
    frame.menu(page,brightnessPct,volumePct.load(),displayCycle.enabled,storageOK,brightnessError,
               speech.load()>=0,speaker,audioError,true);
    nk=frame.nk;
    panel.flush();
    repaint=false;
    return;
  }
  panel.fillScreen(bg);
  for(int y=0;y<180;y++) panel.drawFastHLine(0,y,466,mix(bg,0x124b,(180-y)/12));
  if(page==49){if(Bond52::opened)Bond52::draw();else RhythmUI::draw();}else if(page==47)Duo::draw();else if(page==35)Bulletin36::draw();else if(page==34)News35::draw();else if(page==33)familyDraw33();
  else if(page==98)Help98::draw();
  else if(page==95)Emotional95::draw();
  else if(page==94)Family94::draw();
  else if(page==93)Medication::draw93();
  else if(page==91)CareUI::draw();
  else if(page>=27&&page<=32){if(plan31.contrast)panel.fillScreen(0);dayDraw31();}
  else if(page==22||page==23)Store20::draw();
  else if((page>=24&&page<=26)||page==1||page==19||page==20||page==21)skillScreen();
  else if(page==18)Play::draw();
  else if(page==17){
    feelingsView();
    button(1,"Zurück",169,393,112,48);
    button(62,"",296,393,112,48);heart(276,393);
  }
  else if(page==16)weatherView(millis());
  else if(page==15)readLetter();
  else if(page==4){
    title("WLAN");
    label(Net::online?WiFi.SSID():Net::joining?Net::candidate.ssid:"2,4 GHz",233,132,20,mint,314);
    label(Net::online&&Net::message=="Verbunden"?WiFi.localIP().toString():Net::message,233,168,20,muted,354);
    button(6,Net::joining?"Abbrechen":"Netze suchen",233,231,324,62,true,28);
    if(Net::online||Net::saved.ssid[0])button(8,"Netz vergessen",233,307,300);
    else if(Net::enabled&&!Net::joining)button(17,"WLAN aus",233,307,230);
    back();
  } else if(page==5){
    label(Net::scanning?String("Suche läuft"):String(Net::count)+localText(" Netze"),233,59,28,mint,255);
    if(!Net::count)label(Net::scanning?"Bitte warten":"Keine Netze gefunden",233,207);
    for(int i=0;i<3 && Net::first+i<Net::count;i++){
      auto &net=Net::networks[Net::first+i];
      button(20+i,net.name+(net.open?localText(" (offen)"):""),233,133+73*i,i==0?330:382,65);
    }
    button(15,"<",113,346,75);button(6,"Neu",233,346,139);button(16,">",353,346,75);
    back(408);
  } else if(page==6) keyboard();
  else if(page==7){
    title("Funk-Update");
    if(Net::ota) {
      label(WiFi.localIP().toString(),233,154,28,mint);
      label("Einmalcode",233,203,20,muted);
      label(Net::code,233,248,28);
      label(Net::progress>=0?String(Net::progress)+" %":String((Net::expires-millis())/1000)+localText(" Sekunden"),233,305,20,mint);
      button(1,"Beenden",233,378,205);
    } else {
      label(managed44?"Managed":"Maker",233,135,20,muted);
      if(hasOTA44){
        label(Net::online?"Nur im vertrauten WLAN":"WLAN erforderlich",233,172,20,mint);
        button(Net::online?18:4,Net::online?"3 Min. freigeben":"Zum WLAN",233,224,312,51,true);
      }else label(englishVoice?"USB updates only":"Nur USB-Updates",233,209,28);
      button(180,englishVoice?"Privacy":"Datenschutz",233,293,275,50);
      back(361);
    }
  } else if(page==44||page==45||page==46){
    title(englishVoice?"Privacy":"Datenschutz");
    if(page==44){
      button(181,"Kopplung löschen",233,174,320,54);
      button(182,englishVoice?"Factory reset":"Werkseinstellungen",233,253,340,56);
    }else if(page==45){
      label(englishVoice?"Erase all local data?":"Alle lokalen Daten löschen?",233,142);
      label(englishVoice?"Both builds, Wi-Fi, skills":"Beide Builds, WLAN, Skills",233,176,20,muted);
      label(englishVoice?"Cloud data remains":"Cloud-Daten bleiben",233,209,20,muted);
      button(183,englishVoice?"Erase now":"Jetzt löschen",233,309,245,48);
      label(englishVoice?"Wait 2 seconds":"2 Sekunden warten",233,250,20,mint);
    }else label(englishVoice?"Storage error":"Speicherfehler",233,208);
    back(367);
  } else if(page==14){
    namespace S=SocialLink;
    if(S::active && S::op=="poll" && !S::account.length()){
      label("Mit Kamera scannen",233,76,20,mint);
      S::qr();back(392);
    }else{
      title("Nookik Social");
      label(!Net::online?String("WLAN verbinden"):S::ask?String("Kopplung lösen?"):S::status,233,158,28,mint);
      if(S::active && S::account.length()){
        label(S::account,233,216,28,white,340);
        button(31,"Bestätigen",233,293,275,60,true);
      }else if(S::paired && S::op=="ping")button(32,S::ask?"Ja, trennen":"Trennen",233,270,260,60);
      else if(!S::op.length() && Net::online)button(33,"QR-Code",233,260,240,60,true);
      back();
    }
  } else if(page==12){
    using namespace Companion;
    if(Net::online && live){
      label("QR-Code scannen",233,48,20,mint);
      matrix(qrcodeRows,7,4);

      label(String("Code  ")+pin,233,334,28,white);
      button(1,"Zurück",172,384,116,52);
      button(28,"Zugang",295,384,116,52);
    }else{
      title("Nookik App");label(Net::online?"App startet ...":"WLAN erforderlich",233,208);
      back(320);
    }
  } else if(page==13){
    title("App-Zugang");
    label("nookik.local",233,142,28,mint);
    label(WiFi.localIP().toString(),233,184);
    label(tlsLabel,233,228,20,muted);
    button(29,"Kopplung löschen",233,300,310);
    back(377);
  } else if(page==8){
    title("Netz vergessen?");
    label("Zugangsdaten löschen",233,179);
    button(17,"Löschen",233,266,280,65,true,28);back();
  } else if(page==9){
    title("Netz verbinden");
    label(ssid,233,145,20,mint,340);
    label(openNet?"Offenes WLAN":"Passwort prüfen",233,196);
    button(19,"Verbinden",233,275,302,66,true,28);back();
  } else if(page==10){
    title("Passwort");
    label("8 bis 63 Zeichen",233,185,28);
    label("oder 64 Hex-Zeichen",233,230);
    back(333);
  }
  panel.flush();
  repaint=false;
}
}
#include "ClockFace.h"
namespace UI {
void setCycle(bool enabled){
  if(displayCycle.enabled==enabled)return;
  displayCycle.enabled=enabled;
  displayCycle.running=false;
  if(storageOK && !prefs.putBool("random",enabled))
    Serial.println("Random konnte nicht gespeichert werden");
}
void action(int id){
  if(page==24&&id==188){Bond52::opened=Bond52::confirm=false;RhythmUI::settings=RhythmUI::confirm=false;page=49;return;}
  if(page==49){
   if(Bond52::opened){Bond52::act(id);return;}
   if(id==10){Bond52::opened=true;Bond52::load();return;}
   using namespace RhythmUI;
   auto c=calendar();
   if(id==1){if(confirm)confirm=false;else if(settings)settings=false;else page=24;return;}
   if(confirm){
    if(id==7){
     error=storageOK&&prefs.isKey("daily49")&&!prefs.remove("daily49");
     if(!error){RhythmUI::data=Adaptive49::Rhythm{};saved=false;lastSkill=-1;}confirm=false;
    }
    return;
   }
   if(settings){
    if(id==4){RhythmUI::data.frequency=(RhythmUI::data.frequency+1)%3;if(saved)save();}
    if(id==5)save();
    if(id==6)confirm=true;
    return;
   }
   if(id==8)settings=true;
   if(id==3&&RhythmUI::data.pause(c.h,c.day)&&saved)save();
   if(id==2){
    int k=choice(c);if(k<0)return;
    if(k<3){Duo::home47();page=47;Duo::act(2+k);}
    else{page=1;action(k==3?23:38);}
   }
   return;
  }
  if((page==19&&id==71)||(page==1&&id==23))RhythmUI::learn(3);
  if((page==19&&id==72)||(page==1&&id==38))RhythmUI::learn(4);
  if(page==19&&id==187){Duo::home47();page=47;return;}
  if(page==47){Duo::act(id);return;}
  static uint32_t confirmAfter44=0;
  if(page==7&&id==180&&!Net::ota){page=44;return;}
  if(page==44||page==45||page==46){
    if(page==44&&id==181){page=Companion::revoke()?7:46;return;}
    if(page==44&&id==182){confirmAfter44=millis()+2000;page=45;return;}
    if(page==45&&id==183&&!Net::ota){if(int32_t(millis()-confirmAfter44)<0)return;if(!Privacy44::schedule())page=46;return;}
    page=page==45?44:7;return;
  }
  if(page==35){Bulletin36::act(id);return;}
  if(page==34){News35::act(id);return;}if(page==19&&id==98){page=34;News35::open();return;}
  if(page==33){familyAct33(id);return;}
  if(page==1&&id==198){Help98::open(0);return;}
  if(page==98){Help98::act(id);return;}
  if(page==95){Emotional95::act(id);return;}
  if(page==94){Family94::act(id);return;}
  if(page==93){Medication::act93(id);return;}
  if(page==91){CareUI::act(id);return;}
  if(page>=27&&page<=32){dayAct31(id);return;}
  if(page==19&&id==99){page=22;return;}
  if(page==22||page==23){Store20::act(id);return;}
  if(page==1&&id==60){page=19;return;}
  if(page==1&&id==62){page=24;return;}
  if(page>=24&&page<=26){
    auto &c=LocalBehavior::care;
    if(id==1){page=page==24?1:24;return;}
    if(page==24){
      if(id==9){if(!Family33::busy){Family33::kind=-1;page=33;}return;}
      if(id==8||(id==3&&c.profile==1)){page=27;Weather::due=0;return;}
      if(id==2)c.profile=(c.profile+1)%3;
      if(id==3){page=1;action(c.profile==0?38:c.profile==1?23:30);return;}
      if(id==4)c.quiet=!c.quiet;
      if(id==5){page=25;return;}
      if(id==6){page=26;return;}
      if(id==7)c.large=!c.large;
    }else if(page==25&&id>=2&&id<=4){
      react31(id==2?9:id==3?10:15);page=0;return;
    }else if(page==26&&id>=2&&id<=6)c.album&=~(1u<<(id-2));
    LocalBehavior::saveCare();return;
  }
  if(page==1&&id==63){page=0;return;}
  if((page==1&&id==61)||(page==2&&id==25)){
    extraMenu=false;draftExtra=MiniSkills::rotate;draftMask=displayCycle.mask;draftSeconds=displayCycle.seconds;page=20;return;
  }
  if(page==20){
    if(id==1)page=1;
    if(id==85&&MiniSkills::pack.mask)extraMenu=(extraMenu+1)%(1+(__builtin_popcount(MiniSkills::pack.mask)+3)/4);
    if(extraMenu&&id>=116&&id<=119)draftExtra^=MiniSkills::pack.mask&extraIndex[id-116];
    if(id==86&&!extraMenu)draftMask^=32;
    if(id>=81&&id<85){int m=draftMask^(1<<(id-80));if(m)draftMask=m;}
    if(id==89||id==90){
      MiniSkills::rotate=draftExtra&MiniSkills::pack.mask;
      if(storageOK)prefs.putUShort("rotation22",MiniSkills::rotate);
      displayCycle.configure(draftMask,draftSeconds);
      if(storageOK){prefs.putUChar("skillMask",draftMask);prefs.putUChar("skillSecs",draftSeconds);}
      setCycle(id==90);page=0;
    }
    return;
  }
  if(page==19||page==21){
    if(id==1){page=1;return;}
    if(id<70||id>74)return;
    const int ids[]={1,23,38,36,37};page=1;id=ids[id-70];
  }
  if(page==1&&id==38){Play::open(0);return;}
  if(page==18){Play::act(id);return;}
  int next=MiniDisplay::destination(page,id);
  if(next>=0){page=next;return;}
  if(page==15){
    if(id==1){
      if(id==1 && !Inbox::sheet)Inbox::stopReading();
      if(Inbox::sheet)Inbox::offset=Inbox::history[--Inbox::sheet];
      else page=0;
    }else if(id==35)Inbox::toggleReading();
    else if(id==34){
      if(Inbox::next<Inbox::body.length() && Inbox::sheet<64){
        Inbox::history[Inbox::sheet++]=Inbox::offset;
        Inbox::offset=Inbox::next;
      }else{Inbox::finish();SocialLink::tapped();}
    }
    return;
  }
  if(page==1 && id==37){page=17;return;}
  if(page==17){if(id==62)page=21;else if(id==1)page=1;return;}
  if(page==1 && id==36){page=16;Weather::open();SocialLink::due=0;return;}
  if(page==16){if(id==1)page=1;return;}
  if(page==1 && id==30){page=14;SocialLink::start();return;}
  if(page==14){
    if(id==1){SocialLink::cancel();page=1;}
    if(id==31)SocialLink::confirm();
    if(id==32){if(SocialLink::ask)SocialLink::drop();else SocialLink::ask=true;}
    if(id==33)SocialLink::start();
    return;
  }
  if(page==1 && id==26){Companion::open();page=12;return;}

  if(page==12 && id==28){page=13;return;}
  if(page==13 && id==29){if(Companion::revoke()){Companion::open();page=12;}else page=46;return;}
  if(page==13 && id==1){Companion::open();page=12;return;}
  if(page==2 && id==25){
    setCycle(!displayCycle.enabled);
    page=0;
    return;
  }
  if(page==1 && (id==1 || id==23)){
    setCycle(false);
    const bool nextClock=id==23;
    if(storageOK && nextClock!=ClockFace::enabled && !prefs.putBool("clock",nextClock))
      Serial.println("Anzeigemodus konnte nicht gespeichert werden");
    ClockFace::enabled=nextClock;
    page=0;
    return;
  }
  if(id==1){
    if(page==7) Net::endUpdate();
    if(page==6){input="";visible=false;}
    const int parent[]={0,0,1,2,2,4,5,2,4,openNet?5:6,6,2,1,12};
    page=parent[page];
  } else if(id==2||id==3||id==4||id==7||id==8) page=id;
  else if(id==24) page=11;
  else if(id==5 && speaker){
    if(speech.load()<0)greetingPending=true;
    else stopVoice=true;
  } else if(id==6){
    if(Net::joining) {
      WiFi.disconnect(false,false);Net::joining=false;Net::candidate={};Net::message="Abgebrochen";
    } else {page=5;Net::scan();}
  } else if(id==9)visible=!visible;
  else if(id==10)caps=!caps;
  else if(id==11)bank=(bank+1)%6;
  else if(id==12 && input.length()<64)input+=' ';
  else if(id==13 && input.length()){
    unsigned idx=input.length()-1;
    while(idx && (input[idx]&192)==128)--idx;
    input.remove(idx);
  }
  else if(id==14){
    bool ok=input.length()>=8;
    if(input.length()==64)for(int i=0;i<64;i++) if(!isxdigit((unsigned char)input[i]))ok=false;
    page=ok?9:10;visible=false;
  } else if(id==15) Net::first=max(0,Net::first-3);
  else if(id==16 && Net::first+3<Net::count)Net::first+=3;
  else if(id==17){Net::forget();page=4;}
  else if(id==18)Net::beginUpdate();
  else if(id==19){Net::connectTo(ssid.c_str(),input.c_str());input="";page=4;}
  else if(id>=20 && id<=22 && Net::first+id-20<Net::count){
    auto &n=Net::networks[Net::first+id-20];
    ssid=n.name;openNet=n.open;
    input="";caps=visible=false;bank=0;page=openNet?9:6;
  } else if(id>=30 && id<45 && input.length()+keyChar(id-30).length()<=64) input+=keyChar(id-30);
}
}
void paintMenu(){UI::paint();}
static bool tracking45=false; static int gx45,gy45;
#include "TouchReset803.h"
void menuLoop(uint32_t now){
  tracking45=false;
  using namespace UI;
  static uint32_t retry1111=0;
  if(!touchOK){
    if(!Net::ota&&now-retry1111>=15000){retry1111=now;beginMenu();touch1111.cancel();}
    return;
  }
  static TouchReset803 reset803;
  const auto step803=reset803.advance(now);
  if(step803==TouchReset803::Raise)digitalWrite(TP_RESET,HIGH);
  if(step803!=TouchReset803::Ready)return;
  static bool held=false,drag=false,twice=false,busy=false;
  static uint32_t last=0,start=0,tap=0,resetTime=0;
  static int sx,sy,tx,ty,downPage;
  int x,y;
  bool active=speech.load()>=0;
  static bool recover=false;
  if(busy && !active && page==3) recover=true;
  if(Inbox::reading){
    if(page!=15)Inbox::stopReading();
    else if(!active){Inbox::reading=false;repaint=true;}
    else activity=now;
  }
  if(active!=busy) {busy=active;repaint=page!=0;}
  static bool consumed=false;
  bool touching=contact(x,y);
  if(!Net::ota&&Stability1111::Touch::reset(now,resetTime,busFaults,held||consumed,held?start:last)){
    held=drag=twice=consumed=recover=false;focus=-1;resetTime=now;touchResets++;busFaults=0;
    touch1111.cancel();pinMode(TP_RESET,OUTPUT);digitalWrite(TP_RESET,LOW);
    reset803.begin(now);repaint=page!=0;return;
  }
  if(touch1111.release){
    if(!touching&&!busFaults)touch1111.release=false;
    touching=false;
  }
  if(busFaults){held=drag=twice=consumed=false;focus=-1;touch1111.clear();touch1111.release=true;}
  if(held&&downPage!=page){held=drag=twice=false;focus=-1;touch1111.cancel();touching=false;}
  Bulletin36::tick(now,touching||held||consumed||active||SocialMood::visible);
  Play::tick(now,touching||held);
  Duo::tick(now,touching||held||consumed||SocialMood::visible||Inbox::icon,active||greetingPending||Family33::playing.load());
  static uint32_t diceFrame=0;
  if(page==23&&(MiniSkills::rolling||(MiniSkills::selected>=4&&MiniSkills::game.phase==1))&&now-diceFrame>=34){diceFrame=now;repaint=true;}
  static uint32_t timerFrame=0;
  if(page==23&&MiniSkills::running&&now-timerFrame>=300){timerFrame=now;repaint=true;}
  if(page==34&&News35::state==2)repaint=true;
  static uint32_t quizFrame=0;
  if(page==18&&Play::g.choice>=0&&now-quizFrame>=60){quizFrame=now;repaint=true;}
  if(consumed){
    if(touching)last=now;
    else if(now-last>100)consumed=false;
    return;
  }
  if(touching&&!held&&(!page||page==91)&&Mic84::mute90(x,y)){
    last=activity=now;consumed=true;twice=false;focus=-1;return;
  }
  if(touching&&!held&&InitiativeUI54::tap54(x,y,now)){
    last=activity=now;consumed=true;twice=false;focus=-1;return;
  }
  if(touching && !held && SocialMood::acknowledge(y>=362&&y<=422&&abs(x-233)<=107)){
    SocialLink::tapped();
    last=activity=now;consumed=true;twice=false;focus=-1;
    return;
  }
  if(twice && !PanelRules::doubleTap(true,tap,now)){
    twice=false;
    if(!page && !active && (LocalBehavior::memory||!ClockFace::enabled) && !SocialMood::visible && !Inbox::icon)
      LocalBehavior::signalLocal(Behavior::Touch);
  }
  static int extent45=0;
  unsigned &taps45=touch1111.taps;
  if(page||(active&&!watch1111.stuck)||SocialMood::visible||busFaults)taps45=0;
  if(touching){
    if(!held)extent45=0;
    else if(abs(x-sx)>37||abs(y-sy)>37){extent45=1;taps45=0;twice=false;}
    last=activity=now;
    if(!held){
      ++touch1111.contacts;held=true;sx=x;sy=y;start=now;downPage=page;
      drag=page==20?(abs(y-330)<=22):MiniDisplay::slider(page,x,y);
      focus=page&&!drag?hit(x,y):-1;
      if(focus>=0)repaint=true;
    }
    if(page==34&&downPage==34&&News35::inReader()&&abs(y-sy)>=25){
      int steps=(sy-y)/25;
      News35::scrollLine=constrain(News35::scrollLine+steps,0,News35::lastLine);
      sy-=steps*25;focus=-1;repaint=true;
    }
    tx=x;ty=y;tracking45=true;gx45=x;gy45=y;
    if(drag && downPage==20){
      draftSeconds=5+5*(((constrain(x,95,371)-95)*23+138)/276);
      repaint=true;
    }else if(drag && downPage==11){
      int v=PanelRules::brightnessAt(x);
      if(v!=brightnessPct){brightnessPct=v;applyBrightness();repaint=true;}
    } else if(drag){
      int v=PanelRules::volumeAt(x);
      if(v!=volumePct.load()){volumePct=v;repaint=true;}
    }
  } else if(held && now-last>=48 && !busFaults){
    held=false;
    if(drag && downPage==20){repaint=true;}
    else if(page==downPage&&(!page||page==16||page==17||page==18)&&last-start<360&&tx-sx>=92&&abs(ty-sy)<75){
      int skill=page==18?2:page==16?3:page==17?4:displayCycle.enabled?displayCycle.phase:ClockFace::enabled?1:0;
      if(page==18)Play::close(false);
      twice=false;page=19;action(70+(skill+1)%5);
    }else if(drag && downPage==11){
      if(storageOK && savedBrightness!=brightnessPct && prefs.putUChar("brightness",brightnessPct))
        savedBrightness=brightnessPct;
      brightnessError=savedBrightness!=brightnessPct;
    } else if(drag){
      if(storageOK && savedPct!=volumePct.load() && prefs.putUChar("volume",volumePct.load()))savedPct=volumePct.load();
    } else if(!page&&!downPage&&(!active||watch1111.stuck)&&!Stability1111::Touch::post(Inbox::icon,sx,sy)&&!SocialMood::visible&&last-start>=360&&last-start<=2500&&
              (abs(tx-sx)>=85||abs(ty-sy)>=85)){
      twice=false;++touch1111.strokes;react31(9);Duo::pending=!InitiativeUI54::enabled()&&Duo::invitations&&!LocalBehavior::care.quiet;Duo::queued=now;
    } else if(!extent45 && page==downPage && last-start<900 && abs(tx-sx)<38 && abs(ty-sy)<38){
      if(!page){
        if(ty>=120)taps45=0;
        if(Inbox::icon && Inbox::id.length() && abs(tx-233)<=55 && abs(ty-378)<=40){
          page=15;Inbox::note="";twice=false;
        }else if(displayCycle.feelingsPhase()&&!Inbox::icon&&abs(ty-397)<29&&abs(tx-233)<65){twice=false;page=21;}else if(ty<120){
          if((active&&!watch1111.stuck)||last-start>300){taps45=0;return;}
          twice=false;
          if(touch1111.tap(now))react31(10);
        }else if(PanelRules::doubleTap(twice,tap,now)){page=1;twice=false;}
        else{twice=true;tap=now;}
      } else if(focus>=0 && hit(tx,ty)==focus) action(focus);
    }
    focus=-1; repaint=page!=0;
    if(!page && downPage)screen.fillScreen(0);
  }
  if((recover && !held && !active && now-activity>250) && !Net::ota){
    touch1111.cancel();drag=twice=consumed=false;
    recover=false;
    held=false;focus=-1;resetTime=now;touchResets++;busFaults=0;
    pinMode(TP_RESET,OUTPUT);digitalWrite(TP_RESET,LOW);
    reset803.begin(millis());
    repaint=page!=0;
  }
  if(visible && now-activity>5000){visible=false;repaint=page!=0;}
  if(!(page==34&&News35::inReader())&&menuExpired(page,Net::ota,Play::automatic,MiniSkills::passive,News35::passive,now,activity)){
    if(page==18)Play::close(false);
    page=0;input="";visible=false;repaint=false;screen.fillScreen(0);
  }
  static uint32_t weatherFrame=0;
  if(page==17 && now-weatherFrame>=2000){weatherFrame=now;repaint=true;}
  if(page==16 && now-weatherFrame>=100){weatherFrame=now;repaint=true;}
  bool previewQuiz=(page==18&&Play::automatic)||
                   (page==23&&MiniSkills::passive&&MiniSkills::selected==2);
  if(Bulletin36::animateBox(previewQuiz,now))repaint=true;
  if(repaint && page)paintMenu();
}

