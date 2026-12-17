#include "EmgInput.h"
const char *EmgInput::update(int raw, const Calibration &c) {
  if (raw <= 0 || raw >= 4095)
    return nullptr;
  if (raw < c.threshold - c.hysteresis)
    active = false;
  if (active || raw < c.threshold)
    return nullptr;
  active = true;
  grip = !grip;
  return grip ? "GRIP" : "OPEN";
}
