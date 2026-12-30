// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <WiFi.h>
#include <ArduinoOTA.h>
#include <Update.h>
#include "Policy44.h"
#ifndef UPDATE_SIGN
#error Build with tools/build.sh to enable mandatory OTA verification
#endif

namespace Net {
uint32_t joins802=0;
struct Credentials { char ssid[33]; char pass[65]; };
Credentials saved{}, candidate{};
struct Entry { String name; bool open; };
Entry networks[32];
int count=0, first=0, progress=-1;
bool scanning=false, joining=false, online=false, enabled=false, ota=false, failed=false;
uint32_t started=0, scanStart=0, expires=0, retryAt=0, nextPaint=0;
String message, code;
void endUpdate() {
  if(ota) ArduinoOTA.end();
  ota=false; code=""; progress=-1;
}
void enable() {
  if(enabled) return;
  WiFi.persistent(false);
  WiFi.setHostname("nookik");
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(false);
  enabled=true;
}
void scan() {
  if(scanning || joining) return;
  enable();
  count=first=0;
  WiFi.scanDelete();
  scanning=WiFi.scanNetworks(true,false)==WIFI_SCAN_RUNNING;
  scanStart=millis();
  message=scanning?"Suche läuft …":"Suche fehlgeschlagen";
}
void connectTo(const char *ssid,const char *pw) {
  enable();
  if(scanning) { WiFi.scanDelete(); scanning=false; }
  memset(&candidate,0,sizeof(candidate));
  strlcpy(candidate.ssid,ssid,sizeof(candidate.ssid));
  strlcpy(candidate.pass,pw,sizeof(candidate.pass));
  WiFi.disconnect(false,false);
  WiFi.begin(candidate.ssid,candidate.pass);
  online=false;
  joining=true;
  started=millis();
  message="Verbinde …";
}
void boot() {
  if(storageOK && prefs.getBytesLength("station")==sizeof(saved)) {
    prefs.getBytes("station",&saved,sizeof(saved));
    saved.ssid[32]=saved.pass[64]=0;
    if(saved.ssid[0]) retryAt=millis()+6500;
  }
}
void forget() {
  endUpdate();
  if(storageOK && prefs.isKey("station") && !prefs.remove("station")) {
    message="Löschen fehlgeschlagen"; return;
  }
  if(enabled) { WiFi.scanDelete(); WiFi.disconnect(true,false); }
  enabled=joining=online=scanning=false;
  retryAt=0; saved={}; candidate={}; count=0;
  message="WLAN aus";
}
void beginUpdate() {
  if(!online || !WiFi.isConnected() || ota) return;
  if(!hasOTA44)return;
  static UpdaterECDSAVerifier verifier(otaPublic44,sizeof otaPublic44,HASH_SHA256);
  ArduinoOTA.setSignature(&verifier);
  char token[13];
  snprintf(token,sizeof(token),"%08lX%04lX",(unsigned long)esp_random(),(unsigned long)(esp_random()&65535));
  code=token;
  failed=false;
  ArduinoOTA.setHostname("nookik").setPassword(token).setMdnsEnabled(false);
  ArduinoOTA.onStart([](){progress=0; repaint=true;});
  ArduinoOTA.onProgress([](unsigned int done,unsigned int total){
    int pct=total?int(100ULL*done/total):0;
    if(pct!=progress && millis()-nextPaint>=240) {
      progress=pct;nextPaint=millis();paintMenu();
    }
  });
  ArduinoOTA.onError([](ota_error_t){failed=true;});
  ArduinoOTA.begin();
  expires=millis()+180000;
  ota=true;
}
void tick(uint32_t now) {
  if(retryAt && int32_t(now-retryAt)>=0 && !page && speech.load()<0 && !scanning && !joining) {
    retryAt=0;
    if(saved.ssid[0]) connectTo(saved.ssid,saved.pass);
    return;
  }
  if(!enabled) return;
  if(scanning) {
    int n=WiFi.scanComplete();
    if(n!=WIFI_SCAN_RUNNING || now-scanStart>16000) {
      for(int i=0;i<n && count<32;i++) {
        String name=WiFi.SSID(i);
        auto auth=WiFi.encryptionType(i);
        if(!name.length() || name.length()>32 || auth==WIFI_AUTH_WPA2_ENTERPRISE) continue;
        bool duplicate=false;
        for(int j=0;j<count;j++) if(networks[j].name==name) duplicate=true;
        if(!duplicate) networks[count++]={name,auth==WIFI_AUTH_OPEN};
      }
      WiFi.scanDelete();
      scanning=false;message=count?"Netz wählen":"Keine Netze";
      repaint=page!=0;
    }
  }
  if(joining && now-started>400 && WiFi.isConnected() && WiFi.SSID()==candidate.ssid) {
    joining=false;online=true;++joins802;message="Verbunden";retryAt=0;
    if(memcmp(&saved,&candidate,sizeof(saved))!=0) {
      saved=candidate;
      if(!storageOK || prefs.putBytes("station",&saved,sizeof(saved))!=sizeof(saved))
        message="Nur bis Neustart";
    }
    candidate={};repaint=page!=0;
  } else if(joining && now-started>18000) {
    joining=false;candidate={};WiFi.disconnect(false,false);
    message="Verbindung fehlgeschlagen";repaint=page!=0;
    if(saved.ssid[0]) retryAt=now+60000;
  }
  if(online && !WiFi.isConnected()) {
    online=false;message="Getrennt";retryAt=now+15000;repaint=page!=0;
  }
  if(ota) {
    if(!online || failed || int32_t(now-expires)>=0) {
      endUpdate();page=4;message=failed?"Update fehlgeschlagen":"Update beendet";repaint=true;
    } else {
      ArduinoOTA.handle();
      static uint32_t last=0;
      if(now-last>1000) {last=now;repaint=true;}
    }
  }
}
}
