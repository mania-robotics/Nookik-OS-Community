// SPDX-License-Identifier: MPL-2.0
#pragma once
// Freestanding Clang/WASM has no libc. Use wasm numeric instructions and three host math functions.
extern "C" float sinf(float);
extern "C" float cosf(float);
extern "C" float expf(float);
inline float fminf(float x,float y){return x<y?x:y;}
inline float fmaxf(float x,float y){return x>y?x:y;}
inline float fabsf(float x){return __builtin_fabsf(x);}
inline float sqrtf(float x){return __builtin_sqrtf(x);}
inline float ceilf(float x){return __builtin_ceilf(x);}
inline float roundf(float x){return __builtin_truncf(x+(x<0?-.5f:.5f));}
#define memcpy __builtin_memcpy
#define memset __builtin_memset
