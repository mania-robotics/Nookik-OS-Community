// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <nvs_flash.h>
#include <esp_partition.h>
namespace Privacy44 {
// Reset runs at boot before starting Wi-Fi, device services or writers.
inline bool boot(){
  Preferences mark;
  if(!mark.begin("wipe44",false))return false;
  bool pending=mark.getBool("pending",false);
  mark.end();
  if(!pending)return true;
  for(const char* name:{"spiffs","coredump"}){
    auto part=esp_partition_find_first(ESP_PARTITION_TYPE_DATA,ESP_PARTITION_SUBTYPE_ANY,name);
    if(!part||esp_partition_erase_range(part,0,part->size)!=ESP_OK)return false;
  }
  if(nvs_flash_erase()!=ESP_OK)return false;
  ESP.restart();
  return false;
}
inline bool schedule(){
  Preferences mark;
  if(!mark.begin("wipe44",false))return false;
  bool saved=mark.putBool("pending",true)==1;
  mark.end();
  if(saved)ESP.restart();
  return saved;
}
}
