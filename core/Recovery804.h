// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
namespace Recovery804 {
enum Decision { Wait, Confirm, Revert, Rescue };
inline uint32_t failures(bool crash,uint32_t previous,uint32_t priorSeconds){
 if(!crash)return 0;
 return priorSeconds>=120?0:previous>=2?3:previous+1;
}
inline Decision decide(bool pending,bool fallback,bool fatal,uint32_t elapsed,bool healthy){
 if(fatal)return pending&&fallback?Revert:Rescue;
 if(!pending||elapsed<60000u)return Wait;
 if(healthy)return Confirm;
 if(elapsed<90000u)return Wait;
 return fallback?Revert:Rescue;
}
}
