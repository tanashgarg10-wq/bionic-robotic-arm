#pragma once
#include "config.h"
struct Limits {
  int open, closed;
};
class FingerServo {
  float current = 0, target = 0;

public:
  static float clamp(float p);
  static int pulse(float p, Limits limits);
  void set(float pct) { target = clamp(pct); }
  void stop() { target = current; }
  void sync(float pct) { current = target = clamp(pct); }
  float position() const { return current; }
  bool busy() const { return target != current; }
  void update(float seconds, float speed);
};
