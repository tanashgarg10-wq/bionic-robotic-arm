#include "CommandParser.h"
#include "config.h"
#include <ctype.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
const char *parse(char *line, Command &c) {
  const char *bad = "BAD_ARGS", *range = "OUT_OF_RANGE";
  for (char *p = line; *p; p++)
    *p = toupper((unsigned char)*p);
  char *v[7], *context = nullptr;
  int n = 0;
  for (char *p = strtok_r(line, " \r\t\n", &context); p;
       p = strtok_r(nullptr, " \r\t\n", &context)) {
    if (n == 7)
      return bad;
    v[n++] = p;
  }
  if (!n)
    return bad;
  auto is = [&](int i, const char *s) { return i < n && !strcmp(v[i], s); };
  auto number = [&](int i, int j) {
    if (i >= n)
      return false;
    char *end;
    float x = strtof(v[i], &end);
    if (*end || !isfinite(x))
      return false;
    c.values[j] = x;
    return true;
  };
  auto arg = [&](int i) {
    if (i >= n || strlen(v[i]) >= sizeof(c.arg))
      return false;
    strcpy(c.arg, v[i]);
    return true;
  };
  auto id = [&](int i) {
    return number(i, 0) && floorf(c.values[0]) == c.values[0];
  };
  auto simple = [&](Op op, int count) -> const char * {
    c.op = op;
    return n == count ? nullptr : bad;
  };
  if (is(0, "HELP"))
    return simple(Op::Help, 1);
  if (is(0, "STATUS"))
    return simple(Op::Status, 1);
  if (is(0, "HOME"))
    return simple(Op::Home, 1);
  if (is(0, "STOP"))
    return simple(Op::Stop, 1);
  if (is(0, "CLEAR"))
    return simple(Op::Clear, 1);
  if (is(0, "J0") || is(0, "J1"))
    return number(1, 0) ? simple(is(0, "J0") ? Op::J0 : Op::J1, 2) : bad;
  if (is(0, "F")) {
    if (!id(1) || !number(2, 1))
      return bad;
    if (c.values[0] < 0 || c.values[0] >= cfg::channels)
      return range;
    return simple(Op::Finger, 3);
  }
  if (is(0, "HAND")) {
    for (int i = 0; i < 6; i++)
      if (!number(i + 1, i))
        return bad;
    return simple(Op::Hand, 7);
  }
  if (is(0, "GESTURE")) {
    for (auto &p : cfg::poses)
      if (is(1, p.name) && arg(1))
        return simple(Op::Gesture, 2);
    return bad;
  }
  if (is(0, "SPEED")) {
    if (!(is(1, "J0") || is(1, "J1") || is(1, "FINGERS")) || !arg(1) ||
        !number(2, 0))
      return bad;
    float cap = is(1, "FINGERS") ? cfg::slew : cfg::axes[is(1, "J1")].speed;
    return c.values[0] < 0.1f || c.values[0] > cap ? range
                                                   : simple(Op::Speed, 3);
  }
  if (is(0, "MODE"))
    return (is(1, "SERIAL") || is(1, "GLOVE") || (cfg::emg && is(1, "EMG"))) &&
                   arg(1)
               ? simple(Op::Mode, 2)
               : bad;
  if (!is(0, "CAL"))
    return "UNKNOWN_CMD";
  if (is(1, "SAVE"))
    return simple(Op::Save, 2);
  if (is(1, "LOAD"))
    return simple(Op::Load, 2);
  if (is(1, "RESET"))
    return simple(Op::Reset, 2);
  if (is(1, "GLOVE"))
    return (is(2, "FLAT") || is(2, "FIST")) && arg(2) ? simple(Op::Glove, 3)
                                                      : bad;
  if (!is(1, "SERVO") || !id(2) ||
      !(is(3, "OPEN") || is(3, "CLOSED") || is(3, "RAW")) || !arg(3) ||
      !number(4, 1) || floorf(c.values[1]) != c.values[1])
    return bad;
  if (c.values[0] < 0 || c.values[0] >= cfg::channels ||
      c.values[1] < cfg::minUs || c.values[1] > cfg::maxUs)
    return range;
  return simple(Op::Servo, 5);
}
