// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
#include "assets.h"
#if defined(__wasm__) && defined(NOOKIK_VIRTUAL)
#include "FaceWasmMath.h"
#else
#include <math.h>
#include <string.h>
#endif

#include "Living51.h"
#include "Body59.h"
struct Face {
  Living51::Mind mind;
  Body59::Player body;
  // Left/right aperture, brow offsets, brow rotation, mouth width and height.
  using Pose = float[7];
  const Pose poses[10] = {{1, 1, 0, 0, 0, 1, 1},
                         {.85, .85, -4, -3, .025, 1.12, 1.02},
                         {0, 1, 14, -4, .04, .96, .85},
                         {.76, 1, 18, -10, .18, .72, .56},
                         {1.08, 1.08, -10, -10, 0, .49, 1.1},
                         {.64, .64, 42, 42, .49, .72, .15},
                         {.78, .78, 18, 18, -.56, .81, -.65},
                         {.38, .38, 34, 34, -.16, .65, .38},
                         {0, 0, 48, 48, 0, .68, .46},
                         {.82, .82, 6, 6, -.04, 1.08, .83}};
  Pose from = {1, 1, 0, 0, 0, 1, 1}, p = {1, 1, 0, 0, 0, 1, 1};
  unsigned index = 0;
  uint32_t start = 0, last = 0, blink = 2000, look = 1200, seed = 7381;
  bool cycle = true;
  bool livingGaze=false, engaged=false;
  uint32_t gazeSeed=5731;
  void idleLook(uint32_t now,bool sleeping,bool speaking){
    if(sleeping){tx=ty=0;look=now+400;return;}
    if(int32_t(now-look)<0)return;
    if(speaking||engaged){tx=ty=0;look=now+300;return;}
    gazeSeed=gazeSeed*1664525u+1013904223u;
    tx=int((gazeSeed>>16)%11)-5;
    ty=int((gazeSeed>>8)%5)-2;
    look=now+700+(gazeSeed>>20)%1700;
  }
  uint32_t smileAt = 0, smileSeed = 3127;
  uint32_t gestureAt=0, gestureSeed=4253;
  float side=1;
  static float pulse(float t,float rise,float hold,float fall){
    return ease(t/rise)*(1-ease((t-rise-hold)/fall));
  }
  bool chuckle = false;
  float x = 0, y = 0, tx = 0, ty = 0, mouth = 0;
  uint16_t *buf = nullptr;
  static constexpr int W = 400, H = 300;
  unsigned turns = 0;
  int width() const { return turns % 2 ? H : W; }
  int height() const { return turns % 2 ? W : H; }
  int pixelIndex(int col, int row) const {
    switch (turns) {
      case 1: return col * H + H - 1 - row;
      case 2: return (H - 1 - row) * W + W - 1 - col;
      case 3: return (W - 1 - col) * H + row;
      default: return row * W + col;
    }
  }
  uint32_t rnd() {
    seed = 1664525u * seed + 1013904223u;
    return seed >> 8;
  }
  static float ease(float z) {
    return z <= 0 ? 0 : z >= 1 ? 1 : z * z * (3 - 2 * z);
  }
  void select(unsigned n, uint32_t now) {
    if (n >= 10)
      return;
    memcpy(from, p, sizeof p);
    index = n;
    start = now;gestureAt=now+530;
    if(n==1){smileAt=now+520;chuckle=true;}
  }
  void gaze(float dx, float dy, uint32_t now) {
    tx = fminf(12, fmaxf(-12, dx));
    ty = fminf(8, fmaxf(-8, dy));
    look = now + 1600;
  }
  // Inverse mapping in fixed point. Only the central display rectangle is sent.
  void draw(int id, float cx, float cy, float sx, float sy, float angle = 0) {
    const uint16_t *tex[] = {tex0, tex1, tex2, tex3, tex4};
    const int widths[] = {143, 121, 104, 91, 105},
              heights[] = {180, 178, 50, 51, 66};
    int w = widths[id], h = heights[id];
    if (fabsf(sy) < .025f)
      return;
    const auto &m=body.motion;
    if(m.tilt||m.dx||m.dy){
      float r=m.tilt*.001f,u=cx-233,v=cy-233;
      cx+=m.dx-v*r;cy+=m.dy+u*r;angle+=r;
    }
    cx -= 32;
    cy -= 82;
    float a = cosf(angle), b = sinf(angle);
    int rx = ceilf((fabsf(a * w * sx) + fabsf(b * h * sy)) / 2) + 1;
    int ry = ceilf((fabsf(b * w * sx) + fabsf(a * h * sy)) / 2) + 1;
    int left = fmaxf(0, cx - rx), right = fminf(W, cx + rx);
    int du = roundf(4096 * a / sx), dv = roundf(-4096 * b / sy);
    for (int row = fmaxf(0, cy - ry); row < fminf(H, cy + ry); row++) {
      int u = 4096 * (w * .5f + ((left - cx) * a + (row - cy) * b) / sx);
      int v = 4096 * (h * .5f + ((row - cy) * a - (left - cx) * b) / sy);
      for (int col = left; col < right; col++, u += du, v += dv) {
        if (unsigned(u >> 12) >= unsigned(w) ||
            unsigned(v >> 12) >= unsigned(h))
          continue;
        auto color = tex[id][(v >> 12) * w + (u >> 12)];
        if (color)
          buf[pixelIndex(col, row)] = color;
      }
    }
  }
  // Three drifting Zs, drawn into the same rotated RGB565 buffer as the face.
  void dreams(uint32_t elapsed){
    for(int i=0;i<3;i++){
      float t=((elapsed%4800u+1600u*i)%4800u)/4800.f;
      float alpha=ease(t*6)*ease((1-t)*5)*ease(elapsed/780.f);
      int size=12+int(t*12);
      int cx=188+int(48*t+8*sinf(8*t+i*2.0944f)),cy=97-int(85*t);
      float tilt=.19f*sinf(t*6+i*2.0944f);
      uint16_t color=(int(13*alpha)<<11)|(int(53*alpha)<<5)|int(31*alpha);
      if(!color)continue;
      int h=size/2;
      for(int y=-h;y<=h;y++)for(int x=-h;x<=h;x++){
        if(y>-h+2&&y<h-2&&absZ(x+y)>2)continue;
        int col=cx+x-int(y*tilt),row=cy+y+int(x*tilt);
        if(unsigned(col)<W&&unsigned(row)<H)buf[pixelIndex(col,row)]=color;
      }
    }
  }
  static int absZ(int x){return x<0?-x:x;}
  void frame(uint32_t now, float speech = -1, int fixedPose = -1) {
    float dt = now - last;
    last = now;
    if (fixedPose>=0 && fixedPose<=9) {
      if(index!=unsigned(fixedPose))select(fixedPose,now);
    } else if (cycle && now - start >= (index == 2 ? 1250u : 3200u))
      select((index + 1) % 9, now);
    float f = ease((now - start) / 510.f);
    for (int i = 0; i < 7; i++)
      p[i] = from[i] + f * (poses[index][i] - from[i]);
    // Animate within the selected expression. Use a separate clock for laughter.
    float lift=0, breath=0;
    if(index!=0 && index!=8){
      breath=f*sinf((now%20000u)*.00157079633f);
      p[2]-=breath*1.6f;
      p[3]-=breath*1.6f;
    }
    if(index==1){
      int32_t elapsed=now-smileAt;
      if(elapsed>1120){
        smileSeed=1664525u*smileSeed+1013904223u;
        smileAt=now+3200+(smileSeed>>8)%4900;
        chuckle=(smileSeed&4)!=0;
      }else if(elapsed>=0){
        float t=elapsed;
        float grin=ease(t/235.f)*(1-ease((t-420)/550.f));
        float echo=chuckle?ease((t-490)/145.f)*(1-ease((t-635)/320.f)):0;
        lift=grin+.38f*echo;
        float squint=ease(t/180.f)*(1-ease((t-325)/310.f));
        p[0]*=1-.96f*squint;
        p[1]*=1-.94f*squint;
        p[2]-=6*lift;p[3]-=5*lift;
        p[5]+=.09f*grin;
        p[6]+=.17f*grin+.09f*echo;
      }
      p[6]+=.035f*breath;
    }
    // A gesture never changes the selected mood or the speech envelope.
    float dx=0,dy=0,nod=0,soft=0;
    if(index==3||index==6||index==7||index==9){
      int32_t ageMs=now-gestureAt;
      if(ageMs>3200){
        gestureSeed=1664525u*gestureSeed+1013904223u;
        gestureAt=now+950+(gestureSeed>>8)%3400;
        side=-side;
      }else if(ageMs>=0){
        float t=ageMs;
        if(index==3){ // Follow a detail, raise one brow, then check the other side.
          float focus=pulse(t,280,620,480);
          float check=pulse(t-1260,310,320,680);
          dx=side*(8*focus-7*check);dy=-5*focus+3*check;
          p[2]+=9*focus-8*check;p[3]-=6*focus-11*check;
          p[0]+=.16f*focus-.08f*check;p[1]-=.12f*check;
          p[5]-=.12f*focus;p[6]+=.22f*focus;
        }else if(index==7){ // Slow eyelids and a delayed recovery from a nod.
          float droop=pulse(t,980,340,780);
          nod=10*pulse(t-240,970,180,1020);
          p[0]*=1-droop;p[1]*=1-droop;
          p[2]+=6* droop;p[3]+=6*droop;
          p[5]-=.19f*droop;p[6]+=.51f*pulse(t-300,820,170,700);
        }else if(index==6){ // Looking down, then a short glance back up.
          float down=pulse(t,750,640,760);
          float up=pulse(t-1900,420,120,680);
          dy=11*down-5*up;dx=side*4*down;
          p[0]-=.12f*down;p[1]-=.12f*down;
          p[4]-=.08f*up;p[2]-=5*up;p[3]-=5*up;
          p[5]-=.08f*down;p[6]-=.09f*down;
        }else{
          soft=pulse(t,720,250,1010);
          p[0]*=1-.96f*soft;p[1]*=1-.96f*soft;
          p[5]+=.06f*soft;p[6]+=.12f*soft;
          nod=3*pulse(t-250,710,90,1160);
        }
      }
    }
    if(livingGaze)idleLook(now,fixedPose==8,speech>=0);
    else if (int32_t(now - look) >= 0) {
      tx = rnd() % 2 ? int(rnd() % 19) - 9 : 0;
      ty = tx ? int(rnd() % 9) - 4 : 0;
      look = now + 850 + rnd() % 2100;
    }
    // Apply motion after emotion selection, before drawing the original textures.
    if(mind.mode!=Living51::Normal && speech<0){
      float t=float(now-mind.started), d=mind.side;
      float wave=sinf((now%24000)*.001309f);
      nod+=1.7f*wave;
      if(mind.mode==Living51::Sleep||mind.mode==Living51::Rest){
        tx=ty=0;
        float close=ease(t/950.f)*(mind.mode==Living51::Sleep?1.f:.22f);
        p[0]*=1-close;p[1]*=1-close;
      }else if(mind.mode==Living51::Wake){
        p[0]*=ease(t/680.f);p[1]*=ease((t-360)/870.f);
        nod-=3*pulse(t,520,120,940);
      }else{
        float a=pulse(t,700,2450,1050);
        if(mind.mode==Living51::Follow){
          tx=d*a*14*cosf(.0015f*t);ty=-7*a*sinf(.002f*t);
        }else if(mind.mode==Living51::Peek){
          tx=d*14*a;ty=-5*a;p[d>0?1:0]+=0.09f*a;
          p[d>0?3:2]-=5*a;
        }else{
          tx=d*5*a;ty=0;nod+=4*a*sinf(.003f*t);
        }
      }
    }
    // Explicit, silent display preview. Leave the emotional state untouched.
    if(body.showing(now)&&speech<0&&index!=8&&mind.mode!=Living51::Sleep){
      uint32_t elapsed=now-body.started;
      int part=Body59::part(body.kind,elapsed);
      float t=elapsed%2400;
      float amount=ease(t/320.f)*(1-ease((t-1850)/550.f));
      if(part==Body59::Laugh){
        float beat=.5f-.5f*cosf(t*.010472f);
        float squeeze=amount*(.4f+.6f*beat);
        p[0]*=1-.98f*squeeze;p[1]*=1-.98f*squeeze;
        p[5]+=(1.24f-p[5])*amount;
        p[6]+=(.45f+.83f*beat-p[6])*amount;
        lift+=squeeze;nod-=9*squeeze;
      }else if(part==Body59::Wave){
        p[0]*=1-amount;dx+=12*amount;
      }else if(part==Body59::Stretch){
        p[0]*=1-.94f*amount;p[1]*=1-.94f*amount;
        p[5]+=(.6f-p[5])*amount;p[6]+=(1.18f-p[6])*amount;
      }else if(part==Body59::Listen){p[2]-=18*amount;dx-=15*amount;}
      else if(part==Body59::Lean){p[0]*=1-.6f*amount;p[1]*=1-.6f*amount;}
      else if(part==Body59::Nod)nod+=body.motion.dy*2;
    }
    float k = 1 - expf(-dt / 65);
    x += (tx - x) * k;
    y += (ty - y) * k;
    int32_t age = now - blink;
    float shut = ease(age / 82.f) * (1 - ease((age - 104) / 145.f));
    if (age > 250)
      blink = now + (rnd() % 11 ? 2300 + rnd() % 3400 : 100);
    memset(buf, 0, W * H * 2);
    for (int j = 0; j < 2; j++) {
      float px = j ? 351 : 128, op = p[j] * (1 - shut),
            g = ease((p[j] - .15f) / .55f);
      if (op > .09f)
        draw(j, px + (x+dx) * g, 248 + (y+dy) * g + nod - 4*lift - breath, 1, op);
      else
        draw(j + 2, px, 251 + nod - 4*lift, 1.1f, soft>.5f || lift>.2f || p[5] > 1.15f ? 1.18f : -.86f);
      draw(j + 2, px + x * g * .38f, 135 + nod + p[2 + j] + y * g * .32f, 1, 1,
           j ? -p[4] : p[4]);
    }
    float target = speech < 0 ? p[6] : .13f + 1.12f * fminf(1, speech);
    mouth += (target - mouth) * (1 - expf(-dt / 38));
    draw(4, 248, 326 + nod - 5*lift - breath + 5 * fmaxf(0, speech),
         p[5] * (1 - .25f * fmaxf(0, speech)), mouth);
    if(speech<0&&(mind.mode==Living51::Sleep||index==8))
      dreams(now-(mind.mode==Living51::Sleep?mind.started:start));
  }
  static float level(const int16_t *pcm, unsigned n) {
    float power = 0;
    for (unsigned i = 0; i < n; i++)
      power += float(pcm[i]) * pcm[i];
    return n ? sqrtf(fminf(1, fmaxf(0, (sqrtf(power / n) - 100) / 5000))) : 0;
  }
};
