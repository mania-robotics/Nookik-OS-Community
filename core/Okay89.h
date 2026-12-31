// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <math.h>
#include <stdint.h>
namespace Okay89 {
// Original two-vowel formant synthesizer at 16 kHz, with a short /k/ release.
inline int16_t sample(unsigned n){
 if(n>=8960)return 0;
 if(n>=3040&&n<4000)return n<3650?0:int16_t((int((n*2654435761u^(n*n*241u))>>16)-32768)*(4000-int(n))/1400);
 bool end=n>=4000;
 float t=float(end?n-4000:n)/16000.f,d=end?.31f:.19f;
 float u=t/d;
 float f=end?228.f-40*u:186.f+23*u;
 float phase=6.2831853f*t*(end?228.f-20*u:186.f+11.5f*u);
 float v=0;
 for(int k=1;k<=15;k++){
  float a=(k*f-(end?650-310*u:460))/135.f;
  float b=(k*f-(end?1900+460*u:880))/175.f;
  float c=(k*f-2830)/220;
  v+=sinf(k*phase)*(.28f/k+1/(1+a*a)+.52f/(1+b*b)+.13f/(1+c*c));
 }
 float env=fminf(1,fminf(20*u,6*(1-u)));
 return int16_t(12500*env*tanhf(v));
}
}
