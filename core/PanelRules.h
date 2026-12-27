// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>

namespace PanelRules {
constexpr int defaultVolume = 65;
constexpr int defaultLight = 39;

inline bool doubleTap(bool waiting, uint32_t previous, uint32_t now) {
  return waiting && now - previous <= 500u;
}
inline int clampPanel(int v, int ceiling) {
  return v < 0 ? 0 : (v > ceiling ? ceiling : v);
}
inline int brightnessAt(int x) {
  return 5 + (clampPanel(x - 83, 300) * 95 + 150) / 300;
}
inline int volumeAt(int x) {
  return clampPanel((x - 82) / 3, 100);
}
}
