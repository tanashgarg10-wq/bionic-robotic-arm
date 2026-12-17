#include "EmgInput.h"
#include "GloveInput.h"
#include "Hand.h"
#include "Safety.h"
#include <unity.h>
void test_mapping() {
  Limits normal{800, 2200}, mirror{2200, 800};
  TEST_ASSERT_EQUAL_INT(800, FingerServo::pulse(-5, normal));
  TEST_ASSERT_EQUAL_INT(2200, FingerServo::pulse(100, normal));
  TEST_ASSERT_EQUAL_INT(1500, FingerServo::pulse(50, mirror));
  TEST_ASSERT_EQUAL_INT(800, FingerServo::pulse(120, mirror));
  TEST_ASSERT_EQUAL_INT(2200, FingerServo::pulse(0, mirror));
  FingerServo f;
  f.set(200);
  f.update(.1f, 100);
  TEST_ASSERT_FLOAT_WITHIN(.01, 10, f.position());
  f.stop();
  f.update(1, 100);
  TEST_ASSERT_FALSE(f.busy());
}
void test_poses() {
  Hand h;
  for (auto &p : cfg::poses) {
    TEST_ASSERT_EQUAL_INT(6, sizeof(p.values));
    TEST_ASSERT_TRUE(h.gesture(p.name));
    h.update(2);
    for (int i = 0; i < 6; i++) {
      TEST_ASSERT_TRUE(p.values[i] <= 100);
      TEST_ASSERT_EQUAL_INT(p.values[i], (int)h.finger[i].position());
    }
  }
  TEST_ASSERT_FALSE(h.gesture("NONE"));
}
void test_inputs() {
  Calibration cal;
  cal.reset();
  TEST_ASSERT_TRUE(cal.valid());
  int raw[] = {2000, 2000, 2000, 2000, 2000};
  float f[5];
  GloveInput g;
  cal.flat[0] = 3000;
  cal.bent[0] = 1000;
  TEST_ASSERT_TRUE(g.update(raw, cal, f));
  TEST_ASSERT_FLOAT_WITHIN(.1, 50, f[0]);
  raw[0] = 4095;
  TEST_ASSERT_FALSE(g.update(raw, cal, f));
  EmgInput e;
  TEST_ASSERT_EQUAL_STRING("GRIP", e.update(cal.threshold, cal));
  TEST_ASSERT_NULL(e.update(cal.threshold + 1, cal));
  TEST_ASSERT_NULL(e.update(cal.threshold - 1, cal));
  TEST_ASSERT_NULL(e.update(cal.threshold - cal.hysteresis - 1, cal));
  TEST_ASSERT_EQUAL_STRING("OPEN", e.update(cal.threshold, cal));
  cal.servo[0].closed = cal.servo[0].open;
  TEST_ASSERT_FALSE(cal.valid());
}
void test_latches() {
  Safety s;
  s.homed = true;
  s.update(true);
  s.update(false);
  TEST_ASSERT_FALSE(s.armed());
  TEST_ASSERT_EQUAL_STRING("ESTOP", s.name());
  s.trip("SWITCH");
  s.update(true);
  s.update(false);
  TEST_ASSERT_EQUAL_STRING("FAULT", s.name());
  s.validSample(UINT32_MAX - 10);
  TEST_ASSERT_FALSE(s.stale(20));
  TEST_ASSERT_TRUE(s.stale(cfg::watchdogMs));
}
