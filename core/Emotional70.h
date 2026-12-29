// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "EmotionState.h"
#include "Relationship52.h"
#include "Body59.h"

namespace Nookik70 {
enum Input { Idle, Touch, Stroke, Tickle, Motion, Noise, Greet, Social, Sleep, Wake, LowBattery, Explore };
struct Profile { int play=50, curiosity=50, humor=50, movement=50; };
struct Engine {
    Emotion::State mood;
    Relation52::Story story;
    bool asleep=false;
    int face() const { return mood.expression(!asleep); }
    int gesture=Body59::Rest; // Visual hints only, never servo targets.
    bool step(int event, unsigned date, int hour, int ticks, const Profile& p) {
        if(event<Idle||event>Explore||hour<0||hour>23||ticks<0||ticks>288||
           !Diary53::dateOK(date)||date<20240101||date<story.last||
           unsigned(p.play)>100||unsigned(p.curiosity)>100||
           unsigned(p.humor)>100||unsigned(p.movement)>100)return false;
        static constexpr int events[]={Behavior::Idle,Behavior::Touch,9,10,Behavior::Motion,
            Behavior::Noise,Behavior::Greeting,Behavior::Social,Behavior::Away,Behavior::Return,13,14};
        const bool waking=asleep&&event==Wake;
        const int trait=p.curiosity>60&&p.curiosity>p.play?2:p.play>60?1:0;
        mood.evolve(Behavior::Idle,ticks,hour,!asleep,trait);
        if(event==Sleep)asleep=true;
        if(waking)asleep=false;
        gesture=Body59::Rest;
        if(asleep||event==Idle||(event==Wake&&!waking))return true;
        mood.evolve(events[event],0,hour,true,trait);
        if((event==Stroke||event==Tickle)&&story.moments<65535&&story.days<65535)
            story.add(date,event==Stroke?3:4);
        if(!p.movement||mood.energy<=22)return true;
        if(waking)gesture=Body59::Wake;
        else if(event==Tickle)gesture=p.humor<30?Body59::Nod:p.humor>70?Body59::Playful:Body59::Laugh;
        else if(event==Social||event==Greet)gesture=p.play>70?Body59::Welcome:Body59::Wave;
        else if(event==Motion||event==Explore||event==Noise)gesture=Body59::Listen;
        else if(event==Stroke||event==Touch)gesture=Body59::Lean;
        return true;
    }
};
}
