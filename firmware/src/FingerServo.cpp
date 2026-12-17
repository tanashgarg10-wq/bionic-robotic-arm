#include "FingerServo.h"
#include <math.h>
float FingerServo::clamp(float p) { return fmaxf(0, fminf(100, p)); }
int FingerServo::pulse(float p, Limits limits) {
  // A negative span is intentional for a mirrored actuator.
  return lroundf(limits.open + (limits.closed - limits.open) * clamp(p) / 100);
}
void FingerServo::update(float seconds, float speed) {
  float delta = target - current, bound = seconds * speed;
  current = fabsf(delta) <= bound ? target : current + copysignf(bound, delta);
}
