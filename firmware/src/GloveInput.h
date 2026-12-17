#pragma once
#include "Calibration.h"
class GloveInput {
  float filtered[5] = {};
  bool ready = false;

public:
  void reset() { ready = false; }
  bool update(const int raw[5], const Calibration &c, float pct[5]);
};
