#include "Calibration.h"
#include "StepperJoint.h"
#include <stdlib.h>
#ifdef ARDUINO
#include <Preferences.h>
#endif
void Calibration::reset() {
  version = cfg::calibrationVersion;
  for (auto &s : servo)
    s = {cfg::openUs, cfg::closedUs};
  for (int i = 0; i < 5; i++) {
    flat[i] = cfg::flexFlat;
    bent[i] = cfg::flexBent;
  }
  for (int i = 0; i < 2; i++)
    home[i] = cfg::axes[i].home;
  threshold = cfg::threshold;
  hysteresis = cfg::hysteresis;
}
bool Calibration::valid() const {
  if (version != cfg::calibrationVersion || threshold <= hysteresis ||
      threshold >= 4095 || hysteresis < 0)
    return false;
  for (auto &s : servo)
    if (s.open < cfg::minUs || s.open > cfg::maxUs || s.closed < cfg::minUs ||
        s.closed > cfg::maxUs || s.open == s.closed)
      return false;
  for (int i = 0; i < 5; i++)
    if (flat[i] <= 0 || flat[i] >= 4095 || bent[i] <= 0 || bent[i] >= 4095 ||
        abs(flat[i] - bent[i]) < 10)
      return false;
  for (int i = 0; i < 2; i++)
    if (!StepperJoint(cfg::axes[i]).accepts(home[i]))
      return false;
  return true;
}
#ifdef ARDUINO
bool Calibration::save() const {
  Preferences store;
  if (!valid() || !store.begin("arm", false))
    return false;
  bool ok = store.putBytes("settings", this, sizeof(*this)) == sizeof(*this);
  store.end();
  return ok;
}
bool Calibration::load() {
  Preferences store;
  Calibration candidate{};
  if (!store.begin("arm", true))
    return false;
  bool ok = store.getBytes("settings", &candidate, sizeof(candidate)) ==
                sizeof(candidate) &&
            candidate.valid();
  store.end();
  if (ok)
    *this = candidate;
  return ok;
}
#endif
