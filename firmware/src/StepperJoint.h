#pragma once
#include "config.h"
#ifdef ARDUINO
#include <AccelStepper.h>
#endif
class StepperJoint {
  const cfg::Axis &a;

public:
  explicit StepperJoint(const cfg::Axis &settings) : a(settings) {}
  long steps(float deg) const;
  float toDegrees(long count) const;
  bool accepts(float deg) const;
#ifdef ARDUINO
private:
  AccelStepper *motor = nullptr;
  enum Phase { SEEK, RELEASE, APPROACH, DONE } phase = DONE;
  uint32_t started = 0;
  long hit = 0;
  float maxSpeed = 0, offset = 0;
  bool leaving = false;

public:
  void begin(AccelStepper &driver);
  void speed(float value);
  void home(uint32_t now, float reference);
  bool homing() const { return phase != DONE; }
  const char *update(uint32_t now, bool pressed);
  float position() const { return toDegrees(motor->currentPosition()); }
  bool busy() const { return homing() || motor->distanceToGo() != 0; }
  void move(float deg) { motor->moveTo(steps(deg)); }
  void stop();
#endif
};
