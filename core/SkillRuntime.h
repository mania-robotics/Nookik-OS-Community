// SPDX-License-Identifier: MPL-2.0
#pragma once
// Shared by Mini and the WebAssembly renderer. Only fixed built-in operations.
namespace SkillRuntime {
constexpr unsigned rollMs=1200;
inline unsigned remaining(unsigned duration,unsigned elapsed){
 return elapsed<duration?duration-elapsed:0;
}
inline unsigned point(unsigned correct,unsigned chosen){
 return correct>=1&&correct<=3&&correct==chosen?1:0;
}
// A sample in the top four values is retried to avoid modulo bias.
inline unsigned roll(unsigned sample){return sample>=4294967292u?0:1+sample%6;}
inline unsigned pip(unsigned result,unsigned elapsed,unsigned i){
 if(result<1||result>6||i>=6)return 0;
 float u=float(remaining(rollMs,elapsed))/rollMs;
 float spin=u*u;
 unsigned face=elapsed>=rollMs?result:1+(result-1+unsigned(17*spin))%6;
 if(i>=face)return 0;
 int x=0,y=0;
 if(!(face%2 && i==face-1)){
   x=(i%2)?39:-39;
   y=(i<2)?x:(i<4)?-x:0;
 }
 float a=spin*12.5663706f;
 float c=cosf(a),s=sinf(a);
 unsigned px=unsigned(233.5f+x*c-y*s),py=unsigned(206.5f+x*s+y*c);
 return px|(py<<10);
}
}
