// SPDX-License-Identifier: MPL-2.0
#ifdef NK_MED93
namespace Medication {bool enabled93();}
#endif
namespace CareUI {
Health92::Book book;
int active=-1;
bool mic92=false,again92=false;
bool failed=false,loaded=false;
void load(){
 if(loaded||!storageOK)return;
 loaded=true;
 if(prefs.getBytesLength("care91")==sizeof(Care91::Book)){
  auto &old=static_cast<Care91::Book&>(book);
  failed=prefs.getBytes("care91",&old,sizeof(old))!=sizeof(old);
  for(int j=0;j<2;j++)book.lastAt[j]=old.slots[j*2].minute;
 }else if(prefs.isKey("care91")&&(prefs.getBytesLength("care91")!=sizeof(book)||prefs.getBytes("care91",&book,sizeof(book))!=sizeof(book)))failed=true;
}
void close(){
 if(page==91){page=0;screen.fillScreen(0);repaint=true;}
 active=-1;mic92=again92=false;
}
bool save(const Health92::Book &b){
 if(!storageOK||prefs.putBytes("care91",&b,sizeof(b))!=sizeof(b)){failed=true;repaint=true;return false;}
 book=b;failed=false;return true;
}
void draw(){
 panel.fillScreen(0);
 const char *de[]={"Trinken","Medikamente","Bewegung","Mahlzeit"};
 const char *en[]={"Water","Medication","Movement","Meal"};
 title("Care");
 if(active<0||active>3)return;
 if(active==0){
  uint32_t day=0;time31(time(nullptr),day);
  int ml=book.week.last==Health92::serial(day)?book.week.ml[0]:0;
  label(String(englishVoice?"Water +":"Wasser +")+book.cfg[6]+" ml",233,111,24,white);
  label(String(ml)+(book.cfg[5]?String(" / ")+book.cfg[5]:"")+" ml",233,139,20,mint);
  if(book.cfg[5]){
   int width=218*min(ml,book.cfg[5])/book.cfg[5];
   panel.fillRoundRect(124,152,218,6,3,muted);
   if(width)panel.fillRect(124,152,width,6,mint);
  }
  const char *de92[]={"Dein Glas wartet","Kleine Trinkpause?","Zeit für dein Glas!"};
  const char *en92[]={"Your glass awaits","Water break?","Time for a glass!"};
  label(failed?(englishVoice?"Save failed":"Speicherfehler"):mic92?(again92?(englishVoice?"MIC · repeat wake phrase":"MIC · Noch einmal sagen"):(englishVoice?"MIC · wake phrase twice":"MIC · 2× Aktivierungswort")):(englishVoice?en92:de92)[book.cfg[9]],233,177,20,white);
 }else{
 label(englishVoice?en[active]:de[active],233,132,30,white);
 label(failed?(englishVoice?"Save failed":"Speicherfehler"):hm31(active==2?book.lastAt[1]:book.slots[active].minute),233,171,24,mint);
 }
 button(2,englishVoice?"Confirm":"Bestätigen",233,224,320,58,true,26);
 button(3,englishVoice?"In 10 minutes":"In 10 Minuten",233,293,302,56,false,25);
 button(4,englishVoice?"Skip":"Überspringen",233,361,250,54,false,24);
}
void act(int id){
 auto b=book;
 uint32_t day=0;time_t now=time(nullptr);time31(now,day);
 if(id>=2&&id<=4&&b.reply92(now,active,id-1,day)&&save(b))close();
}
int request(const char *op,char *out){
 load();
 if(!storageOK||Net::ota)return 409;
 uint32_t day=0;int m=time31(time(nullptr),day);
 if(!strcmp(op,"erase")){
  if(prefs.isKey("care91")&&!prefs.remove("care91"))return 409;
  book=Health92::Book{};failed=false;close();
 }else if(strcmp(op,"read")){
  int on,s,v[4],n=0;int ext[10];
  if(failed||strlen(op)>112||strspn(op,"0123456789,-")!=strlen(op)||
     sscanf(op,"%1d,%1d,%5d,%5d,%5d,%5d%n",&on,&s,v,v+1,v+2,v+3,&n)!=6)return 400;
  for(int j=0;j<10;j++)ext[j]=book.cfg[j];
  if(op[n]){
   for(int j=0;j<10;j++){
    int used=0;
    if(sscanf(op+n,",%5d%n",&ext[j],&used)!=1)return 400;
    n+=used;
   }
   if(op[n])return 400;
  }
#ifdef NK_MED93
  if(on&&v[1]>=0&&Medication::enabled93())return 409;
#endif
  auto b=book;
  if(!b.configure92(on,s,v,ext,day,m)||!save(b))return 409;
  if(active>=0&&book.next(time(nullptr))!=active)close();
 }
 if(failed)return 409;
 int k=snprintf(out,400,"{\"care\":[%d,%d",book.enabled,book.voice);
 for(auto &s:book.slots)k+=snprintf(out+k,400-k,",%d",s.minute);
 for(auto &e:book.log)if(e.at)k+=snprintf(out+k,400-k,",[%u,%d,%d]",unsigned(e.at),e.slot,e.action);
 auto w=book.week;
 if(day)w.advance(Health92::serial(day));
 k+=snprintf(out+k,400-k,"],\"health\":[%d",book.cfg[0]);
 for(int j=1;j<10;j++)k+=snprintf(out+k,400-k,",%d",book.cfg[j]);
 for(int j=0;j<7;j++)k+=snprintf(out+k,400-k,",%d,%d",w.ml[j],w.moves[j]);
 strcpy(out+k,"]}");return 200;
}
}
