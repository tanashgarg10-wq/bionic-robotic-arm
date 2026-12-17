#pragma once
#include "config.h"
enum class State { Boot, Homing, Idle, Moving, Estop, Fault };
class Safety {
  uint32_t sampled = 0;

public:
  State state = State::Boot;
  bool homed = false;
  const char *fault = nullptr;
  void trip(const char *reason) {
    homed = false;
    fault = reason;
    state = State::Fault;
  }
  void update(bool pressed);
  bool armed() const { return homed || state == State::Homing; }
  void validSample(uint32_t now) { sampled = now; }
  bool stale(uint32_t now) const { return now - sampled >= cfg::watchdogMs; }
  const char *name() const;
};
