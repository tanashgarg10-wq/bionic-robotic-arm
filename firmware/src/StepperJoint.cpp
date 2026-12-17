#include "StepperJoint.h"
#include <math.h>
long StepperJoint::steps(float deg) const {
  return lroundf(deg * a.ratio * cfg::stepsPerRev * cfg::microsteps / 360);
}
float StepperJoint::toDegrees(long count) const {
  return count * 360.0f / (a.ratio * cfg::stepsPerRev * cfg::microsteps);
}
bool StepperJoint::accepts(float deg) const {
  return deg >= a.low && deg <= a.high;
}
#ifdef ARDUINO
void StepperJoint::begin(AccelStepper &driver) {
  motor = &driver;
  motor->setPinsInverted(a.reverse, false, false);
  motor->setAcceleration(steps(a.acceleration));
  speed(a.speed);
}
void StepperJoint::speed(float value) {
  maxSpeed = value;
  motor->setMaxSpeed(value / toDegrees(1));
}
void StepperJoint::stop() {
  phase = DONE;
  motor->setCurrentPosition(motor->currentPosition());
  speed(maxSpeed);
}
void StepperJoint::home(uint32_t now, float reference) {
  stop();
  started = now;
  phase = SEEK;
  offset = reference;
  motor->setMaxSpeed(steps(a.fast));
  motor->setSpeed(-steps(a.fast));
}
const char *StepperJoint::update(uint32_t now, bool pressed) {
  long pos = motor->currentPosition();
  if (homing() && now - started >= cfg::homeMs)
    return "HOME_TIMEOUT";
  switch (phase) {
  case SEEK:
    if (pressed) {
      phase = RELEASE;
      hit = pos;
      motor->setSpeed(steps(a.slow));
    } else
      motor->runSpeed();
    break;
  case RELEASE:
    if (pos - hit >= steps(a.backoff)) {
      if (pressed)
        return "SWITCH_STUCK";
      phase = APPROACH;
      motor->setSpeed(-steps(a.slow));
    } else
      motor->runSpeed();
    break;
  case APPROACH:
    if (pressed) {
      motor->setCurrentPosition(steps(offset));
      phase = DONE;
      leaving = true;
      speed(maxSpeed);
    } else if (pos < hit - steps(a.backoff))
      return "SWITCH_LOST";
    else
      motor->runSpeed();
    break;
  case DONE:
    // Permit departure from the reference switch, never a continued push into
    // it.
    if (!pressed)
      leaving = false;
    // A normal return to the reference can close the switch on the last step.
    if (pressed && pos == steps(offset) && motor->distanceToGo() == 0)
      leaving = true;
    if (pressed && (!leaving || motor->distanceToGo() < 0 ||
                    pos > steps(offset + a.backoff)))
      return "LIMIT";
    motor->run();
    break;
  }
  return nullptr;
}
#endif
