// SPDX-License-Identifier: MPL-2.0
namespace Help98 {
Safety98::Plan plan;
bool loaded=false,voice=false;
int mode=0;
uint32_t guard=0,last=0;
void load(){
 if(!loaded&&storageOK){
  Safety98::Plan x;
  if(!prefs.isKey("safe98")||(prefs.getBytesLength("safe98")==sizeof(x)&&prefs.getBytes("safe98",&x,sizeof(x))==sizeof(x)&&x.valid())){
   loaded=true;plan=x;voice=x.voice;
  }
 }
}
bool save(Safety98::Plan x){
 if(!storageOK||!x.valid()||prefs.putBytes("safe98",&x,sizeof(x))!=sizeof(x))return false;
 loaded=true;plan=x;voice=x.voice;return true;
}
void open(int k){
 load();Family94::load();mode=k;page=98;activity=millis();guard=activity+600;repaint=true;
}
void close(){page=0;mode=0;screen.fillScreen(0);repaint=true;}
bool send98(char c){
 namespace F=Family94;
 if(c=='h'||c=='t'){
  if(F::working&&F::safe98(F::body[0]))F::discard=true;
  F::safeKind=c;F::nonce98[0]=0;
 }
 if(!F::token[0]||!Net::online||F::working||F::playing||Net::ota){F::safeState='?';return false;}
 return F::start(c);
}
const char* status98(){
 bool en=englishVoice;
 switch(Family94::safeState){
 case 'w':return en?"Connecting":"Verbinde";
 case 'p':return en?"In Social, no reply":"In Social, offen";
 case 'a':return en?"Person replied":"Person bestätigt";
 case 'x':return en?"Ended":"Beendet";
 case 'r':return en?"Route configured":"Kette eingerichtet";
 case 'n':return en?"No active contact":"Kein aktiver Kontakt";
 case '0':return en?"No request":"Keine Anfrage";
 default:return en?"Status unknown":"Status unbekannt";
 }
}
void draw(){
 panel.fillScreen(0);bool en=englishVoice;
 title(mode==2||(!mode&&Family94::safeKind=='t')?"TEST":(en?"Everyday help":"Alltagshilfe"));
 label(en?"No emergency service":"Kein Notruf",233,109,20,mint);
 if(mode==1||mode==2){
  label(mode==1?(en?"Ask for help?":"Hilfe anfragen?"):(en?"Send a test?":"Test senden?"),233,170,25,white);
  label("Nookik Social",233,212,20,mint);
  button(2,en?"Send now":"Jetzt senden",233,282,260,62,true,24);
 }else if(mode==3||mode==4){
  label(en?"Are you OK?":"Alles in Ordnung?",233,158,24,white);
  button(3,en?"Yes, local only":"Ja, nur lokal",233,216,278,52);
  button(4,en?"Help":"Hilfe",233,277,242,52,true);
  if(mode==4)button(5,en?"Weekly test":"Wochentest",233,333,220,44);
 }else{
  label(Family94::token[0]?status98():(en?"Link Social first":"Social koppeln"),233,154,21,white);
  button(4,en?"Help":"Hilfe",233,212,276,54,true,26);
  button(5,"Test",157,276,135,50);
  button(6,"Status",308,276,145,50);
  label(en?"Check replies in Social":"Antworten in Social",233,332,18,white);
 }
 button(1,en?"Close":"Schließen",233,381,190,46);
}
void act(int id){
 if(int32_t(millis()-guard)<0)return;
 if(id==1){close();return;}
 if(id==2&&(mode==1||mode==2)){send98(mode==1?'h':'t');mode=0;}
 else if(id==4)mode=1;
 else if(id==5)mode=2;
 else if(id==6)send98('s');
 else if(id==3&&(mode==3||mode==4)){
  if(!storageOK||prefs.putUInt("safeOK",plan.seen)!=sizeof(uint32_t)){mode=0;repaint=true;return;}
  close();return;
 }
 guard=millis()+500;repaint=true;
}
int request(const char *s,char *out){
 load();Family94::load();if(!loaded||Net::ota)return 409;
 int m,v,n=0;
 if(sscanf(s,"cfg,%4d,%1d%n",&m,&v,&n)==2&&n&&!s[n]){
  auto x=plan;x.minute=m;x.voice=v;
  if(!save(x))return 409;
 }else if(!strcmp(s,"status"))send98('s');
 else if(!strcmp(s,"open")&&!page)open(1);
 else if(strcmp(s,"read"))return 400;
 snprintf(out,200,"{\"safe\":[%d,%d,%d,\"%c\",%u,%d]}",plan.minute,plan.voice,int(Family94::token[0]!=0),Family94::safeState,unsigned(prefs.getUInt("safeOK",0)),int(Family94::safeKind=='t'));return 200;
}
}
