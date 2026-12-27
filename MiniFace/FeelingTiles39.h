// SPDX-License-Identifier: MPL-2.0
#pragma once
namespace UI {
void feelingTiles39(){
 int v[6];LocalBehavior::readFeelings(v);
 const char* names[]={"Stimmung","Energie","Neugier","Bindung","Kontakt","Fokus"};
 const uint16_t colors[]={0xfcb7,0xfde9,0x4ff8,0xc49f,0x65ff,0x9f4d};
 label("Gefühle",233,54,28);
 for(int i=0;i<6;i++){
  int x=105+i%3*128,y=143+i/3*141,h=y-18;
  uint16_t c=colors[i];
  panel.fillCircle(x,y,52,mix(bg,c,2));
  panel.drawCircle(x,y,51,mix(bg,c,5));
  for(int j=0;j<v[i];j++){
   float a=j*.06283185f;
   panel.fillCircle(x+roundf(51*sinf(a)),y-roundf(51*cosf(a)),2,c);
  }
  if(i==0){
   panel.fillCircle(x-6,h-4,2,c);panel.fillCircle(x+6,h-4,2,c);
   for(int a=-9;a<=9;a++)panel.fillCircle(x+a,h+8-a*a/16,1,c);
  }else if(i==1){
   panel.fillTriangle(x+4,h-14,x-10,h+2,x+3,h+2,c);
   panel.fillTriangle(x-4,h+14,x+10,h-2,x-3,h-2,c);
  }else if(i==2){
   panel.fillCircle(x-3,h-3,10,c);panel.fillCircle(x-3,h-3,7,mix(bg,c,2));
   for(int a=4;a<=11;a++)panel.fillCircle(x+a,h+a,2,c);
  }else if(i==3){
   panel.fillCircle(x-6,h-4,7,c);panel.fillCircle(x+6,h-4,7,c);
   panel.fillTriangle(x-12,h,x+12,h,x,h+12,c);
  }else if(i==4){
   panel.fillRoundRect(x-14,h-10,28,18,6,c);
   panel.fillTriangle(x-8,h+6,x-8,h+13,x+1,h+6,c);
   for(int j=-7;j<=7;j+=7)panel.fillCircle(x+j,h-1,2,bg);
  }else{
   panel.fillCircle(x,h,12,c);panel.fillCircle(x,h,9,mix(bg,c,2));panel.fillCircle(x,h,5,c);
  }
  label(String(v[i]),x,y+15,28,white);
  label(names[i],x,y+70,20,c,122);
 }
}
}
