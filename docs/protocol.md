# USB serial reference

- 115200 baud, 8N1. Commands are ASCII, one per line, terminated by `\n`. Case-insensitive.
- Every command gets exactly one response line: `OK`, `OK <data>` or `ERR <CODE> <message>`.
- Angles are in degrees, finger values in percent.

| Command | Example | Action |
|---|---|---|
| `HELP` | `HELP` | List commands |
| `STATUS` | `STATUS` | Report state, joint angles, finger percentages, input mode |
| `HOME` | `HOME` | Run the homing sequence |
| `J0 <deg>` | `J0 45` | Move base to an absolute angle |
| `J1 <deg>` | `J1 90` | Move elbow to an absolute angle |
| `F <id> <pct>` | `F 1 100` | Move one finger (0–6) |
| `HAND <f0> <f1> <f2> <f3> <f4> <f5>` | `HAND 0 0 100 100 100 60` | Set all fingers at once |
| `GESTURE <name>` | `GESTURE PINCH` | Run a named gesture |
| `SPEED <joint> <value>` | `SPEED J0 20` | Set max speed (°/s for joints, %/s for `FINGERS`) |
| `MODE <SERIAL/GLOVE/EMG>` | `MODE GLOVE` | Change input mode |
| `STOP` | `STOP` | Stop all motion immediately and hold the current position |
| `CLEAR` | `CLEAR` | Clear a FAULT state |
| `CAL SERVO <id> OPEN <us>` | `CAL SERVO 1 OPEN 720` | Set the open pulse for a servo |
| `CAL SERVO <id> CLOSED <us>` | `CAL SERVO 1 CLOSED 2150` | Set the closed pulse |
| `CAL SERVO <id> RAW <us>` | `CAL SERVO 1 RAW 1500` | Drive a servo to a raw pulse to find its limits |
| `CAL GLOVE FLAT` / `CAL GLOVE FIST` | `CAL GLOVE FLAT` | Record glove minimum / maximum |
| `CAL SAVE` / `CAL LOAD` / `CAL RESET` | `CAL SAVE` | Save to flash / reload / restore defaults |

`STATUS` response format (one line, key=value pairs):

```
OK state=IDLE j0=45.0 j1=90.0 f=0,0,100,100,100,60,0 mode=SERIAL homed=1
```

Error codes: `UNKNOWN_CMD`, `BAD_ARGS`, `OUT_OF_RANGE`, `NOT_HOMED`, `ESTOP`, `FAULT`, `BUSY`.

The firmware also sends one unsolicited line whenever the state changes:

```
EVT state=MOVING
```

## Behaviour of this implementation

* Send at most 127 ASCII characters before the newline. Empty or oversized lines return BAD_ARGS. Carriage returns are ignored.
* OK acknowledges acceptance. Poll STATUS until homed=1 and state=IDLE before assuming a move or HOME has finished. The f values and joint angles are commanded estimates. A RAW override bypasses the percentage display.
* STATUS adds outputs=0 or 1 for the compile-time output setting and reason when faulted. F6 reads zero unless fitted. Unavailable wrist commands return OUT_OF_RANGE, and disabled EMG returns BAD_ARGS.
* The locked build accepts HELP, STATUS, STOP and fault recovery. HOME latches OUTPUT_LOCK. With the lock removed, issue HOME before motion or calibration. A physical stop must be released first.
* SPEED accepts 0.1 up to the configured axis maximum or finger slew. The parser clamps finger percentages at the actuator layer and rejects out-of-range joint angles.
* Choose MODE SERIAL before direct hand control. STOP holds the last demand, cancels input tracking and returns to SERIAL. STOP does not remove power. In a fault or emergency, use the independent physical cutoff.
* CAL LOAD and CAL RESET invalidate homing. CAL RESET changes RAM until CAL SAVE. A raw pulse remains active until the next hand command, mode change or shutdown.
