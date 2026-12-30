// SPDX-License-Identifier: MPL-2.0
#pragma once
namespace News35 {
String data35,wire;
std::atomic<int> state{0};
int mask=1,topic=0,item=0,offset=0,nextOffset=0;
bool passive=false;int cursor37[6]={};int last37=5;
bool settings=false,reading=false;
const char* names[]={"Aktuell","Politik","Wirtschaft","Wissen","Kultur","Sport"};
void open(bool automatic=false){passive=automatic;state=0;data35="";settings=reading=false;item=offset=0;}
bool inReader(){return reading&&offset==-1;}
int scrollLine=0,lastLine=0;
void draw(){
 if(state==2){data35=wire;wire="";state=0;
 if(passive){
 int start=0,bar=data35.indexOf('|');
 if(bar>=0&&data35.indexOf("|Nookik - ",bar)==bar)start=data35.indexOf('\n')+1;
 int count=0;for(int j=start;j<data35.length();j++)if(data35[j]=='\n')count++;
 if(count){item=start;int n=cursor37[topic]++%count;while(n-->0)item=data35.indexOf('\n',item)+1;}
 else data35="";
 }}
 if(passive||inReader()){
   int y=passive?46:32;
   panel.fillRoundRect(206,y,54,39,6,mint);
   panel.fillRoundRect(210,y+4,46,31,3,bg);
   panel.fillRect(215,y+9,36,4,mint);
   panel.fillRect(215,y+17,14,13,mint);
   for(int j=0;j<3;j++)panel.fillRect(233,y+17+5*j,18,3,mint);
 }
 if(passive&&!data35.length()){
   label(state?("News laden ..."):("Keine News"),233,233,28);
   return;
 }
 if(settings){
 title("News · Themen");
 for(int i=0;i<6;i++)button(10+i,names[i],233,123+i*43,264,39,mask&(1<<i));
 button(2,"Übernehmen",233,394,214,44,true);return;}
 if(!data35.length()){
 title(state?"News laden ...":"Keine News");
 if(!state){button(2,"Erneut laden",233,200,220);button(5,"Themen",233,280,220);}
 back();return;}
 int end=data35.indexOf('\n',item),sep=data35.indexOf('|',item);
 if(end<0||sep<=item||sep>=end){
  data35="";item=offset=0;reading=false;
  if(passive){label("Keine News",233,233,28);return;}
  title("Keine News");label("Meldung nicht lesbar",233,174);
  button(2,"Erneut laden",233,253,226);back();return;
 }
 String s=reading?data35.substring(sep+1,end):data35.substring(item,sep);
 int divider=data35.indexOf(" - ",sep+1);
 String source=divider>sep&&divider<end?data35.substring(sep+1,divider):String("");
 int date=source.indexOf(" · ");
 if(date>0)source=source.substring(0,date);
 if(inReader()){
   if(divider>sep&&divider<end)s=data35.substring(divider+3,end);
   if(!s.length())s=data35.substring(item,sep);
   unsigned pos=0;int row=0;
   while(pos<s.length()){
     unsigned start=pos,space=pos;int width=0;
     while(pos<s.length()){
       unsigned before=pos;auto ch=letter(s,pos);
       width+=*glyph(ch,20);
       if(width>312){pos=space>start?space:before;break;}
       if(ch==' ')space=pos;
     }
     if(row>=scrollLine&&row<scrollLine+10){
       String line=s.substring(start,pos);line.trim();
       label(line,233,101+25*(row-scrollLine),20,white,316);
     }
     row++;
   }
   lastLine=row>10?row-10:0;
   if(lastLine){
     panel.fillRoundRect(400,135,4,162,2,muted);
     panel.fillRoundRect(400,135+126*scrollLine/lastLine,4,36,2,mint);
   }
   label(source,233,355,20,muted,295);
   button(1,"Zurück",233,401,164,46,true);
   return;
 }
 if(passive){
   unsigned pos=0,starts[8]={};
   int rows=0;
   while(pos<s.length()&&rows<7){
     unsigned start=pos,space=pos;int width=0;
     while(pos<s.length()){
       unsigned before=pos;auto ch=letter(s,pos);
       width+=*glyph(ch,28);
       if(width>328){pos=space>start?space:before;break;}
       if(ch==' ')space=pos;
     }
     starts[++rows]=pos;
   }
   for(int r=0;r<rows;r++){
     String line=s.substring(starts[r],starts[r+1]);line.trim();
     if(r==rows-1&&pos<s.length())line+="...";
     label(line,233,215+(2*r-rows+1)*16,28,white,344);
   }
   if(source.length())label(source,233,343,20,muted,310);
   label("Zum Lesen einmal tippen",233,382,20,mint,310);
   keys[nk++]={233,215,356,226,3};
   return;
 }
 label(source=="Nookik"?"Nookik":names[topic],233,55,20,mint);
 if(source.length())label(source,233,416,20,muted,235);
 unsigned i=offset;
 for(int row=0;row<7&&i<s.length();row++){
 unsigned start=i,space=i;int w=0;
 while(i<s.length()){
 unsigned before=i;auto ch=letter(s,i);w+=*glyph(ch,28);
 if(w>324){i=space>start?space:before;break;}
 if(ch==' ')space=i;}
 label(s.substring(start,i),233,91+row*31,28);}
 nextOffset=i;
 keys[nk++]={233,181,360,215,3};
 button(3,i<s.length()?"Weiter":reading?"Titel":"Lesen",157,319,132,44,true);
 button(4,"Nächste",309,319,132,44);
 button(1,"Zurück",169,369,117,42);button(5,"Themen",297,369,117,42);
}
void act(int id){
 if(passive&&id==3&&!state&&data35.length()){
   passive=false;reading=true;offset=-1;scrollLine=lastLine=0;return;
 }
 if(inReader()){if(id==1){reading=false;offset=0;page=0;}return;}
 if(id==1){page=passive?0:19;passive=false;return;}
 passive=false;
 if(state)return;
 if(id==5)settings=true;
 if(settings&&id>=10&&id<16){int m=mask^(1<<(id-10));if(m)mask=m;}
 if(id==2){prefs.putInt("news35",mask);open();}
 if(id==3){
 int end=reading?data35.indexOf('\n',item):data35.indexOf('|',item);
 int start=reading?data35.indexOf('|',item)+1:item;
 if(nextOffset<end-start)offset=nextOffset;
 else {reading=!reading;offset=0;}}
 if(id==4){
 reading=false;offset=0;item=data35.indexOf('\n',item)+1;
 if(item>=data35.length()){topic=(topic+1)%6;open();}}
}
}
