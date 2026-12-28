// SPDX-License-Identifier: MPL-2.0
#pragma once
// Shared by on-device teams and optional contact adapters.
const char* rank57(int n){
 const char* de[]={"Hallo!","Bekannt","Vertraut","Eingespielt","Gute Freunde","Weggefährten"};
 const char* en[]={"Hello!","Acquainted","Familiar","In sync","Good friends","Companions"};
 return englishVoice?en[n]:de[n];
}
void profile57(String who,int count,int recent57,bool greeted,bool local){
 int v=Friendship57::profile(count,recent57,greeted);
 if(v<0){title(tr("Neu laden","Refresh"));back(381);return;}
 int goal=(v>>3)&63,mask=(v>>9)&7,next=(v>>12)&7,style=v>>15;
 title(rank57(v&7));
 label(who+" · "+String(count),233,112,20,mint,314);
 label(goal?String(tr("Noch ","Next level in "))+String(goal-count)+tr(" bis zur nächsten Stufe",""):tr("Höchste Stufe","Top level"),233,145,18);
 label(mask==7?tr("Trio geschafft!","Trio complete!"):tr("Trio · letzte 3 Momente","Trio · last 3 moments"),233,186,20,mint);
 for(int i=0;i<3;i++){
  int x=113+120*i;
  bool done=mask&(1<<i);
  panel.fillRoundRect(x-56,207,112,40,17,done?mint:white);
  label(String(done?"+ ":"- ")+(i==0?tr("Spiel","Game"):i==1?tr("Geschenk","Gift"):tr("Gruß","Hello")),x,227,17,bg,108);
 }
 label(style==1?tr("Ihr spielt oft zusammen","You often play together"):style==2?tr("Ihr schenkt euch gern etwas","You like giving gifts"):style==4?tr("Ihr grüßt euch oft","You often say hello"):tr("Euer gemeinsamer Mix","Your shared mix"),233,274,18);
 String tip=next==1?tr("Spiel","Game"):next==2?tr("Geschenk","Gift"):tr("Tagesgruß","Daily hello");
 if(local)button(218,String(tr("Idee: ","Try: "))+tip,233,324,268,44,true);
 else label(String(tr("Idee: ","Try: "))+tip,233,323,20,mint);
 back(382);
}
