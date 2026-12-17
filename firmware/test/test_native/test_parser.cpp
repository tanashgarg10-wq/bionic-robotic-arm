#include "CommandParser.h"
#include <string.h>
#include <unity.h>
static const char *check(const char *s, Command &cmd) {
  char buf[128];
  strcpy(buf, s);
  return parse(buf, cmd);
}
void test_parser() {
  Command c{};
  TEST_ASSERT_NULL(check("  gEsTuRe pinch", c));
  TEST_ASSERT_EQUAL_STRING("PINCH", c.arg);
  TEST_ASSERT_NULL(check("j0 -12.5", c));
  TEST_ASSERT_FLOAT_WITHIN(.01, -12.5, c.values[0]);
  TEST_ASSERT_NULL(check("HAND 0 0 0 5 90 50", c));
  TEST_ASSERT_EQUAL_STRING("BAD_ARGS", check("HAND 0 0 0 0 0", c));
  TEST_ASSERT_EQUAL_STRING("UNKNOWN_CMD", check("jump", c));
  TEST_ASSERT_EQUAL_STRING("BAD_ARGS", check("J0 nan", c));
  TEST_ASSERT_EQUAL_STRING("BAD_ARGS", check("STOP extra", c));
  TEST_ASSERT_EQUAL_STRING("BAD_ARGS", check("F 1.5 0", c));
  TEST_ASSERT_EQUAL_STRING("OUT_OF_RANGE", check("CAL SERVO 0 RAW 2500", c));
  TEST_ASSERT_EQUAL_STRING("OUT_OF_RANGE", check("SPEED J0 -1", c));
  TEST_ASSERT_NULL(check("CAL SERVO 2 CLOSED 1700", c));
}
