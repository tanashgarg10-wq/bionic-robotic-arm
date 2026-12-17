#include "Safety.h"
void Safety::update(bool pressed) {
  if (pressed) {
    homed = false;
    state = State::Estop;
  } else if (state == State::Estop && fault)
    state = State::Fault;
}
const char *Safety::name() const {
  static const char *labels[] = {"BOOT",   "HOMING", "IDLE",
                                 "MOVING", "ESTOP",  "FAULT"};
  return labels[static_cast<int>(state)];
}
