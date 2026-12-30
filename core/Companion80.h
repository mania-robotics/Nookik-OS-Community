// SPDX-License-Identifier: MPL-2.0
#pragma once
namespace Companion80 {
// The existing initiative scheduler grants a slot first. 0 is deliberate silence.
// 1 greeting, 2 memory, 3..5 Duo, 6 lesson, 7 check-in.
inline int choose80(int slot,int flags,int joy,int energy,int curiosity,int social,int level,int favourite,int ritual,int memory,int lesson,int practice,int play,int curious,int talk,int drive,int care,int penalty,int count){
 if(!slot||!(flags&1)||energy<30||drive<10)return 0;
 if(slot==1)return (flags&2)?1:0;
 if(penalty>=3&&energy<60)return 0;
 int best=105+penalty*12;
 int choice=0;
 if((flags&4)&&memory){
  int value=care+level*9+(energy<50?50:20)+(slot==2?38:0);
  if(value>best){best=value;choice=2;}
 }
 if((flags&8)&&energy>=42&&joy>=35){
  int value=play+energy+(ritual>=0&&ritual<3?40:0)+(slot>=3&&slot<=5?10:0);
  if(value>best){
   best=value;
   choice=ritual>=0&&ritual<3?3+ritual:favourite>=0&&favourite<3?3+favourite:curiosity>55?4:3;
  }
 }
 if((flags&64)&&lesson&&energy>=50&&joy>=35){
  int value=curious+curiosity+(practice?35:10)+(ritual==6?45:0);
  if(value>best){best=value;choice=6;}
 }
 if((flags&32)&&energy>=35){
  int value=talk+social+level*6+(joy<40?50:0)+(count%3==1?15:0);
  if(value>best)choice=7;
 }
 return choice;
}
// 10..14 are read-only previews. A preview never marks a routine done.
inline int ahead83(int current,int index,int delta,int enabled,int blocked){
 if(!enabled||blocked||index<0||index>=5||delta<1||delta>15)return current;
 int candidate=delta*10+4-index;
 return current==0||candidate<current?candidate:current;
}
inline int smart83(int slot,int choice,int ahead,int flags,int energy,int joy,int curiosity,int drive,int penalty,int lesson,int practice,int ritual,int minute){
 if(!slot||!(flags&1)||energy<30||drive<10)return 0;
 if(ahead)return 14-ahead%10;
 if(slot==1||penalty||joy<35||energy<50)return choice;
 // A practiced topic or a learned study ritual gets the next available slot.
 if((flags&64)&&lesson&&(ritual==6||(practice&&curiosity>=65&&minute<1080)))return 6;
 // Prefer a short shared activity in the evening, respecting learned preferences.
 if((flags&8)&&minute>=1080&&energy>=55&&ritual>=0&&ritual<3)return 3+ritual;
 return choice;
}
}
