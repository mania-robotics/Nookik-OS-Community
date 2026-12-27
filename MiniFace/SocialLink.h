// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <esp_http_client.h>
#include <esp_crt_bundle.h>
#include "Weather.h"
#include "MiniSkills.h"
namespace SocialLink{
bool paired=false,active=false,ask=false;String account,op,status="Offline Edition";uint32_t due=0;int stage=0;
void tick(){} void begin(){} void cancel(){} void tapped(){} void start(){} void confirm(){} void drop(){} void qr(){}
}
namespace SocialMood{
bool visible=false,family32=false;String pending,sender;Face overlay;
bool show(uint32_t){return false;}void draw(uint32_t){}bool acknowledge(bool){return false;}
}
namespace NoticeVoice{std::atomic<bool> active{false};int length=0;struct Decoder{int next(){return 0;}};bool letterAudio(String){return false;}}
namespace FeedBank{std::atomic<bool> ready{false};}
namespace Inbox{bool icon=false,reading=false;String id,note,body;unsigned sheet=0,offset=0,next=0,history[1];void stopReading(){}void toggleReading(){}void finish(){}void envelope(){}}
namespace Family33{bool busy=false;int kind=0;std::atomic<bool> playing{false};size_t bytes=0;uint8_t *buffer=nullptr;}
