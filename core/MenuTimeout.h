// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
inline bool menuExpired(int page,bool ota,bool quizAuto,bool socialAuto,bool newsAuto,uint32_t now,uint32_t activity){
 // The rotation owns passive screens. Only interactive pages use the inactivity timer.
 if(!page||ota||page==35||page==91||page==93||page==94)return false;
 if((page==18&&quizAuto)||(page==23&&socialAuto)||(page==34&&newsAuto))return false;
 return uint32_t(now-activity)>120000u;
}
