#include "Calibration.h"
#include "CommandParser.h"
#include "EmgInput.h"
#include "GloveInput.h"
#include "Hand.h"
#include "Safety.h"
#include "StepperJoint.h"
#include "config.h"
#include "pins.h"
#include <Adafruit_PWMServoDriver.h>
#include <Arduino.h>
#include <Wire.h>

namespace {
AccelStepper base(AccelStepper::DRIVER, pins::step[0], pins::dir[0]);
AccelStepper elbow(AccelStepper::DRIVER, pins::step[1], pins::dir[1]);
StepperJoint joints[] = {StepperJoint(cfg::axes[0]),
                         StepperJoint(cfg::axes[1])};
Adafruit_PWMServoDriver pwm(cfg::pwmAddress);
Hand hand;
GloveInput glove;
EmgInput emg;
Calibration cal;
Safety safety;
bool pwmReady = false;
int homingAxis = 1;
uint32_t lastPulse = 0, lastSample = 0;
int raw[cfg::channels] = {}, sent[cfg::channels] = {};
char mode[8] = "SERIAL";

bool pressed() { return digitalRead(pins::estop) == LOW; }
void publish() {
  static State previous = State::Boot;
  if (previous == safety.state)
    return;
  previous = safety.state;
  Serial.printf("EVT state=%s", safety.name());
  if (safety.fault)
    Serial.printf(" reason=%s", safety.fault);
  Serial.println();
}
void halt(bool disable) {
  if (disable)
    digitalWrite(pins::enable, HIGH);
  strcpy(mode, "SERIAL");
  hand.stop();
  for (auto &j : joints)
    j.stop();
  if (disable)
    for (int i = 0; i < cfg::channels; i++) {
      if (pwmReady)
        pwm.setPWM(cfg::channel[i], 0, 4096);
      raw[i] = sent[i] = 0;
    }
}
void fault(const char *why) {
  safety.trip(why);
  halt(true);
  publish();
}
void checkStop() {
  State prev = safety.state;
  safety.update(pressed());
  if (prev != safety.state) {
    halt(true);
    publish();
  }
}
void status() {
  Serial.printf("OK state=%s j0=%.1f j1=%.1f f=", safety.name(),
                joints[0].position(), joints[1].position());
  for (int i = 0; i < 7; i++)
    Serial.printf("%s%d", i ? "," : "",
                  i < cfg::channels ? (int)lroundf(hand.finger[i].position())
                                    : 0);
  Serial.printf(" mode=%s homed=%d outputs=%d", mode, safety.homed,
                cfg::motorOutput);
  if (safety.fault)
    Serial.printf(" reason=%s", safety.fault);
  Serial.println();
}
void readGlove(int *data) {
  for (int i = 0; i < 5; i++)
    data[i] = analogRead(pins::flex[i]);
}
void sensors(uint32_t now) {
  if (!strcmp(mode, "SERIAL"))
    return;
  if (safety.stale(now))
    hand.stop();
  if (now - lastSample < cfg::sampleMs)
    return;
  lastSample = now;
  if (!strcmp(mode, "GLOVE")) {
    int data[5];
    float pct[5];
    readGlove(data);
    if (!glove.update(data, cal, pct))
      return;
    for (int i = 0; i < 5; i++)
      hand.finger[i].set(pct[i]);
  } else {
    int level = analogRead(pins::emg);
    if (level <= 0 || level >= 4095)
      return;
    const char *pose = emg.update(level, cal);
    if (pose)
      hand.gesture(pose);
  }
  safety.validSample(now);
}
void runMotion(uint32_t now) {
  if (!safety.armed())
    return;
  if (safety.state == State::Homing) {
    auto &j = joints[homingAxis];
    const char *why =
        j.update(now, digitalRead(pins::limit[homingAxis]) == LOW);
    if (why) {
      fault(why);
      return;
    }
    if (j.homing())
      return;
    if (homingAxis == 1) {
      homingAxis = 0;
      joints[0].home(now, cal.home[0]);
      return;
    }
    safety.homed = true;
    safety.state = State::Idle;
    lastPulse = now;
  }
  for (int i = 0; i < 2; i++) {
    const char *why = joints[i].update(now, digitalRead(pins::limit[i]) == LOW);
    if (why) {
      fault(why);
      return;
    }
  }
  sensors(now);
  if (now - lastPulse >= cfg::pulseMs) {
    lastPulse = now;
    // Limit catch-up after a slow bus transaction to one normal slew increment.
    hand.update(cfg::pulseMs / 1000.f);
    for (int i = 0; i < cfg::channels; i++) {
      int us =
          raw[i] ? raw[i]
                 : FingerServo::pulse(hand.finger[i].position(), cal.servo[i]);
      if (us == sent[i])
        continue;
      if (pressed()) {
        checkStop();
        return;
      }
      if (pwm.setPWM(cfg::channel[i], 0,
                     lroundf(us * 4096.f * cfg::pwmHz / 1000000.f)) != 0) {
        fault("PWM_IO");
        return;
      }
      sent[i] = us;
    }
  }
  safety.state = (hand.busy() || joints[0].busy() || joints[1].busy())
                     ? State::Moving
                     : State::Idle;
}
void clearRaw() {
  for (int i = 0; i < cfg::channels; i++)
    if (raw[i]) {
      auto lim = cal.servo[i];
      hand.finger[i].sync(100.f * (raw[i] - lim.open) /
                          (lim.closed - lim.open));
      raw[i] = 0;
    }
}
const char *execute(const Command &c) {
  auto op = c.op;
  auto v = c.values;
  if (op == Op::Stop) {
    bool aborted = safety.state == State::Homing;
    halt(!safety.homed);
    if (aborted)
      safety.state = State::Boot;
    else if (safety.homed)
      safety.state = State::Idle;
    return nullptr;
  }
  if (pressed() || (safety.state == State::Estop && op != Op::Home))
    return "ESTOP";
  if (op == Op::Clear) {
    if (safety.state != State::Fault)
      return "BAD_ARGS";
    safety = Safety();
    return nullptr;
  }
  if (safety.state == State::Fault)
    return "FAULT";
  if (safety.state == State::Homing)
    return "BUSY";
  if (op == Op::Home) {
    if (!cfg::motorOutput || !pwmReady || !cal.valid()) {
      fault(!cfg::motorOutput ? "OUTPUT_LOCK"
                              : (!pwmReady ? "PWM_INIT" : "CAL_INVALID"));
      return "FAULT";
    }
    if (safety.state == State::Moving)
      return "BUSY";
    halt(true);
    safety.homed = false;
    safety.state = State::Homing;
    homingAxis = 1;
    joints[1].home(millis(), cal.home[1]);
    digitalWrite(pins::enable, LOW);
    hand.gesture("OPEN");
    return nullptr;
  }
  if (!safety.homed)
    return "NOT_HOMED";
  if (op == Op::J0 || op == Op::J1) {
    auto &j = joints[op == Op::J1];
    if (!j.accepts(v[0]))
      return "OUT_OF_RANGE";
    j.move(v[0]);
    return nullptr;
  }
  if (op == Op::Speed) {
    if (!strcmp(c.arg, "FINGERS"))
      hand.speed = v[0];
    else
      joints[c.arg[1] == '1'].speed(v[0]);
    return nullptr;
  }
  if (op == Op::Mode) {
    if (!cal.valid())
      return "BAD_ARGS";
    clearRaw();
    hand.stop();
    strcpy(mode, c.arg);
    glove.reset();
    emg = EmgInput();
    safety.validSample(millis());
    return nullptr;
  }
  if (strcmp(mode, "SERIAL"))
    return "BUSY";
  if (op == Op::Gesture || op == Op::Finger || op == Op::Hand) {
    if (!cal.valid())
      return "BAD_ARGS";
    clearRaw();
    if (op == Op::Gesture)
      hand.gesture(c.arg);
    else if (op == Op::Finger)
      hand.finger[(int)v[0]].set(v[1]);
    else
      for (int i = 0; i < 6; i++)
        hand.finger[i].set(v[i]);
    return nullptr;
  }
  if (hand.busy() || joints[0].busy() || joints[1].busy())
    return "BUSY";
  if (op == Op::Servo) {
    int id = (int)v[0], us = (int)v[1];
    if (!strcmp(c.arg, "RAW"))
      raw[id] = us;
    else {
      Limits l = cal.servo[id];
      if (!strcmp(c.arg, "OPEN"))
        l.open = us;
      else
        l.closed = us;
      if (l.open == l.closed)
        return "BAD_ARGS";
      cal.servo[id] = l;
    }
  } else if (op == Op::Glove) {
    int sample[5];
    readGlove(sample);
    for (int x : sample)
      if (x <= 0 || x >= 4095)
        return "OUT_OF_RANGE";
    memcpy(!strcmp(c.arg, "FLAT") ? cal.flat : cal.bent, sample,
           sizeof(sample));
  } else if (op == Op::Save) {
    if (!cal.valid())
      return "BAD_ARGS";
    if (!cal.save()) {
      fault("FLASH_WRITE");
      return "FAULT";
    }
  } else if (op == Op::Load || op == Op::Reset) {
    if (op == Op::Load && !cal.load())
      return "BAD_ARGS";
    if (op == Op::Reset)
      cal.reset();
    // A new set of references invalidates the current coordinates.
    safety.homed = false;
    halt(true);
    safety.state = State::Boot;
  } else
    return "UNKNOWN_CMD";
  return nullptr;
}
void respond(char *line, bool overflow) {
  Command c{};
  const char *error = overflow ? "BAD_ARGS" : parse(line, c);
  if (!error) {
    if (c.op == Op::Status) {
      status();
      return;
    }
    if (c.op == Op::Help) {
      Serial.println(
          "OK HELP STATUS HOME J0 J1 F HAND GESTURE SPEED MODE STOP CLEAR CAL");
      return;
    }
    error = execute(c);
  }
  if (error)
    Serial.printf("ERR %s command rejected\n", error);
  else
    Serial.println("OK");
}
void pollSerial() {
  static char line[128];
  static size_t used = 0;
  static bool overflow = false;
  // A continuous stream must not starve the step generators or stop input.
  for (int budget = 0; budget < 24 && Serial.available(); budget++) {
    int ch = Serial.read();
    if (ch == '\n') {
      line[used] = 0;
      respond(line, overflow);
      used = 0;
      overflow = false;
      return;
    }
    if (ch == '\r')
      continue;
    if (ch <= 0 || ch > 127 || used >= sizeof(line) - 1)
      overflow = true;
    else
      line[used++] = static_cast<char>(ch);
  }
}
} // namespace
void setup() {
  pinMode(pins::enable, OUTPUT);
  digitalWrite(pins::enable, HIGH);
  pinMode(pins::estop, INPUT_PULLUP);
  pinMode(pins::led, OUTPUT);
  for (auto pin : pins::limit)
    pinMode(pin, INPUT_PULLUP);
  Serial.begin(cfg::baud);
  cal.reset();
  cal.load();
  joints[0].begin(base);
  joints[1].begin(elbow);
  Wire.begin(pins::sda, pins::scl);
  Wire.setTimeOut(10);
  pwmReady = pwm.begin();
  if (pwmReady)
    pwm.setPWMFreq(cfg::pwmHz);
  halt(true);
  checkStop();
}
void loop() {
  checkStop();
  pollSerial();
  checkStop();
  runMotion(millis());
  publish();
  digitalWrite(pins::led, safety.homed ? HIGH : LOW);
}
