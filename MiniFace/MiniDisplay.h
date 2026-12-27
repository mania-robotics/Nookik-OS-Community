// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>

#include "MenuFont.h"

// Portable 466x466 RGB565 display. The caller owns the buffer and all I/O.
namespace MiniDisplay {
struct Key {
  int x, y, w, h, id;
};
inline bool slider(int page,int x,int y){
  return (page==3||page==11)&&y>183&&y<261&&x>53&&x<413;
}
inline int hit(const Key *keys,int count,int x,int y){
  for(int i=0;i<count;i++){
    const Key &k=keys[i];
    if(x>=k.x-k.w/2 && x<=k.x+k.w/2 && y>=k.y-k.h/2 && y<=k.y+k.h/2)return k.id;
  }
  return -1;
}
// Only shared menu transitions. Hardware and service actions stay in their adapters.
inline int destination(int page,int id){
  if(page==1 && id==2)return 2;
  if(page==2){
    if(id==1)return 1;
    if(id==3)return 3;
    if(id==24)return 11;
  }
  if((page==3||page==11)&&id==1)return 2;
  return -1;
}
struct Frame {
  uint16_t *pixels;
  int turns;
  Key *keys;
  int nk, focus;
  static constexpr uint16_t bg = 0x0843, card = 0x1168, muted = 0x9dfa,
                            mint = 0x47b9, white = 0xffff;
  int index(int x, int y) const {
    return turns == 1   ? x * 466 + 465 - y
           : turns == 2 ? (465 - y) * 466 + 465 - x
           : turns == 3 ? (465 - x) * 466 + y
                        : y * 466 + x;
  }
  void dot(int x, int y, uint16_t c) {
    if (unsigned(x) < 466 && unsigned(y) < 466)
      pixels[index(x, y)] = c;
  }
  void fillScreen(uint16_t c) {
    for (int i = 0; i < 466 * 466; i++)
      pixels[i] = c;
  }
  void drawFastHLine(int x, int y, int w, uint16_t c) {
    for (int i = 0; i < w; i++)
      dot(x + i, y, c);
  }
  void fillCircle(int x, int y, int r, uint16_t c) {
    for (int j = -r; j <= r; j++)
      for (int i = -r; i <= r; i++)
        if (i * i + j * j <= r * r)
          dot(x + i, y + j, c);
  }
  // Rasterize pixel centres with integer arithmetic for both targets.
  void rect(int x, int y, int w, int h, int r, uint16_t c, bool border) {
    for (int j = 0; j < h; j++) {
      int dy = j < r ? r - j - 1 : j >= h - r ? j - h + r : 0;
      int dx = r;
      while (dx * dx + dy * dy > r * r)
        dx--;
      int inset = r - dx;
      if (!border || j == 0 || j == h - 1)
        drawFastHLine(x + inset, y + j, w - 2 * inset, c);
      else {
        int inner = dx;
        while (inner > 0 && inner * inner + dy * dy > (r - 1) * (r - 1))
          inner--;
        int n = dx - inner;
        if (n < 1)
          n = 1;
        drawFastHLine(x + inset, y + j, n, c);
        drawFastHLine(x + w - inset - n, y + j, n, c);
      }
    }
  }
  void fillRoundRect(int x, int y, int w, int h, int r, uint16_t c) {
    rect(x, y, w, h, r, c, false);
  }
  void drawRoundRect(int x, int y, int w, int h, int r, uint16_t c) {
    rect(x, y, w, h, r, c, true);
  }
  void arrow(int x, int y, int direction, uint16_t c) {
    for (int i = 0; i <= 10; i++) {
      int h = (10 - i) * 8 / 10;
      for (int j = -h; j <= h; j++)
        dot(x + i * direction, y + j, c);
    }
  }
  void label(const char *s, int x, int y, int sz = 20, uint16_t fg = white,
             int maxWidth = 345, bool left = false) {
#ifdef NOOKIK_LANGUAGE
    s=localText(s);
#endif
    int w = 0;
    for (int pass = 0; pass < 2; pass++) {
      if (pass) {
        if(!left)x -= w / 2;
        y += sz * 36 / 100;
      }
      for (const unsigned char *p = (const unsigned char *)s; *p;) {
        unsigned ch = *p++;
        if ((ch == 194 || ch == 195) && *p)
          ch = (ch == 195 ? 64 : 0) + *p++;
        if (ch < 32 || ch > 255)
          ch = 63;
        unsigned i = ch - 32;
        auto g = sz == 20 ? font20 + offsets20[i] : font28 + offsets28[i];
        int adv = *g++;
        if (!pass) {
          w += adv;
          continue;
        }
        for (int row = 0; row < sz + 6; row++)
          for (int col = 0; col < adv + 4; col += 2) {
            unsigned pair = *g++;
            if (!pair)
              continue;
            for (int j = 0; j < 2; j++) {
              int a = j ? pair & 15 : pair >> 4, px = x + col + j - 2,
                  py = y + row - sz;
              if (a && unsigned(px) < 466 && unsigned(py) < 466) {
                int k = index(px, py);
                pixels[k] = mix(pixels[k], fg, a);
              }
            }
          }
        x += adv;
      }
      if (!pass && w > maxWidth && sz == 28) {
        label(s, x, y, 20, fg, maxWidth);
        return;
      }
    }
  }
  uint16_t mix(uint16_t a, uint16_t b, int t) {
    int r = ((a >> 11) * (15 - t) + (b >> 11) * t) / 15;
    int g = (((a >> 5) & 63) * (15 - t) + ((b >> 5) & 63) * t) / 15;
    int v = ((a & 31) * (15 - t) + (b & 31) * t) / 15;
    return (r << 11) | (g << 5) | v;
  }
  void button(int id, const char *s, int x, int y, int w, int h = 60,
              bool accent = false, int sz = 20) {
    keys[nk++] = {x, y, w, h, id};
    uint16_t color = focus == id ? 0x3650 : accent ? mint : card;
    fillRoundRect(x - w / 2, y - h / 2, w, h, h / 3, color);
    if (!accent)
      drawRoundRect(x - w / 2, y - h / 2, w, h, h / 3, 0x224c);
    label(s, x, y, sz, accent && focus != id ? bg : white, w - 10);
  }
  void title(const char *name) {
    for (int i = 0; i < 5; i++)
      fillRoundRect(209 + i * 11,
                    46 - (i == 2  ? 10
                          : i % 2 ? 7
                                  : 4),
                    6,
                    i == 2  ? 20
                    : i % 2 ? 14
                            : 8,
                    3, mint);
    label(name, 233, 86, 28, white, 310);
  }
  void back(int y = 381) { button(1, "Zurück", 233, y, 202, 56); }
  void menu(int page, int brightnessPct, int volume, bool cycle, bool storageOK,
            bool brightnessError, bool playing, bool speaker, bool audioError, bool weather=false) {
    nk = 0;
    fillScreen(bg);
    for (int y = 0; y < 180; y++)
      drawFastHLine(0, y, 466, mix(bg, 0x124b, (180 - y) / 12));

    if (page == 1) {
      title("Nookik");
      if(weather){
        button(2,"Einstellungen",166,146,188,58,false,20);
        button(38,"Quiz",326,146,116,58,true,28);
      }else button(2, "Einstellungen", 233, 146, 304, 58, true, 28);
      if(weather){
        button(30,"Social",146,212,166,58,false,28);
        button(36,"Wetter",320,212,166,58,false,28);
      }else button(30, "Nookik Social", 233, 212, 340, 58);
      if(weather)button(37,"Gefühle",146,280,166,60,false,28);
      else button(4, "WLAN", 146, 280, 166, 60, false, 28);
      button(26, "App", 320, 280, 166, 60, false, 28);
      button(1, "Gesicht", 159, 354, 142, 64);
      button(23, "Uhr", 307, 354, 142, 64, true);
    } else if (page == 2) {
      title("Einstellungen");
      button(3, "Lautstärke", 233, 144, 304, 58, false, 28);
      button(24, "Helligkeit", 233, 209, 330, 58, false, 28);
      button(4, "WLAN", 124, 274, 120, 58);
      bool on = cycle;
      button(25, "", 297, 274, 208, 58, on);
      uint16_t ink = on && focus != 25 ? bg : white;
      label(on ? "Random an" : "Random aus", 317, 274, 20, ink, 154);
      fillRoundRect(206, 266, 28, 4, 2, ink);
      arrow(228, 268, 1, ink);
      fillRoundRect(210, 279, 28, 4, 2, ink);
      arrow(216, 281, -1, ink);
      button(7, "Funk-Update", 233, 339, 290, 58);
      back(402);
    } else if (page == 3 || page == 11) {
      title(page == 11 ? "Helligkeit" : "Lautstärke");
      int v = page == 11 ? brightnessPct : volume;
      int pos = 83 + (page == 11 ? ((v - 5) * 300 + 47) / 95 : 3 * v);
      char text[6] = {
          '1', char('0' + v / 10 % 10), char('0' + v % 10), ' ', '%', 0};
      label(text + (v < 10 ? 2 : v < 100 ? 1 : 0), 233, 144, 28, mint);
      for (int i = 0; i < 31; i++) {
        int h = 12 + i;
        fillRoundRect(80 + i * 10, 222 - h / 2, 6, h, 3,
                      83 + i * 10 <= pos && v ? mint : 0x326e);
      }
      fillCircle(pos, 222, 21, 0x146f);
      fillCircle(pos, 222, 15, white);
      if (page == 11) {
        label("Dunkel", 111, 281, 20, muted);
        label("Hell", 355, 281, 20, muted);
        if (!storageOK || brightnessError)
          label("Nicht gespeichert", 233, 326, 20, muted);
      } else {

        button(5,
               !speaker     ? "Audio aus"
               : playing    ? "Stopp"
               : audioError ? "Erneut testen"
                            : "Testen",
               233, 304, 258, 64, true, 28);
      }
      back();
    }
  }
  void digit(int x, int y, int n, uint16_t ink) {
    constexpr unsigned bits[] = {63, 6, 91, 79, 102, 109, 125, 7, 127, 111, 64};
    unsigned mask = bits[n];
    for (int i = 0; i < 7; i++) {
      if (!(mask & (1u << i)))
        continue;
      if (i == 0 || i == 3 || i == 6)
        fillRoundRect(x - 18,
                      y + (i == 0   ? -40
                           : i == 3 ? 30
                                    : -5),
                      36, 10, 5, ink);
      else
        fillRoundRect(x + (i < 3 ? 13 : -23), y + (i == 1 || i == 5 ? -34 : 2),
                      10, 32, 5, ink);
    }
  }
  void clockFace(int hour, int minute, int second, int bob4, int bob7,
                 const char *date, bool valid, bool online, bool icon) {
    fillScreen(bg);
    static constexpr int positions[60][2] = {
        {233, 18},  {255, 19},  {277, 22},  {299, 28},  {320, 36},  {340, 46},
        {359, 59},  {376, 73},  {392, 89},  {406, 106}, {419, 125}, {429, 145},
        {437, 166}, {443, 188}, {446, 210}, {448, 233}, {446, 255}, {443, 277},
        {437, 299}, {429, 320}, {419, 340}, {406, 359}, {392, 376}, {376, 392},
        {359, 406}, {340, 419}, {320, 429}, {299, 437}, {277, 443}, {255, 446},
        {233, 448}, {210, 446}, {188, 443}, {166, 437}, {145, 429}, {125, 419},
        {106, 406}, {89, 392},  {73, 376},  {59, 359},  {46, 340},  {36, 320},
        {28, 299},  {22, 277},  {19, 255},  {18, 233},  {19, 210},  {22, 188},
        {28, 166},  {36, 145},  {46, 125},  {59, 106},  {73, 89},   {89, 73},
        {106, 59},  {125, 46},  {145, 36},  {166, 28},  {188, 22},  {210, 19}};
    for (int i = 0; i < 60; i++)
      fillCircle(positions[i][0], positions[i][1], i % 5 ? 2 : 4,
                 valid && i <= second ? mint : 0x224c);
    for (int side = -1; side <= 1; side += 2) {
      int x = 233 + side * 96, y = 210 + bob4;
      int number = side < 0 ? hour : minute;
      uint16_t ink = side < 0 ? mint : 0x65ff;
      fillRoundRect(x - 76, y - 65, 152, 130, 54, ink);
      fillRoundRect(x - 72, y - 61, 144, 122, 50, card);
      digit(x - 29, y, valid ? number / 10 : 10, white);
      digit(x + 29, y, valid ? number % 10 : 10, white);
      fillRoundRect(x - 30, y - 86 - (side > 0 ? bob7 : 0), 60, 10, 5, ink);
      fillRoundRect(x - 17, 293, 34, 11, 5, 0xfa75);
      fillCircle(233, y + side * 14, 6, second % 2 ? white : muted);
    }
    for (int x = -63; x <= 63; x += 2)
      fillCircle(233 + x, 336 - (24 + bob4) * x * x / 3969, 6, white);
    if (valid) {
      label(date, 233, 77, 20, mint);
      if (!icon)
        label("NOOKIK", 233, 381, 20, muted);
    } else if (!icon)
      label(online ? "Zeitabgleich ..." : "WLAN verbinden", 233, 380, 20, mint);
  }
};
} // namespace MiniDisplay
