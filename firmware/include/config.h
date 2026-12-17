#pragma once
#include <stdint.h>

// Provisional design values. Check every axis, switch and power rail before
// enabling.
namespace cfg {
constexpr uint32_t calibrationVersion = 1;
constexpr bool motorOutput = false;
constexpr bool wrist = false, emg = false;
constexpr int channels = wrist ? 7 : 6;
constexpr unsigned long baud = 115200;
constexpr int pwmAddress = 0x40, pwmHz = 50, minUs = 500, maxUs = 2400;
constexpr int openUs = 700, closedUs = 2200;
constexpr int channel[] = {0, 1, 2, 3, 4, 5, 6};
constexpr float slew = 180, filterAlpha = 0.25f;
constexpr unsigned sampleMs = 50, watchdogMs = 500, homeMs = 20000,
                   pulseMs = 20;
constexpr int flexFlat = 1000, flexBent = 3000, threshold = 2000,
              hysteresis = 200;
constexpr int stepsPerRev = 200, microsteps = 8;
struct Axis {
  float ratio, low, high, speed, acceleration, fast, slow, home, backoff;
  bool reverse;
};
constexpr Axis axes[] = {{4, -170, 170, 30, 60, 10, 3, 0, 2, false},
                         {30, 0, 135, 15, 30, 5, 2, 0, 2, false}};
struct Pose {
  const char *name;
  uint8_t values[6];
};
constexpr Pose poses[] = {{"OPEN", {0, 0, 0, 0, 0, 0}},
                          {"FIST", {70, 100, 100, 100, 100, 60}},
                          {"POINT", {70, 0, 100, 100, 100, 60}},
                          {"PINCH", {55, 55, 0, 0, 0, 90}},
                          {"PEACE", {70, 0, 0, 100, 100, 60}},
                          {"THUMBSUP", {0, 100, 100, 100, 100, 0}},
                          {"ROCK", {70, 0, 100, 100, 0, 60}},
                          {"GRIP", {60, 85, 85, 85, 85, 80}}};
} // namespace cfg
