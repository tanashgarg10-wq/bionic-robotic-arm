#pragma once
enum class Op {
  Help,
  Status,
  Home,
  J0,
  J1,
  Finger,
  Hand,
  Gesture,
  Speed,
  Mode,
  Stop,
  Clear,
  Servo,
  Glove,
  Save,
  Load,
  Reset
};
struct Command {
  Op op;
  float values[6] = {};
  char arg[24] = {};
};
// Input is a mutable, null-terminated line. A null error means success.
const char *parse(char *line, Command &cmd);
