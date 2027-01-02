// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <esp_https_server.h>
#include <ESPmDNS.h>
#include "DeviceTLS.h"
#include "WebUI.h"

#include "MomentAPI.h"
#include "DeviceTalk.h"
#include "RoboticsM02.h"
namespace Companion {
#include "Random38.h"
httpd_handle_t server=nullptr;
struct Request {uint32_t id, at; char auth[34], cmd[200];};
struct Reply {uint32_t id; int status; char data[416];};
QueueHandle_t incoming=nullptr, outgoing=nullptr;

esp_err_t home(httpd_req_t* r){
  httpd_resp_set_type(r,"text/html; charset=utf-8");
  httpd_resp_set_hdr(r,"Content-Encoding","gzip");
  httpd_resp_set_hdr(r,"Cache-Control","no-store");
  httpd_resp_set_hdr(r,"X-Frame-Options","DENY");
  char policy[320];
  snprintf(policy,sizeof policy,"default-src 'none'; script-src 'sha256-%s'; style-src 'unsafe-inline'; connect-src 'self' http://127.0.0.1:18920; img-src data:; frame-ancestors 'none'; base-uri 'none'; form-action 'none'",englishVoice?webENHash:webUIHash);
  httpd_resp_set_hdr(r,"Content-Security-Policy",policy);
  httpd_resp_set_hdr(r,"Referrer-Policy","no-referrer");
  httpd_resp_set_hdr(r,"X-Content-Type-Options","nosniff");
  if(englishVoice)return httpd_resp_send(r,(const char*)webEN,sizeof(webEN));
  return httpd_resp_send(r,(const char*)webUI,sizeof(webUI));
}
// HTTP callbacks never touch the display, prefs or Arduino state.
esp_err_t api(httpd_req_t* r){
  static uint32_t seq=0;
  Request q{}; q.id=++seq;
  if(r->content_len || httpd_req_get_hdr_value_str(r,"X-Nookik",q.cmd,sizeof(q.cmd))!=ESP_OK)
    return httpd_resp_send_err(r,HTTPD_400_BAD_REQUEST,"request");
  if(httpd_req_get_hdr_value_str(r,"X-Device-Key",q.auth,sizeof(q.auth))!=ESP_OK)q.auth[0]=0;
  q.at=millis();
  Reply a{};
  if(xQueueSend(incoming,&q,0)==pdTRUE){
    while(xQueueReceive(outgoing,&a,pdMS_TO_TICKS(1200))==pdTRUE){
      if(a.id!=q.id)continue;
      httpd_resp_set_type(r,"application/json");
      httpd_resp_set_hdr(r,"Cache-Control","no-store");
      httpd_resp_set_status(r,a.status==200?"200 OK":a.status==401?"401 Unauthorized":a.status==409?"409 Conflict":"400 Bad Request");
      return httpd_resp_sendstr(r,a.data);
    }
  }
  httpd_resp_set_status(r,"503 Service Unavailable");return httpd_resp_sendstr(r,"busy");
}
bool start(){
  if(!incoming)incoming=xQueueCreate(1,sizeof(Request));
  if(!outgoing)outgoing=xQueueCreate(1,sizeof(Reply));
  if(!incoming||!outgoing)return false;
  httpd_ssl_config_t cfg=HTTPD_SSL_CONFIG_DEFAULT();
  cfg.servercert=(const uint8_t*)certPem; cfg.servercert_len=sizeof(certPem);
  cfg.prvtkey_pem=(const uint8_t*)keyPem; cfg.prvtkey_len=sizeof(keyPem);
  cfg.httpd.max_open_sockets=3;
  cfg.httpd.lru_purge_enable=true;
  cfg.httpd.recv_wait_timeout=4;
  cfg.httpd.send_wait_timeout=4;
  if(httpd_ssl_start(&server,&cfg)!=ESP_OK)return false;
  httpd_uri_t root={}, endpoint={}, voice={};
  voice.uri="/voice121";voice.method=HTTP_POST;voice.handler=Stream121::api;
  root.uri="/";root.method=HTTP_GET;root.handler=home;
  endpoint.uri="/v1";endpoint.method=HTTP_POST;endpoint.handler=api;
  if(httpd_register_uri_handler(server,&voice)!=ESP_OK || httpd_register_uri_handler(server,&root)!=ESP_OK || httpd_register_uri_handler(server,&endpoint)!=ESP_OK){
    httpd_ssl_stop(server);return false;
  }
  if(storageOK && prefs.isKey("phone"))prefs.remove("phone");
  if(storageOK && prefs.getBytesLength("phone44")==32)prefs.getBytes("phone44",token,32);

  return true;
}
bool number(const char* s,int& v){
  if(!*s || strlen(s)>3)return false;
  v=0;
  while(*s){if(*s<'0'||*s>'9')return false;v=v*10+(*s++-'0');}
  return v<=100;
}
int run(const Request& q,char* out){
  const char* c=q.cmd;
  if(!Net::online||Net::ota||millis()-q.at>900)return 409;
  if(!strncmp(c,"pair=",5)){
    if(page!=12||!tries||!pin[0]||int32_t(deadline-millis())<=0)return 401;
    --tries;
    if(strcmp(c+5,pin))return 401;
    char fresh[33];
    for(int i=0;i<4;i++)snprintf(fresh+8*i,9,"%08lx",(unsigned long)esp_random());
    if(!storageOK||prefs.putBytes("phone44",fresh,32)!=32)return 409;
    robot64.clear();memcpy(token,fresh,33);pin[0]=0;tries=0;
    page=0;repaint=false;screen.fillScreen(0);
    snprintf(out,320,"{\"key\":\"%s\"}",token);
    return 200;
  }
  if(!strncmp(c,"robot1:",7))return request64(c+7,q.auth,out);
  if(!token[0]||strlen(q.auth)!=32||memcmp(token,q.auth,32))return 401;
  if(!strncmp(c,"voice121:",9)){
    const char* op=c+9;
    if(!strcmp(op,"off")){Mic84::disable90();}
    else if(Profiles61::current.paused()||Profiles61::current.id==1||Net::ota)return 409;
    else if(!strcmp(op,"link"))return Stream121::link(out);
    else if(!strcmp(op,"start")){
      if(page||Mic84::busy()||(Mic84::on&&!Mic84::auto90)||!Control85::load86()||!Stream121::begin(millis()))return 409;
      Mic84::auto90=true;Mic84::start();
      if(!Mic84::on){Mic84::auto90=false;return 409;}
      Control85::cal87={};Control85::engine->reset(-1);Control85::active=true;
    }else if(!strcmp(op,"finish")&&Stream121::stage==Stream121::Record){Stream121::finish();Mic84::stop();}
    else if(!strcmp(op,"stop")){Stream121::Guard g;if(!g.ok)return 409;Stream121::reset();Mic84::stop();}
    else if(strcmp(op,"state"))return 400;
    snprintf(out,320,"{\"online\":%d,\"stage\":%d,\"level\":%u}",int(Stream121::live(millis())),Stream121::stage.load(),Mic84::meter.level);return 200;
  }
  if(!strcmp(c,"brain120")){
    if(Profiles61::current.paused()||Profiles61::current.id==1||Net::ota)return 403;
    int e[6];LocalBehavior::readFeelings(e);
    const auto v=Personality63::values();
    snprintf(out,320,"{\"allowed\":true,\"traits\":[%d,%d,%d,%d,%d,%d,%d,%d],\"feelings\":[%d,%d,%d,%d,%d,%d]}",v[0],v[1],v[2],v[3],v[4],v[5],v[6],v[7],e[0],e[1],e[2],e[3],e[4],e[5]);return 200;
  }
  if(!strcmp(c,"touch1111")){
    snprintf(out,320,"{\"ready\":%d,\"contacts\":%u,\"stroke\":%u,\"tickle\":%u,\"reset\":%u,\"faults\":%u,\"audio\":%u,\"blocked\":%d,\"mail\":%d,\"away\":%d,\"page\":%d,\"wait\":%d}",int(touchOK),unsigned(touch1111.contacts),unsigned(touch1111.strokes),unsigned(touch1111.tickles),touchResets,busFaults,unsigned(watch1111.stalls),int(watch1111.stuck),int(Inbox::icon),int(!LocalBehavior::present),page,int(touch1111.release));return 200;
  }
  if(!strncmp(c,"studio:",7))return LocalStudio111::request(c+7,out);
  if(!strncmp(c,"nss:",4))return NssM02::status(c+4,out);
  if(!strncmp(c,"sf98:",5))return UI::Help98::request(c+5,out);
  if(!strncmp(c,"cc97:",5))return UI::Connect97::request(c+5,out);
  if(!strncmp(c,"pc96:",5))return UI::Emotional95::request96(c+5,out);
  if(!strncmp(c,"ec95:",5))return UI::Emotional95::request(c+5,out);
  if(!strncmp(c,"fc94:",5))return UI::Family94::request(c+5,out);
  if(!strncmp(c,"med93:",6))return UI::Medication::request93(c+6,out);
  if(!strncmp(c,"care91:",7))return UI::CareUI::request(c+7,out);
  if(!strncmp(c,"vc85:",5)){
    using namespace Control85;
    const char* op=c+5;
    auto fail901=[&](unsigned reason){snprintf(out,80,"{\"voiceError\":%u}",reason);return 200;};
    if(!load86())return fail901(6);
    auto index89=[](const char* s)->int{
      if(*s<'0'||*s>'9')return -2;
      if(!s[1])return s[0]-'0';
      return s[0]=='1'&&s[1]>='0'&&s[1]<='8'&&!s[2]?10+s[1]-'0':-2;
    };
    if(!strcmp(op,"off90")){
      Mic84::disable90();result=-1;
      if(Mic84::error==4)return 409;
    }else if(!strncmp(op,"auto90",6)){
      if(Mic84::on&&!Mic84::auto90)return fail901(1);
      if(!touchOK)return fail901(2);
      if(!Mic84::available)return fail901(3);
      if(!(engine->mask&1))return fail901(4);
      if(!(engine->mask&(510u|(skills89()<<9))))return fail901(5);
      Listening90::Settings next;
      if(strlen(op)!=15)return 400;
      for(int i=6;i<15;i++)if(op[i]<'0'||op[i]>'9')return 400;
      unsigned enabled=0,a=0,b=0;
      if(sscanf(op+6,"%1u%4u%4u",&enabled,&a,&b)!=3||enabled>1)return 400;
      next.enabled=true;next.quiet={int(a),int(b),bool(enabled)};
      if(!next.quiet.valid())return 400;
      if(!Mic84::store90(next))return fail901(6);
      Mic84::wait90=0;
    }else if(!strcmp(op,"say0")||!strcmp(op,"say1")){
      if(Mic84::on||!prefs.putUChar("say89",op[3]-'0'))return 409;
      speak89=op[3]=='1';
    }else if(!strncmp(op,"fix",3)){
      char prefix[24];snprintf(prefix,sizeof prefix,"fix%u:",pending88.token);
      if(strncmp(op,prefix,strlen(prefix))||correction89(pending88.token,index89(op+strlen(prefix)))!=200)return 409;
    }else if(!strncmp(op,"go",2)||!strncmp(op,"no",2)){
      char expected[16];snprintf(expected,sizeof expected,"%u",pending88.token);
      if(!ask89||Mic84::on||strcmp(op+2,expected)||!pending88.accepts(pending88.token,millis()))return 409;
      int choice=pending88.id;pending88.id=0;ask89=false;result=-1;
      if(op[0]=='g'&&!Mic84::busy()){result=choice;Control85::run(choice);}
    }else if(!strcmp(op,"clear88")){
      if(Mic84::on||!persist88({}))return 409;
      pending88.id=0;result=-1;
    }else if(!strncmp(op,"yes",3)||!strncmp(op,"bad",3)){
      char expected[16];snprintf(expected,sizeof expected,"%u",pending88.token);
      if(strcmp(op+3,expected)||!rate88(pending88.token,op[0]=='y'))return 409;
      if(Control85::active)ping=millis();
    }else if(!strcmp(op,"reset87")){
      if(Mic84::on)return 409;
      stats87={};cal87={};result=-1;
    }else if(!strncmp(op,"sense",5)&&strlen(op)==6&&op[5]>='0'&&op[5]<='2'){
      if(Mic84::on||!prefs.putUChar("sense86",op[5]-'0'))return 409;
      engine->sensitivity=op[5]-'0';result=-1;
    }else if(!strcmp(op,"accept")){
      if(Control85::active&&engine&&engine->target>=0)Mic84::accept101();
    }else if(!strcmp(op,"stop")||!strcmp(op,"erase")||(!strncmp(op,"drop",4)&&index89(op+4)>=0)){
      Mic84::disable90();result=-1;
      if(strcmp(op,"stop")&&!erase86(op[0]=='d'?index89(op+4):-1))return 409;
    }else if(!strcmp(op,"read"))ping=millis();
    else {
      bool test101=!strcmp(op,"probe");
      int id=(!strcmp(op,"listen")||test101)?-1:index89(op);
      if(id==-2||(id>=9&&!(skills89()&(1u<<(id-9)))))return 400;

      if(Mic84::config90.enabled)return fail901(8);
      if(Mic84::on)return fail901(1);
      if(Mic84::quiet90())return fail901(9);
      if(Mic84::busy())return fail901(10);
      if(id>=0&&engine->ref[id].count>=3)return fail901(11);
      if(!engine||(id<0&&(!(engine->mask&1)||engine->mask<3)))return 409;
      if(page){
        if(page==18&&UI::Play::automatic)UI::Play::close(false);
        else if(page==1||page==2||page==3||page==11||page==16||page==17||page==19||page==21||page==22||(page>=24&&page<=26)||(page==23&&MiniSkills::passive)||(page==34&&UI::News35::passive))page=0;
        else return fail901(7);
        repaint=false;screen.fillScreen(0);
      }
      UI::activity=millis();Control85::showTime=false;
      Mic84::start();if(!Mic84::on)return fail901(3);
      Mic84::probe101=test101;
      ask89=false;pending88.id=0;cal87={};engine->wakeOnly=false;engine->reset(id);Control85::active=true;ping=millis();result=-1;
    }
    const unsigned pendingId88=pending88.current(millis());
    snprintf(out,400,"{\"vc85\":[%u,%u,%d,%u,%u,%u,%d,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u]}",engine?engine->mask:0,unsigned(Control85::active),Control85::result,unsigned(Control85::active&&engine->armed),unsigned(cal87.ready()),counts86(),engine?engine->sensitivity:1,cal87.noise,cal87.threshold,cal87.quality,stats87.wakes,stats87.commands,stats87.rejected,stats87.expired,pendingId88,pending88.token,skills89(),extra89(),unsigned(ask89&&pendingId88),unsigned(speak89),unsigned(Mic84::config90.enabled),unsigned(Mic84::auto90),unsigned(Mic84::config90.quiet.enabled),unsigned(Mic84::config90.quiet.from),unsigned(Mic84::config90.quiet.to),unsigned(Mic84::quiet90()),unsigned(ClockFace::valid),unsigned(page),Mic84::error,unsigned(Mic84::meter.level),unsigned(Mic84::meter.peak),unsigned(engine&&engine->sample.n),Mic84::countdown101());return 200;
  }
  if(!strncmp(c,"mic84:",6))return Mic84::request(c+6,out);
  if(!strncmp(c,"access64:",9))return owner64(c+9,out);
  if(!strcmp(c,"revoke44"))return revoke()?200:409;
  if(!strncmp(c,"pack:",5)){
    if(!storageOK)return 409;
    if(!strcmp(c,"pack:abort")){
      free(Pack42::stage);Pack42::stage=nullptr;Pack42::used=0;return 200;
    }
    if(!strncmp(c,"pack:signed:",12)){
      size_t len=strlen(c+12);uint8_t sig[80];
      if(!len||len%2||len>160||!LanguageSync::decode(c+12,sig,len/2)||
         !LanguageSync::verify(Pack42::stage,Pack42::used,sig,len/2))return 400;
      return Pack42::command("save",prefs,out);
    }
    if(managed44&&!strcmp(c,"pack:save"))return 409;
    int result=Pack42::command(c+5,prefs,out);
    if(result==200&&page)repaint=true;
    return result;
  }
  if(!strcmp(c,"rotation:diag802")){Diag802::report(out,touchResets,busFaults);return 200;}
  if(!strncmp(c,"rotation:",9))return randomSettings38(c+9,out);
  if(!strncmp(c,"news:",5)){
    if(!storageOK)return 409;
    if(strcmp(c,"news:state")){
      int topics,on;char tail;
      if(sscanf(c+5,"%2d/%1d%c",&topics,&on,&tail)!=2||topics<1||topics>63||on<0||on>1)return 400;
      if(page==20||page==35||(page==34&&!UI::News35::passive))return 409;
      int bits=(displayCycle.mask&31)|(on?32:0);
      if(!prefs.putInt("news35",topics)||!prefs.putUChar("skillMask",bits))return 409;
      displayCycle.mask=bits;
      if(page==34){UI::News35::passive=false;page=0;screen.fillScreen(0);}
      if(!page)displayCycle.running=false;
    }
    snprintf(out,160,"{\"topics\":%d,\"rotation\":%d,\"active\":%d}",prefs.getInt("news35",1),!!(displayCycle.mask&32),displayCycle.enabled);
    return 200;
  }
  if(!strncmp(c,"quiz:",5))return UI::Play::api(c+5,out);
  int v;
  if(!strcmp(c,"voice=pack")){
    if(!storageOK||!Pack42::live||!prefs.putBool("use42",true))return 409;
    Pack42::select(true);englishVoice=true;repaint=true;
  }else if(!strcmp(c,"voice=en")||!strcmp(c,"voice=de")){
    bool en=!strcmp(c,"voice=en");
    if(!storageOK||Net::ota||((Pack42::active||englishVoice!=en)&&!prefs.putBool("voiceEN",en)))return 409;
    if(Pack42::active&&!prefs.putBool("use42",false))return 409;
    Pack42::select(false);
    englishVoice=en;
    repaint=true;
  }else if(strcmp(c,"state")){
    if(page==18&&UI::Play::automatic&&strncmp(c,"j:r",3))UI::Play::close(false);
    if(page || !storageOK)return 409;
    if(strncmp(c,"j:r",3)){UI::activity=millis();}
    if(!strncmp(c,"talk:",5))return DeviceTalk::answer(c+5,out);
    if(!strncmp(c,"j:",2))return MomentAPI::runMoment(c+2,out);
    if(!strncmp(c,"behavior=",9)){
      if(!LocalBehavior::configure(c+9))return 400;
    }else if(!strcmp(c,"arrive")||!strcmp(c,"away")){
      if((!LocalBehavior::memory&&(!LocalBehavior::enabled||ClockFace::enabled||displayCycle.enabled))||speech.load()>=0)return 409;
      if(!LocalBehavior::signalLocal(!strcmp(c,"arrive")?Behavior::Return:Behavior::Away))return 409;
    }else if(!strncmp(c,"light=",6)&&number(c+6,v)&&v>=5){
      if(savedBrightness!=v && !prefs.putUChar("brightness",v))return 409;
      brightnessPct=savedBrightness=v;brightnessError=false;applyBrightness();
    }else if(!strncmp(c,"volume=",7)&&number(c+7,v)){
      if(savedPct!=v&&!prefs.putUChar("volume",v))return 409;
      volumePct=v;savedPct=v;
    }else if(!strcmp(c,"face")||!strcmp(c,"clock")||!strcmp(c,"random")){
      if(!strcmp(c,"random"))UI::setCycle(true);
      else{
        bool next=!strcmp(c,"clock");
        if(next!=ClockFace::enabled&&!prefs.putBool("clock",next))return 409;
        UI::setCycle(false); ClockFace::enabled=next;
        if(!next)face.cycle=true;
      }
    }else if(!strcmp(c,"hello")&&speaker&&speech.load()<0)greetingPending=true;
    else if(!strcmp(c,"stop"))stopVoice=true;
    else if(!strncmp(c,"pose=",5)&&number(c+5,v)&&v<=8 && !displayCycle.enabled && !ClockFace::enabled){
      face.cycle=false;face.select(v,millis());
    }else return 400;
  }
  int v6[6];LocalBehavior::readFeelings(v6);
  snprintf(out,416,"{\"feelings\":[%d,%d,%d,%d,%d,%d],\"memory\":%d,\"total\":%u,\"stars\":%d,\"away\":%u,\"seq\":%u,\"failed\":%d,\"behavior\":%d,\"mode\":\"%s\",\"volume\":%d,\"light\":%d,\"talk\":%d,\"busy\":%d,\"pose\":%d,\"sync\":%d,\"clock\":%d,\"voiceEN\":%d}",
    v6[0],v6[1],v6[2],v6[3],v6[4],v6[5],
    LocalBehavior::memory,LocalBehavior::book.count,LocalBehavior::book.stars(),LocalBehavior::book.away,LocalBehavior::book.seq,LocalBehavior::failed,
    LocalBehavior::enabled,displayCycle.enabled?"random":ClockFace::enabled?"clock":"face",volumePct.load(),brightnessPct,
    speech.load()>=0||greetingPending,page!=0&&page!=18,face.cycle?-1:(int)face.index,ClockFace::valid,
    displayCycle.enabled?displayCycle.clockPhase:ClockFace::enabled,Pack42::active?2:int(englishVoice));
  return 200;
}
// Do not restart TLS or drop pairing when the station rejoins the LAN.
void advertiseLocal(){
  static uint32_t advertised=0,lastTry=0;
  if(Net::ota)return;
  uint32_t ip=Net::online&&WiFi.isConnected()?uint32_t(WiFi.localIP()):0;
  uint32_t now=millis();
  if(!ip){
    if(advertised)MDNS.end();
    Diag802::named=false;advertised=lastTry=0;return;
  }
  static uint32_t seen802=0;
  if(seen802!=Net::joins802){seen802=Net::joins802;refreshName=true;}
  if(ip==advertised&&!refreshName)return;
  if(!advertised&&!refreshName&&lastTry&&now-lastTry<3000u)return;
  refreshName=false;lastTry=now;
  if(advertised)MDNS.end();
  advertised=0;
  if(MDNS.begin("nookik")&&MDNS.addService("https","tcp",443))advertised=ip;
  else {++Diag802::mdnsFailures;MDNS.end();}
  Diag802::named=advertised!=0;
}
void tick(){
  expire64();
  static uint32_t attempt=0;
  if(!live && Net::online && !Net::ota && (!attempt||millis()-attempt>15000)){
    attempt=millis();live=start();if(page==12)repaint=true;
  }
  if(!live)return;
  advertiseLocal();
  if(page==12 && (!tries||int32_t(deadline-millis())<=0)){
    pin[0]=0;page=1;repaint=true;
  }
  Request q;
  if(xQueueReceive(incoming,&q,0)==pdTRUE){
    Reply a{};a.id=q.id;strcpy(a.data,"{}");
    a.status=run(q,a.data);
    xQueueOverwrite(outgoing,&a);
  }
}
}
