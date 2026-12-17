#pragma once
#include "FingerServo.h"
struct Calibration {
  uint32_t version;
  Limits servo[7];
  int flat[5], bent[5], threshold, hysteresis;
  float home[2];
  void reset();
  bool valid() const;
  bool save() const;
  bool load();
};
