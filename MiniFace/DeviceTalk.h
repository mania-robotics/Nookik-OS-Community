// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Dialog.h"
#include "Memory76.h"
// Only called by the authenticated local companion. No raw chat history.
namespace DeviceTalk {
int pose=-1;
uint32_t until=0;
bool voicing=false;
int current(uint32_t now){
  if(voicing && speech.load()<0)voicing=false;
  if(!voicing && int32_t(now-until)>=0)pose=-1;
  return pose;
}
String response(int id,const String &detail){
  switch(id){
    case 61:return Env56::description();
    case 53:return englishVoice?"I don't have a topic in mind right now. What would you like to talk about?":"Ich habe gerade kein Thema im Kopf. Wovon möchtest du erzählen?";
    case 54:return englishVoice?"We were talking about a difficult moment. How are you feeling about it now?":"Es ging um einen schwierigen Moment. Wie geht es dir inzwischen damit?";
    case 55:return englishVoice?"You mentioned something good. What would you like to remember about it?":"Du hast von etwas Schönem erzählt. Was möchtest du davon in Erinnerung behalten?";
    case 56:return englishVoice?"We were talking about feeling tired. Would a break help now?":"Es ging um Müdigkeit. Würde dir jetzt eine Pause guttun?";
    case 57:return englishVoice?"You mentioned work or school. What happened next?":"Du hattest die Arbeit oder Schule erwähnt. Wie ging es weiter?";
    case 58:return englishVoice?"We were talking about people close to you. What's on your mind?":"Wir haben über Menschen gesprochen, die dir nahestehen. Was beschäftigt dich dabei?";
    case 59:return englishVoice?"We were talking about your day. How would you describe it now?":"Wir haben über deinen Tag gesprochen. Wie würdest du ihn jetzt beschreiben?";
    case 60:return englishVoice?"I'm out of new ideas for now. Shall we talk about your day instead?":"Mir fällt gerade nichts Neues ein. Wollen wir stattdessen über deinen Tag sprechen?";
    case 22:return englishVoice?"Of course. Let's leave it there for now.":"Alles klar. Wir lassen es für jetzt dabei.";
    case 23:return englishVoice?"I can't find an earlier entry. You can turn on the diary if you like.":"Ich finde keinen früheren Eintrag. Wenn du möchtest, kannst du das Tagebuch einschalten.";
    case 24:return englishVoice?"How was your day? What stands out most?":"Wie war dein Tag für dich? Was ist dir besonders im Kopf geblieben?";
    case 25:return englishVoice?"That sounds like a hard moment. Shall I just listen, or would you like a breather?":"Das klingt nach einem schweren Moment. Soll ich einfach zuhören, oder möchtest du kurz durchatmen?";
    case 26:return englishVoice?"You sound tired. Shall we take a moment to rest?":"Du klingst müde. Wollen wir einen Moment Pause machen?";
    case 27:return englishVoice?"I'm glad! Want to tell me what made it special?":"Das freut mich! Magst du mir erzählen, was so schön war?";
    case 28:return englishVoice?"I'm listening. Share as much or as little as you like.":"Ich höre zu. Erzähl so viel oder so wenig, wie du möchtest.";
    case 29:return englishVoice?"Take your time. Breathe at your own pace. Let me know when you're ready.":"Lass dir Zeit. Atme in deinem Tempo. Sag mir, wenn du so weit bist.";
    case 30:return englishVoice?"How did it go today? Did anything in particular stay with you?":"Wie lief es heute? Gab es etwas, das dir besonders im Kopf geblieben ist?";
    case 31:return englishVoice?"What was spending time with them like for you?":"Wie war die Zeit mit ihnen für dich?";
    case 32:return englishVoice?"Some days are like that. Was there a small bright spot?":"Manche Tage sind einfach so. Gab es trotzdem einen kleinen Lichtblick?";
    case 33:return englishVoice?"A little game! Can you spot three things of the same colour in ten seconds?":"Ein Suchspiel! Findest du in zehn Sekunden drei Dinge in derselben Farbe?";
    case 34:return englishVoice?"Try drawing a little star with your other hand. How did it turn out?":"Probier mal, mit der anderen Hand einen kleinen Stern zu zeichnen. Wie sieht er aus?";
    case 35:return englishVoice?"Look around. What would fit best in a tiny time capsule?":"Schau dich um. Was würde hier am besten in eine winzige Zeitkapsel passen?";
    case 36:return englishVoice?"I'm here. Would you like to tell me who or what you miss?":"Ich bin hier. Möchtest du erzählen, wen oder was du gerade vermisst?";
    case 37:return englishVoice?"I'm a little tired. How are you today?":"Ich bin gerade etwas müde. Wie geht es dir heute?";
    case 38:return englishVoice?"I'm in a great mood! How was your day?":"Mir geht es richtig gut! Und wie war dein Tag?";
    case 39:return englishVoice?"I'm curious about what you've been up to. How was your day?":"Ich bin neugierig, was du erlebt hast. Wie war dein Tag?";
    case 40:return englishVoice?"Tell me about your day, or ask about a memory, an idea, your hobby or the time.":"Erzähl mir von deinem Tag oder frag mich nach einer Erinnerung, einer Idee, deinem Hobby oder der Uhrzeit.";
    case 41:return englishVoice?"Glad you're back. We can take it slowly.":"Schön, dass du wieder da bist. Wir können es ruhig angehen lassen.";
    case 42:return englishVoice?"What mattered most to you about that?":"Was war dir dabei besonders wichtig?";
    case 43:return englishVoice?"Which part would you like to experience again?":"Welchen Teil davon würdest du gern noch einmal erleben?";
    case 44:return englishVoice?"How do you feel after that break?":"Wie geht es dir jetzt nach der Pause?";
    case 45:return englishVoice?"Thanks for telling me. Would you like me to keep listening?":"Danke, dass du mir das erzählst. Soll ich noch weiter zuhören?";
    case 46:return englishVoice?"I'm not sure what you mean. Could you rephrase it or choose a reply below?":"Ich bin mir nicht sicher, was du meinst. Magst du es anders sagen oder eine Antwort unten auswählen?";
    case 47:return englishVoice?"We played Your Turn together. Remember?":"Wir haben zusammen „Dein Zug“ gespielt. Weißt du noch?";
    case 48:return englishVoice?"We tried the team quiz together.":"Wir haben uns zusammen am Teamquiz versucht.";
    case 49:return englishVoice?"We made a greeting card together.":"Wir haben zusammen eine Grußkarte gestaltet.";
    case 50:return englishVoice?"I remember you stroking me.":"Du hast mich gestreichelt. Daran erinnere ich mich.";
    case 51:return englishVoice?"You tickled me. That was fun!":"Du hast mich gekitzelt. Das war lustig!";
    case 52:return englishVoice?"You fed me. Thank you!":"Du hast mich gefüttert. Danke dafür!";
    case 1:return String(localText("Hallo"))+(detail.length()?" "+detail:String(""))+localText("! Lust auf eine kleine Idee?");
    case 3:return detail.length()?localText("Du heißt ")+detail+".":String(localText("Trage deinen Namen unter Mein Gesprächsprofil ein."));
    case 4:return detail.length()?localText("Dein Hobby ist ")+detail+".":String(localText("Welches Hobby hast du? Trag es im Gesprächsprofil ein."));
    case 5:return localText("Das klingt schwer. Möchtest du einen Moment mit mir durchatmen?");
    case 6:return localText("Wie schön! Hast du Lust auf eine gemeinsame Idee?");
    case 9:return localText("In Ordnung. Ich bin hier.");
    case 10:return localText("Bis bald!");
    case 11:{
      time_t t=time(nullptr);tm local{};
      if(t<1704067200||!localtime_r(&t,&local))return localText("Meine Uhr wird noch gestellt.");
      char buf[40];snprintf(buf,sizeof(buf),localText("Es ist %d Uhr %02d."),local.tm_hour,local.tm_min);return buf;
    }
    case 12:return localText("Sehr gerne!");
    case 13:return localText("Frag nach meiner Stimmung oder der Uhrzeit. Oder erzähl mir, wie es dir geht.");
    case 14:return localText("Ich bin etwas müde. Zeit für eine Pause.");
    case 15:return localText("Ich bin richtig gut gelaunt!");
    case 16:return localText("Mir geht es gut. Ich bin neugierig auf deinen Tag.");
    case 17:return localText("Lass uns kurz still sein. Atme in deinem eigenen Tempo.");
    case 18:return detail.length()?localText("Wie wäre es mit fünf Minuten für ")+detail+"?":String(localText("Zeichne meinen Gesichtsausdruck mit drei Strichen."));
    case 19:return localText("Kannst du mein Zwinkern nachmachen?");
    case 20:return localText("Finde etwas in deiner Nähe, das genauso rund ist wie mein Display.");
    case 21:return localText("Lausche für zehn Sekunden. Welches Geräusch ist am leisesten?");
    default:return localText("Das habe ich noch nicht verstanden. Frag mich nach einer Idee oder sag Hilfe.");
  }
}
int answer(const char* c,char *out){
  // Two decimal intent digits, pending question, voice flag, optional UTF-8 hex.
  size_t len=strlen(c);
  if(len<4||len>132||len%2||!isdigit(c[0])||!isdigit(c[1])||
     c[2]<'0'||c[2]>'9'||(c[3]!='0'&&c[3]!='1'))return 400;
  int intent=(c[0]-'0')*10+c[1]-'0';
  if(intent>Conversation55::Last)return 400;
  if(speech.load()>=0||greetingPending||SocialMood::visible)return 409;
  String detail;
  for(size_t i=4;i<len;i+=2){
    if(!isxdigit(c[i])||!isxdigit(c[i+1]))return 400;
    char pair[]={c[i],c[i+1],0};int v=strtol(pair,nullptr,16);
    if(v<32||v==127||v==34||v==92)return 400;
    detail+=(char)v;
  }
  int values[6];LocalBehavior::readFeelings(values);
  int result=Dialog17::decide(intent,c[2]-'0',values[1],values[0],LocalBehavior::profile.trait());
  int line=result&255;
  if(line==23){
    namespace D=UI::DiaryUI53;
    D::load();
    auto day=UI::RhythmUI::calendar().day;
    if(D::on&&!D::error)for(int i=0;i<D::book.count;i++){
      const auto &entry=D::book.days[i];
      if(entry.date>=day)continue;
      line=47+__builtin_ctz(unsigned(entry.mask));
      if(entry.star)break;
    }
  }
  static Memory76::Recall recall;
  String text=response(line,detail);
  if(!Evo75::issue&&(intent==23||intent==19||intent==6||intent==24)){
    const auto& b=Evo75::book;
    int i=recall.pick(b,intent==23?23:line,UI::RhythmUI::calendar().day);
    if(i>=0){
      const auto& e=b.log[i];
      char stamp[24];
      snprintf(stamp,sizeof stamp,"%02u.%02u.%04u · ",unsigned(e.date%100),unsigned(e.date/100%100),unsigned(e.date/10000));
      String memory=String(stamp)+Memory76::phrase(e.kind,englishVoice);
      if(intent==23)text=memory;
      else text=memory+" "+text;
    }
  }
  if(intent==24||intent==1){
   static uint32_t greeted77=0;
   int slot77=0;auto day77=R77::today(slot77);
   if(intent==24||day77>greeted77){
    String hint=Evo75::suggestion();
    if(hint.length()){
     text=intent==24?hint:String(englishVoice?"Hello! ":"Hallo! ")+hint;
     greeted77=day77;
    }
   }
  }
  pose=(result>>8)&255;until=millis()+4200;
  UI::activity=millis();
  voicing=!englishVoice&&c[3]=='1'&&speaker&&volumePct.load()&&FeedBank::ready.load()&&NoticeVoice::letterAudio(text);
  if(voicing){
    stopVoice=false;audioError=false;NoticeVoice::active=true;speech=0;xTaskNotifyGive(speaker);
  }
  snprintf(out,416,"{\"answer\":\"%s\",\"next\":%d,\"pose\":%d,\"spoken\":%d}",text.c_str(),result>>16,pose,voicing);
  return 200;
}
}
