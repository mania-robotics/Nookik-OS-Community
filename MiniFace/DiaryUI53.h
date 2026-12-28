// SPDX-License-Identifier: MPL-2.0
#pragma once
namespace DiaryUI53 {
using RhythmUI::tr;
Diary53::Book book;
bool opened=false,on=false,loaded=false,error=false;
int pos=0,ask=0;
void load(){
 if(loaded)return;
 if(!storageOK){error=true;return;}
 loaded=true;error=false;
 if(!prefs.isKey("diary53"))return;
 Diary53::Book tmp;
 if(prefs.getBytesLength("diary53")==sizeof tmp&&prefs.getBytes("diary53",&tmp,sizeof tmp)==sizeof tmp&&tmp.valid()){
  book=tmp;on=true;
 }else error=true;
}
bool commit(const Diary53::Book &tmp){
 if(!storageOK||prefs.putBytes("diary53",&tmp,sizeof tmp)!=sizeof tmp){error=true;return false;}
 book=tmp;on=true;return true;
}
bool change(char op,uint32_t date){
 load();
 if(op=='x'){
  if(!storageOK||(prefs.isKey("diary53")&&!prefs.remove("diary53"))){error=true;return false;}
  book=Diary53::Book{};on=error=false;pos=0;return true;
 }
 if(error)return false;
 if(op=='a'&&!on)return commit(book);
 if(!on)return false;
 auto tmp=book;
 for(int i=0;i<tmp.count;i++)if(tmp.days[i].date==date){
  if(op=='d')tmp.erase(i);
  else if(op=='s'&&(tmp.days[i].star||tmp.stars()<8))tmp.days[i].star^=1;
  else return false;
  return commit(tmp);
 }
 return false;
}
void mark(uint32_t date,int k,int level){
 load();if(!on||error)return;
 auto tmp=book;
 if(tmp.add(date,k,level))commit(tmp);
}
int recall(){
 for(int i=1;i<book.count;i++)if(book.days[i].star)return i;
 return book.count?book.count-1:0;
}
void draw(){
 load();title(tr("Tagebuch","Diary"));
 if(ask){
  label(ask==5?tr("Tag löschen?","Delete day?"):tr("Alles löschen & stoppen?","Erase all & stop?"),233,170,20);
  button(9,tr("Ja, löschen","Yes, delete"),233,244,215,48,true);
  button(1,tr("Abbrechen","Cancel"),233,320,200,46);return;
 }
 if(error||!on||!book.count){
  label(error?tr("Speicherfehler","Storage error"):on?tr("Noch keine Einträge","No entries yet"):tr("Nur lokal · 60 aktive Tage","Local only · 60 active days"),233,155,20);
  label(tr("Spiele, Gesten & Fortschritte","Games, gestures & milestones"),233,200,19);
  if(!on&&!error)button(2,tr("Einschalten","Enable"),233,272,210,48,true);
 }else{
  if(pos>=book.count)pos=book.count-1;
  auto d=book.days[pos];
  char date[20];snprintf(date,sizeof date,"%04u-%02u-%02u",unsigned(d.date/10000),unsigned(d.date/100%100),unsigned(d.date%100));
  button(3,"<",112,120,54,44);label(date,233,120,20,mint);button(4,">",354,120,54,44);
  const char* names[]={tr("Dein Zug","Your turn"),tr("Teamquiz","Team quiz"),tr("Grußkarte","Card"),tr("Streicheln","Petting"),tr("Kitzeln","Tickling"),tr("Füttern","Feeding")};
  int j=0;
  for(int i=0;i<6;i++)if(d.mask&(1<<i)){label(names[i],j%2?313:153,171+j/2*28,18);j++;}
  if(!pos&&book.count>1&&!d.level)button(8,tr("Weißt du noch?","Remember when?"),233,256,216,36);
  else label(d.level?String(tr("Neue Stufe ","New level "))+d.level:String(pos+1)+" / "+book.count,233,256,18,mint);
  button(6,d.star?tr("Gemerkt","Pinned"):book.stars()==8?tr("8 von 8","8 of 8"):tr("Merken","Pin"),153,300,142,42,d.star);
  button(5,tr("Löschen","Delete"),313,300,142,42);
 }
 if(on||error)button(7,tr("Alles löschen & aus","Erase all & stop"),233,351,246,42);
 button(1,tr("Zurück","Back"),233,399,168,40);
}
void act(int id){
 if(id==1){if(ask)ask=0;else opened=false;return;}
 if(ask){if(id==9){change(ask==5?'d':'x',ask==5?book.days[pos].date:0);ask=0;}return;}
 if(id==8)pos=recall();
 if(id==2)change('a',0);
 if(id==3&&pos)pos--;
 if(id==4&&pos+1<book.count)pos++;
 if(id==5||id==7)ask=id;
 if(id==6)change('s',book.days[pos].date);
}
}
