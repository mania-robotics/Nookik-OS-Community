// SPDX-License-Identifier: MPL-2.0
#include "Face.h"
#include "Hydration92.h"
#include "Medication93.h"
#include "Emotional95.h"
#include "Connect97.h"
#define NOOKIK_CC97
#include "Proactive96.h"
#define NOOKIK_PC96
#include "FamilyCare94.h"
#include "Safety98.h"
#define NK_SAFE98
#define NK_MED93
#define NK_HYDRATION92
#include "ArmPort59.h"
Arm59::Simulation simulatedArms59;
#include "es8311.h"
#include "pin_config.h"
#include <Arduino.h>
#include <esp_ota_ops.h>
#include <Arduino_GFX_Library.h>
#include <ESP_I2S.h>
#include <Wire.h>
#include <WiFi.h>
#include <esp_http_client.h>
#include <esp_crt_bundle.h>

#include <atomic>

Arduino_ESP32QSPI bus(LCD_CS, LCD_SCLK, LCD_SDIO0, LCD_SDIO1, LCD_SDIO2,
                      LCD_SDIO3);
Arduino_CO5300 screen(&bus, LCD_RESET, 0, LCD_WIDTH, LCD_HEIGHT, 6, 0, 0, 0);
Face face;
I2SClass sound;
std::atomic<int> speech{-1};
TaskHandle_t speaker = nullptr;
bool ready = false;
bool greetingPending = false;
std::atomic<unsigned> greetings{0};
unsigned mouthFrames = 0;

std::atomic<bool> stopVoice{false}, audioError{false};
std::atomic<unsigned> audioRuns{0};
#include "Day31.h"
#include "Clips31.h"
std::atomic<int> initiativeGain54{100};
std::atomic<int> clip31{0};
#ifdef COMMUNITY_VOICE_11
#include "VoiceTone.h"
std::atomic<int> voiceTone{-1};
#endif
std::atomic<bool> englishVoice{false};
#include "Language.h"
#include "LanguageSync.h"
#include "Privacy44.h"
#include "Profiles61.h"
#include "Diagnostics802.h"
namespace Mic84 {bool mute90(int,int);void badge90();void disable90();}
#include "Stability1111.h"
Stability1111::Watch watch1111;
Stability1111::Touch touch1111;
std::atomic<uint32_t> pulse1111{0};
#include "TouchMenu.h"
#include "FeelingTiles39.h"
#include "EnvironmentM02.h"
#include "AutonomyUI58.h"
#include "Profiles61UI.h"
#include "Control85.h"
#define NK_CONTROL85
#include "Stream121.h"
#include "Mic84.h"
#include "LocalStudio111.h"
#include "NssM02.h"
#include "Companion.h"
#include "CareTick91.h"
#include "FamilyTick94.h"
#include "EmotionalTick95.h"
#include "ExtensionConfig.h"
#include "RecoveryM02.h"
#include "ShouldersM02.h"

#include "Okay89.h"
void play(void *) {
  constexpr size_t frames = 320;
  uint16_t stereo[frames * 2];
  for (;;) {
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    bool complete = true;
    bool stopped = false;
    ++pulse1111; ++audioRuns;
    int gain = 0;
    const bool notice=NoticeVoice::active.load();
    NoticeVoice::Decoder decoder;
    int16_t mono[frames];
    bool family=Family33::playing.load();
    int clip=clip31.exchange(0);
    int gain54=initiativeGain54.exchange(100);
    const int16_t *samples=clip==9?stroke31:tickle31;
    size_t total=family?(Family33::bytes-8)/2:clip?(clip==9?sizeof(stroke31):sizeof(tickle31))/2:notice?NoticeVoice::length:sizeof(hello)/2;
#ifdef COMMUNITY_VOICE_11
    int tone=voiceTone.exchange(-1);
    bool expressive=!family && !notice && tone>=0 && tone<13;
    if(expressive){
      const auto &entry=tone>=9?fxBank[tone-9]:voiceBank[tone][!clip?0:clip==9?1:2];
      samples=entry.data;
      total=entry.count;
    }
#else
    constexpr bool expressive=false;
#endif
    if(clip==91||clip==92)total=11200;
    if(clip==94)total=UI::Family94::count/2;
    if(clip==89)total=8960;
    if(clip==121)total=Stream121::samples.load();
    for (size_t offset = 0; offset < total; offset += frames) {
      size_t n = min(frames, total - offset);
      int v = volumePct.load()*gain54/100;
      int target = v * v * 3 / 4;
      if (stopVoice.load()) {target=0; stopped=true;}
      for (size_t i = 0; i < n; i++) {
        int g = gain + (target - gain) * int(i + 1) / int(n);
        mono[i]=clip==121?Stream121::pcm[offset+i]:clip==94?UI::Family94::pcm[offset+i]:(clip==91||clip==92)?Care91::hello(offset+i,clip==92):clip==89?Okay89::sample(offset+i):family?reinterpret_cast<const int16_t*>(Family33::buffer+8)[offset+i]:(clip||expressive)?samples[offset+i]:notice?decoder.next():int16_t(hello[offset+i]);
        stereo[2 * i] = stereo[2 * i + 1] = mono[i] * g / 10000;
      }
      gain = target;
      size_t written=0;
      if (i2s_channel_write(sound.txChan(), stereo, n*4, &written, 140)!=ESP_OK || written!=n*4) {
        audioError=true;
        complete = false;
        break;
      }
      if (stopped) break;
      ++pulse1111;
      speech = int(1000 * Face::level(mono, n));
    }
    memset(stereo,0,sizeof stereo);
    for(int i=0;i<8;i++){
      size_t written=0;
      if(i2s_channel_write(sound.txChan(),stereo,sizeof stereo,&written,140)!=ESP_OK || written!=sizeof stereo){
        audioError=true; complete=false; break;
      }
    }
    if (complete && !stopped && !notice && !clip && !family)
      ++greetings;
    if(family){
      memset(Family33::buffer,0,Family33::bytes);Family33::bytes=0;
      Family33::playing=false;
    }
    NoticeVoice::active=false;
    if(clip==94)UI::Family94::playing=false;
    speech = -1;
  }
}
bool initVoice() {
  sound.setPins(BCLKPIN, WSPIN, DIPIN, DOPIN, MCLKPIN);
  if (!sound.begin(I2S_MODE_STD, 16000, I2S_DATA_BIT_WIDTH_16BIT,
                   I2S_SLOT_MODE_STEREO))
    return false;
  Mic84::available=sound.rxChan() && i2s_channel_disable(sound.rxChan())==ESP_OK;
  auto codec = es8311_create(0, ES8311_ADDRRES_0);
  es8311_clock_config_t cfg = {};
  cfg.mclk_from_mclk_pin = true;
  cfg.mclk_frequency = 16000 * 256;
  cfg.sample_frequency = 16000;
  if (!codec ||
      es8311_init(codec, &cfg, ES8311_RESOLUTION_16, ES8311_RESOLUTION_16) !=
          ESP_OK ||
      es8311_sample_frequency_config(codec, cfg.mclk_frequency, 16000) !=
          ESP_OK ||
      es8311_voice_volume_set(codec, 75, nullptr) != ESP_OK)
    return false;
  if (xTaskCreate(play, "voice", 6144, nullptr, 3, &speaker) != pdPASS)
    return false;
  pinMode(PA, OUTPUT);
  digitalWrite(PA, HIGH);
  return true;
}
void setup() {
  Diag802::start();
  Serial.begin(115200);
  Rescue804::boot();
  face.buf = (uint16_t *)ps_calloc(Face::W * Face::H, 2);
  if (!face.buf || !screen.begin()) {
    free(face.buf);face.buf=nullptr;
    Serial.println("PSRAM / Display prüfen");
    Rescue804::check(true);
    return;
  }
  Rescue804::hasScreen=true;
  face.turns = 1;  // 49U, USB down. 0..3 clockwise quarter turns.
  screen.fillScreen(0);
  if(!Privacy44::boot()){
    screen.fillScreen(0x7800);
    Serial.println("Storage unavailable / reset incomplete");
    Rescue804::check(true);return;
  }
  Diag802::rtc.stage=2;
  if(Rescue804::history.failures>=3){
    if(Wire.begin(IIC_SDA,IIC_SCL)){Wire.setTimeOut(25);beginMenu();Rescue804::hasPanel=touchOK;}
    Rescue804::check(true);return;
  }
  beginSettings();
  configureExtension(os4);
  SocialLink::begin();
  // Same orientation as the face. Keep all four corners inside the round panel.
  auto logo=(uint16_t*)ps_malloc(140*416*sizeof(uint16_t));
  if(logo){
    size_t pos=0;
    for(size_t i=0;i+1<sizeof(bootLogo)/sizeof(bootLogo[0])&&pos<140*416;i+=2)
      for(int j=0;j<bootLogo[i]&&pos<140*416;j++)logo[pos++]=bootLogo[i+1];
    if(pos==140*416)screen.draw16bitRGBBitmap(163,25,logo,140,416);
    free(logo);
  }
  delay(1500);
  screen.fillScreen(0);
  Diag802::rtc.stage=3;
  if (Wire.begin(IIC_SDA, IIC_SCL)) {
    Wire.setTimeOut(25);
    beginMenu();
    Rescue804::hasPanel=touchOK;
    if(storageOK){Pack42::boot(prefs);englishVoice=Pack42::active||prefs.getBool("voiceEN",false);}
    // The device was in clock mode before upgrading from volatile settings.
    if (touchOK && storageOK)
      ClockFace::enabled = prefs.getBool("clock", true);
    greetingPending = initVoice();
    Net::boot();
  }
  if (!greetingPending)
    Serial.println("Audio inaktiv");
  face.seed = esp_random();
  face.start = millis();
  ready = true;
}
void loop() {
  ShouldersM02::tick(Rescue804::safe || Net::ota || !ready);
  if(Rescue804::safe){Mic84::stop();Rescue804::tick();return;}
  if (!ready) {
    delay(500);
    return;
  }
  uint32_t now = millis();
  Rescue804::check(false);
  if(Rescue804::safe)return;
  Diag802::rtc.stage=4;
  Diag802::sample(now,Net::online);
  if (Serial.available()) {
    int key = Serial.read();
#if defined(NOOKIK_SG90_BENCH) && NOOKIK_SG90_BENCH && ARDUINO_USB_CDC_ON_BOOT
    if(key=='!'){ShouldersM02::command(!Net::ota && !page);return;}
#endif
    if (key == 'd') {
      repaint = page != 0;
      face.turns = (face.turns + 1) % 4;
      screen.fillScreen(0);
      Serial.println(face.turns);
    }
    if (key >= '1' && key <= '9') {
      face.cycle = false;
      face.select(key - '1', now);
    }
    if (key == 'a')
      face.cycle = true;
    if (key == 'l' || key == 'r')
      face.gaze(key == 'l' ? -12 : 12, 0, now);
    if (touchOK && !Net::ota && (key=='v'||key=='w') && !page) {
      UI::activity=now;
      page=key=='v'?3:5;
      if(key=='w') Net::scan();
      repaint=true;
    }
    if (key=='q' && page && !Net::ota) {
      if(page==18)UI::Play::close(false);
      UI::input=""; UI::visible=false;
      page=0; repaint=false; screen.fillScreen(0);
    }
    if(key=='t' && page==3 && !Net::ota && UI::hit(233,304)==5) {
      UI::activity=now;
      UI::action(5);
      repaint=true;
    }
    if(key=='p' && touchOK && !page && Companion::live && Net::online && !Net::ota){
      Companion::open();UI::activity=now;page=12;repaint=true;
    }
    if (key == 'W' && touchOK && !Net::ota && (!page || page==16)) {
      if (!page) {
        page=1; UI::action(36); UI::activity=now; repaint=true;
      }
      Serial.printf("Nookik weather state=%d page=%d\n",int(Weather::state),page);
    }
    if(key=='E' && touchOK && !Net::ota && (!page || page==17)){
      if(!page){page=1;UI::action(37);UI::activity=now;repaint=true;}
      int v[6];LocalBehavior::readFeelings(v);
      Serial.printf("Nookik stored=%d error=%d\n",storageOK && prefs.getULong64(LocalBehavior::stateKey,0)==EmotionStorage::pack(LocalBehavior::emotion),LocalBehavior::stateError);
      Serial.printf("Nookik feelings page=%d %d %d %d %d %d %d back=%d\n",page,v[0],v[1],v[2],v[3],v[4],v[5],UI::hit(233,402));
    }
    // USB bench test: only the fixed greeting and its affirmative follow-up.
    if((key=='D'||key=='Y') && !Net::ota && !page){
      char reply[416]={};
      int status=DeviceTalk::answer(key=='D'?"0101":"0810",reply);
      Serial.printf("Nookik dialog %d %s\n",status,reply);
    }
    if(key=='Q'&&touchOK&&!Net::ota&&!page&&speech.load()<0){
      page=1;UI::action(38);UI::activity=now;repaint=true;
    }
    if(key=='K'&&page==18&&!UI::Play::g.total){UI::action(41);UI::activity=now;repaint=true;}
    if(key=='Z'){
      Serial.printf("Nookik quiz page=%d size=%d a=%d b=%d c=%d auto=%d idle=%lu\n",page,UI::Play::g.total,UI::hit(233,201),UI::hit(233,263),UI::hit(233,325),UI::Play::automatic,(unsigned long)(now-UI::activity));
    }
    if(key=='J')Serial.printf("Nookik journal=14 enabled=%d error=%d free=%u\n",LocalBehavior::memory,LocalBehavior::failed,(unsigned)prefs.freeEntries());
    if(key=='R')Serial.printf("Nookik random=%d phase=%u age=%lu weather=%d range=%d\n",
      displayCycle.enabled,displayCycle.phase,(unsigned long)(now-displayCycle.started),int(Weather::state),Weather::hasRange());
    if (key == 'P') {
      const auto* active = esp_ota_get_running_partition();
      const auto* next = esp_ota_get_next_update_partition(nullptr);
      if (active && next)
        Serial.printf("Nookik flash active=%s size=%lu next=%s size=%lu image=%lu\n",
                      active->label, (unsigned long)active->size, next->label,
                      (unsigned long)next->size, (unsigned long)ESP.getSketchSize());
    }
    if(key=='~'){char info802[400];Diag802::report(info802,touchResets,busFaults);Serial.println(info802);}
    if (key == '?')
      Serial.printf("Nookik logo=1500ms greetings=%u mouthFrames=%u turns=%d cycle=%d level=%d touch=%d page=%d volume=%d storage=%d runs=%u audioError=%d resets=%u wifi=%d resetReason=%d scan=%d count=%d faults=%u clock=%d synced=%d brightness=%d random=%d app=%d social047=%d bank=%d\n",
                    greetings.load(), mouthFrames, face.turns, face.cycle, speech.load(), touchOK, page, volumePct.load(), storageOK, audioRuns.load(),audioError.load(),touchResets,Net::online,esp_reset_reason(),Net::scanning,Net::count,busFaults,displayCycle.enabled?displayCycle.clockPhase:ClockFace::enabled,ClockFace::valid,brightnessPct,displayCycle.enabled,Companion::live,SocialLink::paired,FeedBank::ready.load());
    if (key == 's' && !Net::ota && speaker && speech.load() < 0)
      greetingPending = true;
  }
  Net::tick(millis());
  ClockFace::syncTime();
  if(!Net::ota)LocalBehavior::tickFeelings(millis());
  UI::dayTick31();
  careTick91();
  familyTick94();
  {
   namespace H=UI::Help98;
   H::load();
   if(H::loaded&&millis()-H::last>=3000){
    H::last=millis();int m,d=UI::Emotional95::today(m);
    bool quiet=UI::nightNow52()||Control85::nap||LocalBehavior::care.quiet;
    if(page==98&&H::mode>=3&&quiet)H::close();
    if(page==98&&UI::Family94::safeState=='p'&&!UI::Family94::working&&millis()-UI::Family94::checked98>20000)H::send98('s');
    int k=H::plan.due(d,m);
    if(k&&!page&&!quiet&&touchOK&&!Net::ota&&LocalBehavior::present&&speech.load()<0&&!greetingPending&&!SocialMood::visible&&(!Mic84::on||Mic84::auto90)){
     auto x=H::plan;x.seen=d;if(!x.review||k==2)x.review=d;
     if(H::save(x)){if(Mic84::auto90)Mic84::stop();H::open(k==2?4:3);}
    }
   }
  }
  emotionalTick95();
  static bool init61=false;
  if(!init61){Profiles61::boot();
   uint8_t traits[8];
   if(storageOK&&prefs.getBytesLength("persona74")==sizeof(Persona74::Pack)&&
      prefs.getBytes("persona74",&Persona74::current,sizeof(Persona74::Pack))==sizeof(Persona74::Pack)&&Persona74::current.valid())
    Personality63::set(Persona74::current.bytes);
   else if(storageOK&&prefs.getBytesLength("traits63")==8&&prefs.getBytes("traits63",traits,8)==8)
    Personality63::set(traits);
   Evo75::boot();init61=true;}
  Diag802::rtc.stage=5;
  if(watch1111.check(millis(),speech.load()>=0,pulse1111.load())){
    stopVoice=true;audioError=true;
  }
  menuLoop(millis());
  Diag802::rtc.stage=6;
  LocalStudio111::sync();
  Mic84::service121();
  Mic84::service90();
  Mic84::tick();
  Companion::tick();
  Diag802::rtc.stage=7;
  Profiles61::capture();
  if(!Profiles61::current.paused()&&os4.extension)os4.extension->service();
  if(!Profiles61::current.paused()&&!Net::ota&&!page&&os4.extension&&os4.poll(LocalBehavior::present,LocalBehavior::profile.trait())){
    LocalBehavior::care.mark(Behavior::Social);LocalBehavior::saveCare();
    LocalBehavior::play(1,1800);
  }
  if(!Net::ota)Env56::tick(millis());
  UI::Store20::tick();
  Diag802::rtc.stage=8;
  static bool restoredSkills=false;
  if(!restoredSkills&&storageOK){MiniSkills::rotate=prefs.getUShort("rotation22",prefs.getUChar("skillRot",0))&MiniSkills::pack.mask;restoredSkills=true;}
  displayCycle.extras=MiniSkills::rotate&MiniSkills::pack.mask;

  now=millis();
  static uint32_t lastNeed=0,checked30=0;
  auto &care30=LocalBehavior::care;
  if(now-checked30>=1000){
    checked30=now;
    time_t epoch=time(nullptr);
    if(epoch>1704067200&&UI::activity&&now-UI::activity<1500&&
       (!care30.seen||epoch>care30.seen+60)){
      bool back=care30.visit(epoch);
      if(back&&LocalBehavior::present)LocalBehavior::affect(5);
      LocalBehavior::saveCare();
    }
  }
  if(!page&&!Net::ota&&LocalBehavior::present&&LocalBehavior::emotion.energy>22&&
     !UI::InitiativeUI54::enabled()&&now-UI::activity>=900000u&&now-lastNeed>=900000u){
    lastNeed=now;
    time_t ts=time(nullptr);tm local{};
    if(ts>1704067200&&localtime_r(&ts,&local)&&!UI::nightNow52()&&UI::RhythmUI::allow()&&(UI::RhythmUI::data.frequency!=1||care30.day!=uint32_t(local.tm_year*400+local.tm_yday)||!care30.count)&&care30.allow(ts,local.tm_year*400+local.tm_yday,local.tm_hour)){
      LocalBehavior::saveCare();LocalBehavior::affect(14);
    }
  }
  static bool showingClock=false,showingPanel=false,wasMood=false;
  static uint32_t lastDraw=0;
  static uint32_t checked51=0;
  static bool scheduled52=false;
  static bool prompts51=false;
  if(!checked51||now-checked51>=1000){
    checked51=now;
    UI::RhythmUI::load();
    auto cal=UI::RhythmUI::calendar();
    scheduled52=UI::nightNow52();
    prompts51=!scheduled52&&UI::RhythmUI::data.allow(cal.h,cal.day);
  }
  const auto &em51=LocalBehavior::emotion;
  if(page)face.mind.demo=false;
  if(page||scheduled52||Net::ota||!life51||LocalBehavior::care.quiet||!LocalBehavior::present||
     em51.energy<=8||Family33::playing.load()||SocialMood::visible){
    face.body.clear();simulatedArms59.stop();
  }
  bool demo51=face.mind.previewing(now)||face.body.showing(now);
  if(Control85::nap&&(now-Control85::napAt>=1800000u||UI::activity!=Control85::napAt||page))Control85::nap=false;
  if(Control85::showTime&&(now-Control85::clockAt>=15000u||page))Control85::showTime=false;
  bool sleep52=Control85::nap||(!Control85::showTime&&displayCycle.enabled&&(scheduled52||Living51::sleeping(now-UI::activity,12,life51,LocalBehavior::present,em51.energy)));
  if(sleep52&&page==18&&UI::Play::automatic)UI::Play::close(false);
  if(demo51||sleep52){displayCycle.running=false;displayCycle.phase=0;displayCycle.clockPhase=false;}
  if(Stream121::stage!=0||page||sleep52||demo51||scheduled52)UI::InitiativeUI54::kind=0;
  if(page||sleep52||demo51||scheduled52||speech.load()>=0||greetingPending||Net::ota||now-UI::activity<90000u)Life58::cancel();
  if(UI::InitiativeUI54::kind||Life58::active>=0)displayCycle.started=now;
  bool clockNow=!(UI::Emotional95::rating&&int32_t(UI::Emotional95::until-now)>0)&&!demo51&&!sleep52&&displayCycle.showClock(now,(!page||(page==34&&UI::News35::passive)||(page==18&&UI::Play::automatic)||(page==23&&MiniSkills::passive)) && speech.load()<0 && !greetingPending,ClockFace::enabled);
  if(Stream121::stage!=0){clockNow=false;displayCycle.running=false;displayCycle.phase=0;displayCycle.clockPhase=false;}
  if(Control85::active&&!Mic84::auto90){clockNow=false;displayCycle.running=false;displayCycle.phase=0;displayCycle.clockPhase=false;}
  if(Control85::showTime&&!scheduled52){clockNow=true;displayCycle.running=false;}
  if(page==23&&MiniSkills::passive&&(!displayCycle.running||displayCycle.phase<5)){
    page=0;MiniSkills::passive=false;screen.fillScreen(0);
  }
  if(page==34&&UI::News35::passive&&(!displayCycle.running||displayCycle.phase!=14)){
    page=0;UI::News35::passive=false;screen.fillScreen(0);
  }
  if(!page&&touchOK&&displayCycle.running&&displayCycle.phase==14&&!Net::ota&&!SocialMood::pending.length()){
    page=34;UI::News35::open(true);repaint=true;
  }
  if(!page&&touchOK&&displayCycle.running&&displayCycle.phase>=5&&displayCycle.phase<14&&!Net::ota&&!SocialMood::pending.length()){
    page=22;UI::Store20::act(120+displayCycle.phase-5);MiniSkills::passive=page==23;repaint=true;
  }
  if(!page&&touchOK&&displayCycle.running&&displayCycle.phase==2&&!Net::ota&&!SocialMood::pending.length()){
    UI::Play::open(1,true);
  }
  bool mood=SocialMood::show(millis());
  if(wasMood && !mood && !page)screen.fillScreen(0);
  wasMood=mood;
  static bool hadMail=false;
  Inbox::icon=touchOK && !page && Inbox::id.length() && !SocialMood::pending.length();
  if(hadMail && !Inbox::icon && !page)screen.fillScreen(0);
  hadMail=Inbox::icon;
  int dialogPose=DeviceTalk::current(millis());
  bool moment=!page && (dialogPose>=0||LocalBehavior::showing(millis()));
  bool bubble=UI::rise31&&now-UI::rise31<1950;
  static bool wasBubble=false;
  if(wasBubble&&!bubble&&!page)screen.fillScreen(0);
  wasBubble=bubble;
  if(bubble)moment=true;
  if(mood||moment)clockNow=false;
  bool weatherNow=!Stream121::stage&&!page&&touchOK && !mood && !moment && displayCycle.weatherPhase();
  bool feelingsNow=!Stream121::stage&&!page&&touchOK && !mood && !moment && displayCycle.feelingsPhase();
  NssM02::observe(clockNow,weatherNow,feelingsNow,mood||sleep52||page==35||page==91||page==93||page==94||page==98);
  if(clockNow||weatherNow||feelingsNow||page){simulatedArms59.stop();face.body.clear();}
  if(Control85::toast88){
    if(now-Control85::pending88.at<1050u&&!Net::ota){
      static unsigned drawn88=0;
      if(drawn88!=Control85::pending88.token){
        drawn88=Control85::pending88.token;
        const char* de[]={"","Uhr","Quiz","Nachrichten","Gefühle","Gute Nacht","Ich bin wach","Leiser","Lauter"};
        const char* en[]={"","Clock","Quiz","News","Feelings","Good night","I'm awake","Quieter","Louder"};
        panel.setRotation(face.turns);panel.fillScreen(0);
        UI::label("OK",233,180,28,UI::mint);
        UI::label(Control85::toast88>=9?UI::Store20::name(Control85::toast88-9):(englishVoice?en:de)[Control85::toast88],233,245,30,UI::white,380);
        Mic84::badge90();panel.flush();
      }
      delay(1);return;
    }
    Control85::toast88=0;screen.fillScreen(0);repaint=true;
  }
  if(weatherNow||feelingsNow){
    if(!showingPanel || now-lastDraw>=100){
      panel.setRotation(face.turns);
      panel.fillScreen(UI::bg);
      if(feelingsNow){
        for(int y=0;y<180;y++)panel.drawFastHLine(0,y,466,UI::mix(UI::bg,0x124b,(180-y)/12));
        UI::feelingTiles39();
        if(!Inbox::icon)UI::heart(213,397);
      }else UI::weatherView(now,true);
      Mic84::badge90();
    if(Stream121::stage!=0)Mic84::draw121(now);
    else if(Inbox::icon)Inbox::envelope();
      panel.flush();
      lastDraw=now;
    }
  }else if(clockNow){
    if(!showingClock || now-lastDraw>=100){
      ClockFace::draw(now);
      lastDraw=now;
    }
  } else if (!page) {
  if(showingClock || showingPanel)screen.fillScreen(0);
  int level = speech.load();
  const bool empathetic95=UI::Emotional95::rating&&int32_t(UI::Emotional95::until-now)>0&&!sleep52&&!scheduled52&&!mood&&!moment&&!LocalBehavior::care.quiet;
  const int currentPose=dialogPose>=0?dialogPose:empathetic95?EC95::pose(UI::Emotional95::rating):LocalBehavior::emotion.expression(LocalBehavior::present);
  bool busy51=Stream121::stage!=0||dialogPose>=0||moment||mood||level>=0||greetingPending||
      Net::ota||NoticeVoice::active.load()||Family33::playing.load();
  #ifdef NOOKIK_LIVING_GAZE
  busy51=busy51||tracking45;
  #endif
  namespace I54=UI::InitiativeUI54;
  bool moving56=Env56::status()==Environment56::Moving;
  I54::tick(now,!page&&Life58::active<0&&currentPose!=8&&!moving56&&touchOK&&prompts51&&!demo51&&!sleep52&&!Inbox::icon&&!mood&&!moment&&
      !greetingPending&&!Net::ota&&!NoticeVoice::active.load()&&!Family33::playing.load()&&
      (level<0||I54::kind==1)&&!SocialMood::pending.length());
  Life58::tick(now,touchOK&&prompts51&&!busy51&&!moving56&&!demo51&&!sleep52&&!I54::kind&&
      !Inbox::icon&&!SocialMood::pending.length()&&!LocalBehavior::care.quiet&&
      LocalBehavior::present&&currentPose!=8);
  if(Life58::active>=0){
    busy51=true;
    face.gaze((Life58::triangle((now-Life58::start)/20)-50)/6,6,now);
  }
  if(I54::kind){
    busy51=true;
    face.gaze(I54::kind==2?-6:5,I54::kind==2?-5:2,now);
  }
  if(!busy51&&!sleep52&&!scheduled52&&!demo51&&!LocalBehavior::care.quiet&&
     LocalBehavior::present&&currentPose!=8&&Env56::status()>=Environment56::Moving){
    int x=Env56::sense.x,y=Env56::sense.y;
    for(int i=0;i<int(face.turns)%4;i++){int v=x;x=-y;y=v;}
    face.gaze(x,y,now);
  }
  face.mind.step(now,now-UI::activity,12,life51,busy51,
      LocalBehavior::care.quiet||!prompts51,LocalBehavior::present,
      em51.energy,em51.bond,em51.curiosity,UI::Duo::history47.favourite(),scheduled52);
#ifdef COMMUNITY_VOICE_11
  static ReactionGate reactions;
  if(dialogPose<0&&!moment&&!mood){
    int fx=reactions.enter(voiceToneIndex(currentPose),now,
        speaker && !UI::plan31.mute && volumePct.load() && level<0 &&
        !greetingPending && !Net::ota && !NoticeVoice::active.load() &&
        !demo51 && !busy51 && prompts51 && !LocalBehavior::care.quiet && LocalBehavior::present && now-UI::activity>5000u);
    if(fx>=0){
      voiceTone=9+fx;
      stopVoice=false; audioError=false; speech=0; clip31=10;
      xTaskNotifyGive(speaker);
    }
  }
#endif
  static uint32_t lastTouch59=0;
  static bool talking59=false,hello59=false;
  int cue59=0;
  if(bubble&&UI::rise31!=lastTouch59){
    lastTouch59=UI::rise31;
    cue59=UI::lastClip31==9?Body59::Lean:UI::lastClip31==10?Body59::Laugh:0;
  }else if(dialogPose>=0&&!talking59)cue59=dialogPose==6?Body59::Listen:Body59::Nod;
  else if(I54::kind==1&&!hello59)cue59=Body59::Wave;
  talking59=dialogPose>=0;hello59=I54::kind==1;
  int rule74=Persona74::cue;Persona74::cue=-1;
  if(rule74>=0){
    cue59=0;face.body.clear();
    if(rule74>0&&em51.energy>22)face.body.play(rule74,now,true);
  }
  face.body.step(now,rule74==0?0:life51,currentPose,int(face.mind.mode),cue59,
     !mood&&!sleep52&&!scheduled52&&!Net::ota&&!LocalBehavior::care.quiet&&
     LocalBehavior::present&&em51.energy>8&&!Family33::playing.load()&&Life58::active<0&&!face.mind.previewing(now));
  Arm59::route(simulatedArms59,face.body,now,!page&&!Net::ota&&!scheduled52&&!sleep52);
  static uint32_t glance30=0;
  #ifdef NOOKIK_LIVING_GAZE
  face.livingGaze=true;
  face.engaged=mood||moment||dialogPose>=0;
  if(!page&&tracking45&&currentPose!=8)face.gaze((gx45-233)/22.f,(gy45-233)/34.f,now);
  #endif
  if(!face.livingGaze&&now-glance30>=4600&&!page&&!mood&&!moment&&dialogPose<0){
    glance30=now;
    if(currentPose!=8)face.gaze(((now/4600)%2?1:-1)*(currentPose==3?11:5),currentPose==6||currentPose==7?5:-2,now);
  }
  static bool wasPreview60=false;
  bool preview60=face.body.showing(now)&&touchOK;
  if(wasPreview60&&!preview60)screen.fillScreen(0);
  wasPreview60=preview60;
  if(mood && touchOK){
    SocialMood::draw(millis());
    panel.setRotation(face.turns);
    panel.fillScreen(0);
    panel.draw16bitRGBBitmap(33,31,face.buf,400,300);
    UI::label(SocialMood::family32?"Gruß von":"Emotion von",233,SocialMood::family32?313:337,20,UI::white);
    UI::label(SocialMood::sender,233,SocialMood::family32?342:371,28,UI::mint,330);
    if(SocialMood::family32){
      panel.fillRoundRect(126,362,214,56,22,UI::mint);
      UI::label("Freude zurück",233,390,20,UI::bg,202);
    }else UI::label("erhalten",233,401,20,UI::white);
    UI::label(SocialMood::family32?"Sonst: OK":"Antippen",233,429,20,UI::mint,175);
    panel.flush();
  }else if(Stream121::stage!=0||Mic84::config90.enabled||Mic84::on||preview60||Inbox::icon||bubble||I54::kind||Life58::active>=0){
    unsigned turns=face.turns;
    face.turns=0;
    face.frame(now,level<0?-1:level*.001f,currentPose);
    face.turns=turns;
    panel.setRotation(turns);
    panel.fillScreen(0);
    panel.draw16bitRGBBitmap(33,50,face.buf,400,300);
    Mic84::badge90();
    if(Stream121::stage!=0)Mic84::draw121(now);
    else if(Inbox::icon)Inbox::envelope();
    if(!Stream121::stage&&preview60){
      const char* de[]={"","Nicken","Anschmiegen","Lachen","Winken","Zuhören","Strecken"};
      const char* en[]={"","Nod","Lean in","Laugh","Wave","Listen","Stretch"};
      unsigned elapsed=now-face.body.started;
      int part=Body59::part(face.body.kind,elapsed);
      UI::label(englishVoice?en[part]:de[part],233,Inbox::icon?55:381,20,UI::mint);
      int y=Inbox::icon?77:405;
      panel.drawFastHLine(143,y,180,UI::muted);
      panel.drawFastHLine(143,y,1+179*elapsed/Body59::duration(face.body.kind),UI::mint);
    }
    if(bubble)UI::bubble31(now);
    if(I54::kind)I54::draw(now);
    if(Life58::active>=0)Life58::draw(now);
    panel.flush();
  }else{
  os4.render(face,level<0?-1:level*.001f,currentPose);
  }
  if (level > 0)
    ++mouthFrames;
  }
  showingClock=clockNow;showingPanel=weatherNow||feelingsNow;
  // Start playback only after the first visible frame.
  if (greetingPending) {
    greetingPending = false;
#ifdef COMMUNITY_VOICE_11
    voiceTone=phraseRow(voiceToneIndex(LocalBehavior::emotion.expression(LocalBehavior::present)),englishVoice);
#endif
    stopVoice=false; audioError=false;
    speech = 0;
    xTaskNotifyGive(speaker);
  }
  uint32_t elapsed = millis() - now;
  uint32_t interval = page ? 12 : 33;
  delay(elapsed < interval ? interval - elapsed : 1);
}
