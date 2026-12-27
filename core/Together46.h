// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
namespace Together46 {
enum Stage {Home,Show,Wait,Matched,Pick,Ask,Result,Picture,Message,Card};
struct Session {
 Stage stage=Home;
 uint32_t since=0;
 int taps=0,question=0,turn=0,answer=-1,picture=0,message=0;
 bool hint=false,slow=false,invited=false;
 void reset(){*this=Session{};}
 void start(uint32_t now,bool automatic=false){
  reset();stage=Show;since=now;invited=automatic;
 }
 int beat(uint32_t now)const{
  uint32_t t=now-since;
  return t<230?1:t>=480&&t<710?2:0;
 }
 bool tick(uint32_t now){
  if(stage==Show&&now-since>=1100){stage=Wait;since=now;return true;}
  if(stage==Wait&&now-since>=(slow?20000u:8000u))return false;
  return true;
 }
 void press(int id,uint32_t now){
  if(id==1){reset();return;}
  if(stage==Home){
   if(id==2)start(now);
   if(id==3)stage=Pick;
   if(id==4)stage=Picture;
  }else if(stage==Wait){
   if(id==5&&!slow){slow=true;since=now;}
   if(id==6||id==7){
    if(id==7||++taps==2){stage=Matched;since=now;}
   }
  }else if(stage==Matched&&id==2)start(now);
  else if(stage==Pick&&id>=10&&id<=12){
   question=(id-10)*2+turn%2;hint=false;answer=-1;stage=Ask;
  }else if(stage==Ask){
   if(id==5)hint=true;
   if(id>=10&&id<=12){answer=id-10;stage=Result;}
  }else if(stage==Result&&id==2){turn++;stage=Pick;}
  else if(stage==Picture&&id>=10&&id<=12){picture=id-10;stage=Message;}
  else if(stage==Message&&id>=10&&id<=12){message=id-10;stage=Card;}
  else if(stage==Card&&id==2){reset();stage=Picture;}
 }
};
struct Question {const char *q,*opt[3],*hint;int key;};
static const Question quiz[2][6]={
{
{"Was misst man in Hertz?",{"Leistung","Frequenz","Spannung"},"Wie oft pro Sekunde?",1},
{"Was leitet Strom gut?",{"Glas","Gummi","Kupfer"},"Denk an ein Stromkabel.",2},
{"Welche Stadt liegt am Nil?",{"Kairo","Rom","Lissabon"},"Wir suchen in Ägypten.",0},
{"Wo liegt der Fuji?",{"Indien","Japan","Brasilien"},"Ein Inselstaat in Asien.",1},
{"Wer schrieb Tschick?",{"Erich Kästner","Cornelia Funke","Wolfgang Herrndorf"},"Seine Initialen sind W. H.",2},
{"Wer malte die Mona Lisa?",{"Leonardo da Vinci","Claude Monet","Frida Kahlo"},"Ein Künstler aus Italien.",0}
},{
{"What is measured in hertz?",{"Power","Frequency","Voltage"},"How often per second?",1},
{"Which conducts electricity?",{"Glass","Rubber","Copper"},"Think of a power cable.",2},
{"Which city is on the Nile?",{"Cairo","Rome","Lisbon"},"We are looking in Egypt.",0},
{"Where is Mount Fuji?",{"India","Japan","Brazil"},"An island nation in Asia.",1},
{"Who wrote Tschick?",{"Erich Kästner","Cornelia Funke","Wolfgang Herrndorf"},"His initials are W. H.",2},
{"Who painted the Mona Lisa?",{"Leonardo da Vinci","Claude Monet","Frida Kahlo"},"An Italian artist.",0}
}};
}
