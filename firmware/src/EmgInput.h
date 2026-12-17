#pragma once
#include "Calibration.h"
class EmgInput {
  bool active = false, grip = false;

public:
  const char *update(int raw, const Calibration &c);
};
