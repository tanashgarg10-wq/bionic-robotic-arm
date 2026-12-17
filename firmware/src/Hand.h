#pragma once
#include "FingerServo.h"
class Hand {
public:
  FingerServo finger[cfg::channels];
  float speed = cfg::slew;
  bool gesture(const char *name);
  bool busy() const;
  void stop();
  void update(float seconds);
};
