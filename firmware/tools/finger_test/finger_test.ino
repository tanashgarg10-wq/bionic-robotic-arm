// Standalone ESP32 bench sketch. Fit only an unloaded servo on channel zero.
// Uses the project headers when compiled in place with PlatformIO.
#include "config.h"
#include "pins.h"
#include <Adafruit_PWMServoDriver.h>
#include <Wire.h>
Adafruit_PWMServoDriver driver(cfg::pwmAddress);
bool ready = false, armed = false;
int pulse = 1500;
void off() {
  armed = false;
  if (ready)
    driver.setPWM(cfg::channel[0], 0, 4096);
}
void setup() {
  pinMode(pins::enable, OUTPUT);
  digitalWrite(pins::enable, HIGH);
  pinMode(pins::estop, INPUT_PULLUP);
  Serial.begin(cfg::baud);
  Wire.begin(pins::sda, pins::scl);
  ready = driver.begin();
  if (ready)
    driver.setPWMFreq(cfg::pwmHz);
  off();
  Serial.println("a = arm at centre, +/- = 10 us, x = PWM off");
}
void loop() {
  if (!ready || !cfg::motorOutput || digitalRead(pins::estop) == LOW) {
    if (armed)
      off();
    if (Serial.available()) {
      Serial.read();
      Serial.println("Locked");
    }
    return;
  }
  if (!Serial.available())
    return;
  int key = Serial.read();
  if (key == 'x') {
    off();
    return;
  }
  if (key == 'a') {
    pulse = 1500;
    armed = true;
  } else if (armed && (key == '+' || key == '-'))
    pulse = constrain(pulse + (key == '+' ? 10 : -10), cfg::minUs, cfg::maxUs);
  else
    return;
  if (driver.setPWM(cfg::channel[0], 0,
                    lroundf(pulse * 4096.f * cfg::pwmHz / 1000000.f)) != 0)
    off();
  else
    Serial.println(pulse);
}
