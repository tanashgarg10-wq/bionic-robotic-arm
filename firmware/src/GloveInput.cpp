#include "GloveInput.h"
bool GloveInput::update(const int raw[5], const Calibration &c, float pct[5]) {
  for (int i = 0; i < 5; i++)
    if (raw[i] <= 0 || raw[i] >= 4095 || c.bent[i] == c.flat[i])
      return false;
  for (int i = 0; i < 5; i++) {
    filtered[i] = ready
                      ? filtered[i] + cfg::filterAlpha * (raw[i] - filtered[i])
                      : raw[i];
    pct[i] = FingerServo::clamp(100 * (filtered[i] - c.flat[i]) /
                                (c.bent[i] - c.flat[i]));
  }
  ready = true;
  return true;
}
