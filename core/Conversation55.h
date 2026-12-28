// SPDX-License-Identifier: MPL-2.0
#pragma once
namespace Conversation55 {
enum Topic {Day=14,Stress,Tired,Listen,Pause,Good,Hard,Story,Another,Memory,Game,Stop,Work,Family,Neutral,More,Connect,RecallEmpty,RecallHard,RecallGood,RecallRest,RecallWork,RecallFamily,RecallDay,Fresh,Finished,Environment,Last=Environment};
inline int pack(int line,int face=3,int next=0){return line|(face<<8)|(next<<16);}
inline int step(int topic,int context,int energy,int joy,int trait){
 if(topic==Environment)return pack(61,3,context);
 if(topic>=RecallEmpty&&topic<=RecallDay){
  int next=topic==RecallHard?4:topic==RecallGood?5:topic==RecallRest?6:topic==RecallWork||topic==RecallFamily?9:3;
  return pack(53+topic-RecallEmpty,3,next);
 }
 if(topic==Fresh)return pack(34,2,7);
 if(topic==Finished)return pack(60,3,3);
 if(topic==Stop||topic==9)return pack(22,9);
 if(topic==Memory)return pack(23);
 if(topic==Day)return pack(24,3,3);
 if(topic==Stress||topic==Hard||topic==5)return pack(25,6,4);
 if(topic==Tired)return pack(26,7,6);
 if(topic==Good||topic==6)return pack(27,1,5);
 if(topic==Listen)return pack(28,3,9);
 if(topic==Pause)return pack(29,9,8);
 if(topic==Work)return pack(30,3,3);
 if(topic==Family)return pack(31,3,3);
 if(topic==Neutral)return pack(32,9,5);
 if(topic==Game)return pack(33,2,7);
 if(topic==Another)return pack(context==7?35:34,2,7);
 if(topic==Connect)return pack(36,9,4);
 if(topic==2)return pack(energy<25?37:joy>=70?38:39,energy<25?7:joy>=70?1:3,3);
 if(topic==13)return pack(40);
 if(topic==8){
  switch(context){
   case 3:return pack(24,3,3);
   case 4:case 5:return pack(28,3,9);
   case 6:return pack(29,9,8);
   case 7:return pack(35,1,7);
   case 8:return pack(41,9);
   case 9:return pack(42,3,9);
  }
 }
 if(topic==Story||topic==More){
  if(context==7)return pack(35,2,7);
  if(context==5)return pack(43,1,9);
  if(context==8)return pack(44,3,3);
  if(context==9)return pack(45,3,4);
  return pack(42,3,9);
 }
 if(topic==0)return pack(46,3,context);
 if(topic==7||(topic==8&&context==1))return pack(18+(trait>=0&&trait<=3?trait:0),2,7);
 return -1;
}
}
