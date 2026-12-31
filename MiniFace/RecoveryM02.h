// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Recovery804.h"
// Override the Arduino weak hook: let the application perform the OTA health check.
extern "C" bool verifyRollbackLater(void){return true;}
namespace Rescue804 {
struct History { uint32_t magic,failures; };
RTC_NOINIT_ATTR static History history;
bool safe=false,pending=false,fallback=false,hasScreen=false,hasPanel=false;
uint32_t started=0;
void boot(){
 auto reason=esp_reset_reason();
 bool crash=reason==ESP_RST_PANIC||reason==ESP_RST_INT_WDT||reason==ESP_RST_TASK_WDT||reason==ESP_RST_WDT;
 uint32_t count=history.magic==0x804fa311u?history.failures:0;
 history={0x804fa311u,Recovery804::failures(crash,count,Diag802::priorSeconds)};
 esp_ota_img_states_t state;
 auto running=esp_ota_get_running_partition();
 pending=running&&esp_ota_get_state_partition(running,&state)==ESP_OK&&state==ESP_OTA_IMG_PENDING_VERIFY;
 fallback=pending&&esp_ota_check_rollback_is_possible();
 started=millis();
}
void rescue(){
 safe=true;
 Serial.println("Nookik Recovery 11.1.0-rc1 - hold screen 2s or send R");
 if(!hasScreen)return;
 screen.fillScreen(0x0843);
 if(!hasPanel)return;
 screen.setBrightness(130);
 panel.fillScreen(UI::bg);
 UI::label("Nookik 11.1.0-rc1",233,105,20,UI::mint);
 UI::label(englishVoice?"Safe mode":"Sicherer Modus",233,165,28);
 UI::label(String("Reset ")+int(esp_reset_reason())+" / "+int(Diag802::previous),233,217);
 UI::label(englishVoice?"Hold for 2 seconds":"2 Sekunden halten",233,285);
 UI::label(englishVoice?"Restart":"Neustart",233,323,20,UI::mint);
 panel.flush();
}
void check(bool fatal){
 using namespace Recovery804;
 auto elapsed=uint32_t(millis()-started);
 if(!fatal&&elapsed>=120000u)history.failures=0;
 auto action=decide(pending,fallback,fatal,elapsed,storageOK&&touchOK&&busFaults==0);
 if(action==Wait)return;
 if(action==Confirm&&esp_ota_mark_app_valid_cancel_rollback()==ESP_OK){
  pending=false;return;
 }
 if(action==Revert){
  Serial.println("OTA health check failed");
  esp_ota_mark_app_invalid_rollback_and_reboot();
 }
 rescue();
}
void tick(){
 static uint32_t held=0;
 int x,y;
 if(hasPanel&&contact(x,y)){if(!held)held=millis();}else held=0;
 int key=Serial.available()?Serial.read():-1;
 if(key=='~'){char out[400];Diag802::report(out,touchResets,busFaults);Serial.println(out);}
 if(key=='R'||(held&&millis()-held>=2000u)){
  history.failures=0;ESP.restart();
 }
 delay(25);
}
}
