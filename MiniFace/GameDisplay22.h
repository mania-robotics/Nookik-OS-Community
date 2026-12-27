// SPDX-License-Identifier: MPL-2.0
const char *gameTitles[]={"Magic Ball","Münzwurf","Memory","Reaktion","Glücksrad"};
const char *oracles[]={"Ja!","Frag später","Eher nicht","Vielleicht","Ganz sicher","Nein"};

void drawGame(){
 auto &g=game;
 unsigned now=millis();g.step(0,now,0);
 bool active=g.phase==1,done=g.phase==2;
 float t=g.progress(now)*.001f;
 if(g.kind==6){
  for(int i=0;i<8;i++){
   unsigned c=g.cell(i);
   button(130+i,c?String(c):String("?"),125+i%4*72,164+i/4*76,65,66,c!=0,28);
  }
  label((done?String(localText("Gelöst · ")):String(""))+String(g.turns)+localText(" Züge"),233,295,20);
  button(129,"Neu",233,339,160,40);
  return;
 }
 String action=done?"Nochmal":"Start";
 if(g.kind==4){
  panel.fillCircle(233,206,87,0x2130);
  panel.fillCircle(233,206,73,0x3010);
  int offset=active?int(20*sinf(t*25)):0;
  label(done?oracles[g.result]:"?",233+offset,206,done?20:28,white,146);
  action="Fragen";
 }else if(g.kind==5){
  int w=active?int(68*fabsf(cosf(t*25.13274f)))+4:72;
  for(int x=-w;x<=w;x++){
   int h=int(72*sqrtf(fmaxf(0,1-float(x*x)/(w*w))));
   panel.drawLine(233+x,207-h,233+x,207+h,0xfe47);
  }
  if(!active)label(done?(g.result?"Zahl":"Kopf"):"?",233,207,28,bg);
  action="Werfen";
 }else if(g.kind==7){
  label(active?"Warte ...":g.phase==3?"JETZT!":g.phase==4?"Zu früh":done?String(g.result)+" ms":"Bereit?",233,195,28);
  button(129,active||g.phase==3?"Tippen":"Start",233,282,260,86,g.phase==3,28);return;
 }else{
  panel.fillCircle(233,202,85,card);
  for(unsigned i=0;i<6;i++){
   float angle=(i+t*(18-g.result))*1.04719755f;
   int x=233+int(60*sinf(angle)),y=202-int(60*cosf(angle));
   panel.fillCircle(x,y,19,done&&g.result==i?mint:muted);
   label(String(i+1),x,y,20,bg);
  }
  panel.fillTriangle(222,108,244,108,233,126,mint);
  label(done?pack.wheel[g.result]:"?",233,202,20,white,80);
  action="Drehen";
 }
 button(129,active?String("..."):action,233,322,210,48,true);
}
