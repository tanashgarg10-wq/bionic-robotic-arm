# Bionic Arm: Project Specification

This document describes the complete design of a desktop bionic arm: mechanics, electronics, firmware, host software and repository layout. It is the single source of truth for generating the code and documentation in this repository.

---

## 0. Instructions for the code generator (read first)

1. Follow this spec exactly. Do not add features, sensors or hardware that are not described here.
2. Every value marked **[CONFIRM]** is a default. Keep it as a named constant in `firmware/include/config.h` (or the relevant config file) so it can be changed in one place. Do not hard-code it anywhere else.
3. Generate files one at a time in the order of the repository layout (section 12). Every firmware file must compile with PlatformIO for the target board in section 4.
4. No blocking `delay()` calls in the firmware main loop. All motion is non-blocking.
5. Comment code in plain English. Explain *why*, not just *what*.
6. Leave image placeholders in docs as `![description](images/<name>.jpg)`. Real photos will be added by the author.

### Build values to fill in (author)

| Item | Default | Actual build |
|---|---|---|
| Microcontroller | ESP32 DevKit V1 (30-pin) | [CONFIRM] |
| Finger servos | MG90-series, 180° positional, metal gear | [CONFIRM] |
| Number of finger servos | 6 (5 flex + 1 thumb swing) | [CONFIRM] |
| Wrist rotation servo | Not fitted (optional channel reserved) | [CONFIRM] |
| Stepper drivers | 2 × TMC2209, standalone (STEP/DIR) mode | [CONFIRM] |
| Microstepping | 8 (TMC2209 standalone, MS1 = MS2 = GND) | [CONFIRM] |
| Base drive | NEMA 17 + GT2 belt 20T → 80T (4:1) | [CONFIRM] |
| Elbow drive | NEMA 17 + worm gear, 30:1 | [CONFIRM] |
| Control input | Serial commands + flex-sensor glove | [CONFIRM] |
| Main power supply | 12 V, 5 A | [CONFIRM] |

---

## 1. Overview

A 3D-printed, human-scale bionic arm with:

- a rotating base (stepper),
- an elbow joint (stepper with self-locking worm gear),
- a tendon-driven hand: five fingers plus thumb opposition, each driven by its own micro servo.

The arm can be controlled from a computer over USB serial, from a flex-sensor glove worn by the operator, or by running preset gestures.

### Degrees of freedom

| ID | Joint | Actuator | Range |
|---|---|---|---|
| J0 | Base rotation (yaw) | NEMA 17 stepper, 4:1 belt | −170° to +170° |
| J1 | Elbow flexion (pitch) | NEMA 17 stepper, 30:1 worm | 0° (straight) to 135° |
| F0 | Thumb flexion | MG90 servo, tendon | 0–100 % |
| F1 | Index flexion | MG90 servo, tendon | 0–100 % |
| F2 | Middle flexion | MG90 servo, tendon | 0–100 % |
| F3 | Ring flexion | MG90 servo, tendon | 0–100 % |
| F4 | Pinky flexion | MG90 servo, tendon | 0–100 % |
| F5 | Thumb opposition (swing) | MG90 servo, direct linkage | 0–100 % |
| F6 | Wrist rotation (optional) | MG90 servo, direct | 0–100 % |

Finger positions are always expressed as **0 % = fully open, 100 % = fully closed**, never as raw servo angles, outside the calibration layer.

---

## 2. Mechanical design

### 2.1 Base
- Turntable bearing (lazy-susan type) carries the full weight of the arm. The stepper never carries axial load.
- NEMA 17 drives the turntable through a GT2 belt, 20-tooth motor pulley to 80-tooth turntable pulley (4:1).
- An endstop switch at a known angle is used for homing.
- Rotation is limited in software to ±170° so cables crossing the base do not wind up.

### 2.2 Upper arm and elbow
- Upper arm: printed PETG (or 2020 aluminium extrusion) column.
- Elbow: 30:1 worm gear. The worm drive is self-locking, so the forearm holds its position with motor power off.
- The elbow stepper is mounted low on the upper arm to keep mass near the base; it drives the worm through a shaft.
- Endstop switch at the fully straight (0°) position for homing.
- Gravity load estimate at the elbow: about 1.0–1.6 N·m with the hand and a 200 g payload, which is why a reduction is required (a bare NEMA 17 holds only about 0.4–0.5 N·m).

### 2.3 Forearm servo bay
- The finger-flexion servos sit in the forearm and pull the fingers through tendons.
- The thumb-swing servo sits in the palm and moves the thumb directly through a short linkage.
- Each flexion servo is mounted on its side with its shaft perpendicular to the finger axis. A two-groove pulley on the servo horn carries the two tendons for one finger.

### 2.4 Tendon system
- Tendon material: braided PE fishing line (Dyneema/Spectra type), 0.4 mm, 40 lb.
- Each finger has two lines:
  - **Flex line** on the palm side, 4.5 mm below the joint pins. Pulling it curls the finger.
  - **Extend line** on the back, 4.5 mm above the joint pins. Pulling it straightens the finger.
- Both lines wrap in opposite directions on the same servo pulley. When the pulley turns, one line is wound in and the other is paid out by the same length, so the finger is actively driven both ways.
- Equal moment arms (4.5 mm on both sides) are required for the two lines to stay in balance.
- A wrist guide block (with PTFE tube inserts) routes the lines from the pulleys into the palm.
- Each line is anchored at the fingertip with a stopper knot in a 4 mm pocket, and clamped under an M2 screw on the pulley at the other end.

### 2.5 Finger geometry
| Parameter | Value |
|---|---|
| Finger width / height | 18 mm / 16 mm |
| Proximal segment (pin to pin) | 45 mm |
| Middle segment (pin to pin) | 28 mm |
| Distal segment (pin to tip) | 24 mm |
| Joint type | Fork and tongue, M3 × 20 bolt pins with nyloc nuts |
| Joint limits (mechanical stops) | MCP 0–90°, PIP 0–100°, DIP 0–80° |
| Tendon channels | 2.0 mm diameter, 1.5 mm countersinks at every exit |
| Line travel, open to fully closed | about 21 mm |
| Servo pulley | 15 mm groove diameter (7.5 mm radius) |
| Servo rotation, open to fully closed | about 160° |
| Max line tension (MG90 stall) | about 26 N |

Because one tendon drives all three joints of a finger, the finger is underactuated: it wraps around objects of different shapes automatically.

### 2.6 Materials and printing
- PLA for finger segments and test parts; PETG for load-bearing parts (elbow, base, servo bay).
- 0.12–0.16 mm layers for fingers, 4 walls, 30–40 % gyroid infill.
- Finger segments printed dorsal side down; pin holes modeled at 2.8 mm and drilled to 3.0 mm (fork cheeks) and 3.2 mm (tongues).
- CAD is parametric OpenSCAD, stored in `cad/`.

---

## 3. Electronics

### 3.1 Block diagram

```
12 V PSU ──┬── TMC2209 #1 (VM) ── NEMA 17 base
           ├── TMC2209 #2 (VM) ── NEMA 17 elbow
           ├── Buck 12 V → 6 V, 5 A ── PCA9685 V+ (servo rail) ── 6–7 × MG90
           └── Buck 12 V → 5 V ── ESP32 VIN, PCA9685 VCC (logic via 3.3 V), sensors
ESP32 ── I2C ── PCA9685 (0x40)
ESP32 ── STEP/DIR/EN ── TMC2209 #1, #2
ESP32 ── GPIO ── endstops, E-stop sense, status LED
ESP32 ── ADC ── flex glove sensors / EMG sensor (optional)
All grounds common.
```

### 3.2 Power rules
- Servo rail: 6 V, at least 5 A. A 1000 µF electrolytic capacitor across V+ and GND at the PCA9685.
- Each TMC2209: 100 µF capacitor across VM and GND, close to the driver.
- Servos are never powered from the ESP32.
- The E-stop switch cuts the 12 V feed to the drivers and the servo buck converter. The ESP32 stays powered and detects the E-stop through a sense pin.
- Never connect or disconnect a stepper motor while its driver is powered.

### 3.3 ESP32 pin map [CONFIRM]

| Function | GPIO | Notes |
|---|---|---|
| I2C SDA (PCA9685) | 21 | |
| I2C SCL (PCA9685) | 22 | |
| Base STEP | 25 | |
| Base DIR | 26 | |
| Elbow STEP | 27 | |
| Elbow DIR | 14 | |
| Drivers ENABLE (shared, active LOW) | 13 | HIGH = motors off |
| Base endstop | 18 | INPUT_PULLUP, switch to GND, LOW = triggered |
| Elbow endstop | 19 | INPUT_PULLUP, switch to GND, LOW = triggered |
| E-stop sense | 23 | INPUT_PULLUP, LOW = E-stop pressed |
| Status LED | 2 | Onboard LED |
| Flex sensor thumb | 36 | ADC1, 47 kΩ divider |
| Flex sensor index | 39 | ADC1 |
| Flex sensor middle | 34 | ADC1 |
| Flex sensor ring | 35 | ADC1 |
| Flex sensor pinky | 32 | ADC1 |
| EMG sensor (optional) | 33 | ADC1, MyoWare 2.0 envelope output |

Only ADC1 pins are used for analog inputs so they keep working when Wi-Fi is on.

### 3.4 PCA9685 channel map [CONFIRM]

| Channel | Servo |
|---|---|
| 0 | F0 Thumb flexion |
| 1 | F1 Index |
| 2 | F2 Middle |
| 3 | F3 Ring |
| 4 | F4 Pinky |
| 5 | F5 Thumb swing |
| 6 | F6 Wrist rotation (optional) |

PWM frequency 50 Hz. MG90 pulse range 500–2400 µs [CONFIRM]. The calibrated open/closed pulse for each servo is always inside this range.

---

## 4. Firmware

### 4.1 Platform
- PlatformIO, Arduino framework, board `esp32dev`.
- Libraries:
  - `adafruit/Adafruit PWM Servo Driver Library` (PCA9685)
  - `waspinator/AccelStepper` (stepper acceleration profiles)
  - ESP32 `Preferences` (stores calibration in flash)
- Serial: 115200 baud, line-based ASCII protocol (section 5).

### 4.2 Module structure

| File | Responsibility |
|---|---|
| `config.h` | All tunable constants: steps per degree, limits, speeds, servo channels, pulse ranges, gesture table defaults |
| `pins.h` | GPIO assignments from section 3.3 |
| `FingerServo.h/.cpp` | One finger: maps 0–100 % to a calibrated pulse, enforces limits, slews smoothly toward the target at a set rate |
| `Hand.h/.cpp` | Owns all `FingerServo` objects, applies gestures and multi-finger commands |
| `StepperJoint.h/.cpp` | One stepper joint: degrees ↔ steps, soft limits, homing to an endstop, wraps `AccelStepper` |
| `Calibration.h/.cpp` | Load/save per-servo open/closed pulses and stepper offsets using `Preferences` |
| `CommandParser.h/.cpp` | Reads serial lines, parses commands, dispatches them, returns `OK` / `ERR` responses |
| `Safety.h/.cpp` | E-stop monitoring, fault state, command watchdog, enable/disable of drivers |
| `GloveInput.h/.cpp` | Reads flex sensors, filters them, maps them to finger percentages using glove calibration |
| `EmgInput.h/.cpp` | Optional: threshold on the EMG envelope with hysteresis, toggles between two gestures |
| `main.cpp` | Setup, state machine, calls `update()` on every module each loop |

Every module has `begin()` and a non-blocking `update()` called every loop iteration.

### 4.3 State machine

```
BOOT → HOMING → IDLE ⇄ MOVING
  any state → ESTOP (E-stop pressed)
  any state → FAULT (homing timeout, limit violation, internal error)
ESTOP → IDLE only after the E-stop is released AND a HOME command completes
FAULT → IDLE only after a CLEAR command and a HOME command
```

- **BOOT:** initialize hardware, load calibration, drivers disabled, fingers commanded to open.
- **HOMING:** home the elbow first (so the forearm is in a known safe position), then the base. Each joint moves slowly toward its endstop, backs off, re-approaches at a lower speed, then sets zero. Homing timeout: 20 s per joint [CONFIRM].
- **IDLE:** holding position, accepting commands.
- **MOVING:** at least one joint or finger has not reached its target.
- **ESTOP:** drivers disabled, servo targets frozen, all motion commands rejected with `ERR ESTOP`.
- **FAULT:** like ESTOP, but entered by software. Reports the reason.

Joint motion commands (J0/J1) are rejected with `ERR NOT_HOMED` until homing has completed.

### 4.4 Motion parameters [CONFIRM]

| Parameter | Base (J0) | Elbow (J1) |
|---|---|---|
| Steps per motor revolution | 200 | 200 |
| Microstepping | 8 | 8 |
| Gear ratio | 4 | 30 |
| Steps per degree | 200 × 8 × 4 / 360 = 17.78 | 200 × 8 × 30 / 360 = 133.33 |
| Soft limits | −170° to +170° | 0° to 135° |
| Max speed | 30 °/s | 15 °/s |
| Acceleration | 60 °/s² | 30 °/s² |
| Homing speed (fast / slow) | 10 / 3 °/s | 5 / 2 °/s |
| Home position after homing | 0° | 0° (straight) |

Finger servos:
- Default slew rate: 180 % per second (full open → closed in about 0.55 s) [CONFIRM].
- Targets are clamped to 0–100 %.
- Servo outputs are disabled (PWM off) in ESTOP and FAULT, so a stalled finger is never left pulling.

### 4.5 Calibration data
Stored in flash under the namespace `arm`:
- For each servo channel: `open_us`, `closed_us` (pulse widths in µs). Defaults: 700 / 2200 [CONFIRM]. Open may be greater than closed if the servo is mounted mirrored; the mapping handles either direction.
- Glove: `flex_min[5]`, `flex_max[5]` raw ADC readings for a flat and a fully bent hand.
- EMG: `emg_threshold`, `emg_hysteresis`.

### 4.6 Gestures
Values are finger percentages in the order Thumb flex, Index, Middle, Ring, Pinky, Thumb swing.

| Name | F0 | F1 | F2 | F3 | F4 | F5 |
|---|---|---|---|---|---|---|
| OPEN | 0 | 0 | 0 | 0 | 0 | 0 |
| FIST | 70 | 100 | 100 | 100 | 100 | 60 |
| POINT | 70 | 0 | 100 | 100 | 100 | 60 |
| PINCH | 55 | 55 | 0 | 0 | 0 | 90 |
| PEACE | 70 | 0 | 0 | 100 | 100 | 60 |
| THUMBSUP | 0 | 100 | 100 | 100 | 100 | 0 |
| ROCK | 70 | 0 | 100 | 100 | 0 | 60 |
| GRIP | 60 | 85 | 85 | 85 | 85 | 80 |

GRIP is the general-purpose "hold an object" pose. Gestures are stored in a table in `config.h` so new ones can be added without code changes.

### 4.7 Input modes
- `SERIAL` (default): fingers and joints move only on serial commands.
- `GLOVE`: finger targets follow the flex glove continuously (low-pass filtered, 20 Hz update). Joints still follow serial commands.
- `EMG`: each contraction above threshold toggles between two gestures (default OPEN ↔ GRIP).

---

## 5. Serial protocol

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

---

## 6. Host software (Python)

Located in `host/`. Python 3.10+, dependencies in `host/requirements.txt` (`pyserial`, and `mediapipe` + `opencv-python` for the optional tracker).

| Script | Purpose |
|---|---|
| `arm.py` | `Arm` class wrapping the serial protocol: `connect()`, `home()`, `move_joint()`, `set_finger()`, `gesture()`, `status()`. Parses responses and raises exceptions on `ERR`. |
| `cli.py` | Interactive terminal: type commands, see responses. Auto-detects the serial port. |
| `gui.py` | Tkinter control panel: sliders for J0, J1 and each finger, buttons for HOME, STOP and each gesture, live status bar. |
| `calibrate.py` | Guided calibration wizard: walks through each servo, lets the user nudge the pulse until the finger is fully open / fully closed, then saves. |
| `sequence.py` | Plays a list of timed commands from a YAML/JSON file (for demos). |
| `hand_tracking.py` | Optional: uses a webcam and MediaPipe Hands to estimate the operator's finger curl and stream `HAND` commands at 15–20 Hz. |
| `examples/demo_sequence.json` | Example demo: home, wave, count 1–5 on the fingers, pick-and-place pose. |

---

## 7. Calibration procedure (documented in `docs/calibration.md`)

1. Power on with the E-stop released. Run `HOME`.
2. For each finger servo: use `CAL SERVO <id> RAW <us>` (or `calibrate.py`) to find the pulse where the finger is fully open without the servo humming, then fully closed without humming. Back off 30–50 µs from each limit. Save with `CAL SERVO ... OPEN/CLOSED`.
3. Run `GESTURE OPEN` and `GESTURE FIST` and check every finger reaches its end without buzzing.
4. Glove: wear it, hold the hand flat, `CAL GLOVE FLAT`; make a fist, `CAL GLOVE FIST`.
5. `CAL SAVE`.

Re-tension the tendons after the first ~50 cycles; braided line beds in. Re-check calibration afterwards.

---

## 8. Safety behavior
- The E-stop is a physical switch that cuts motor power; the firmware also detects it and enters ESTOP.
- Watchdog: in GLOVE or EMG mode, if no valid sensor update arrives for 500 ms, finger targets freeze.
- Servo targets are always clamped to the calibrated range, so no finger is driven against its mechanical stop.
- Steppers are disabled (EN HIGH) in ESTOP, FAULT and BOOT.
- Joint commands are rejected until homing is complete.

---

## 9. Testing

`test/` contains PlatformIO native unit tests (Unity) for code that does not touch hardware:
- `CommandParser`: valid commands, bad arguments, unknown commands, case-insensitivity.
- `FingerServo` mapping: 0 % → open pulse, 100 % → closed pulse, clamping, mirrored servos.
- `StepperJoint` conversions: degrees ↔ steps for both joints, soft-limit rejection.
- Gesture table: every gesture has 6 values in 0–100.

Hardware test checklist (`docs/testing.md`):
- [ ] Each finger opens and closes fully, smoothly, without servo hum
- [ ] 100 open/close cycles with no knot slip or fraying
- [ ] Homing succeeds 5 times in a row from random start positions
- [ ] Soft limits reject out-of-range commands
- [ ] E-stop stops all motion within 100 ms
- [ ] Elbow holds position with power off (worm gear)
- [ ] Glove mode tracks all five fingers

---

## 10. Bill of materials (`hardware/BOM.csv`)

Columns: `Item, Qty, Specification, Used for, Notes`.

| Item | Qty | Specification |
|---|---|---|
| ESP32 DevKit V1 | 1 | 30-pin |
| PCA9685 board | 1 | 16-channel, I2C |
| MG90-series servo | 6 (+1 optional wrist) | Metal gear, 180° positional |
| NEMA 17 stepper | 2 | 1.5–1.7 A, about 0.45 N·m holding |
| TMC2209 driver | 2 | Standalone mode |
| Worm gear set | 1 | 30:1 (or printed) |
| GT2 pulleys + belt | 1 set | 20T, 80T, closed belt to suit |
| Turntable bearing | 1 | Lazy-susan type, 100–150 mm |
| 608 bearings | 2 | Elbow pivot |
| Endstop switches | 2 | Micro-switch |
| E-stop | 1 | Latching mushroom switch |
| 12 V PSU | 1 | 5 A |
| Buck converter 6 V | 1 | 5 A+ |
| Buck converter 5 V | 1 | 2 A |
| Capacitors | 1 × 1000 µF, 2 × 100 µF | 25 V |
| PE braided line | 10 m | 0.4 mm, 40 lb |
| PTFE tube | 30 cm | 2 mm ID / 4 mm OD |
| M3 × 20 bolts + nyloc nuts | 18 | Finger joints |
| M2 screws | 12 | Pulley line clamps |
| Flex sensors | 5 | 2.2" or 4.5" (glove) |
| Resistors | 5 | 47 kΩ (flex dividers) |
| MyoWare 2.0 (optional) | 1 | EMG |
| PLA / PETG filament | ~1 kg each | |

---

## 11. Documentation set (`docs/`)

| File | Content |
|---|---|
| `architecture.md` | Overview, DoF table, block diagram, state machine |
| `mechanical.md` | Base, elbow, forearm, tendon system, finger geometry, print settings |
| `tendon-system.md` | How flex/extend lines work, moment arms, travel calculation, tensioning procedure |
| `electronics.md` | Power tree, wiring, pin map, PCA9685 channels, safety wiring |
| `firmware.md` | Module structure, motion parameters, how to build and flash |
| `protocol.md` | Full serial protocol reference (section 5) |
| `calibration.md` | Section 7, step by step |
| `assembly.md` | Build order: single finger rig → hand → electronics → elbow → base → glove |
| `testing.md` | Section 9 checklist |
| `troubleshooting.md` | Symptoms, causes, fixes (finger won't open, jerky motion, servo hum, missed steps, ESP32 resets) |

---

## 12. Repository layout

```
bionic-arm/
├── README.md
├── LICENSE                      (MIT)
├── PROJECT_SPEC.md              (this file)
├── .gitignore                   (PlatformIO, Python, OS files)
├── .github/
│   └── workflows/
│       └── build.yml            (PlatformIO build + native tests on every push)
├── firmware/
│   ├── platformio.ini           (env:esp32dev and env:native for tests)
│   ├── include/
│   │   ├── config.h
│   │   └── pins.h
│   ├── src/
│   │   ├── main.cpp
│   │   ├── FingerServo.h / .cpp
│   │   ├── Hand.h / .cpp
│   │   ├── StepperJoint.h / .cpp
│   │   ├── Calibration.h / .cpp
│   │   ├── CommandParser.h / .cpp
│   │   ├── Safety.h / .cpp
│   │   ├── GloveInput.h / .cpp
│   │   └── EmgInput.h / .cpp
│   ├── test/
│   │   └── test_native/
│   │       ├── test_parser.cpp
│   │       ├── test_finger_mapping.cpp
│   │       └── test_stepper_math.cpp
│   └── tools/
│       └── finger_test/
│           └── finger_test.ino  (standalone single-finger test sketch)
├── host/
│   ├── requirements.txt
│   ├── arm.py
│   ├── cli.py
│   ├── gui.py
│   ├── calibrate.py
│   ├── sequence.py
│   ├── hand_tracking.py
│   └── examples/
│       └── demo_sequence.json
├── cad/
│   ├── finger.scad              (parametric finger segments)
│   ├── finger_test_rig.scad     (rig, pulley, guide, knuckle)
│   ├── tolerance_coupon.scad
│   └── README.md                (print settings and orientation per part)
├── hardware/
│   ├── BOM.csv
│   └── wiring.md                (pin-by-pin wiring tables)
├── docs/
│   └── (files from section 11)
└── images/
    └── (build photos, wiring photos, demo GIFs added by the author)
```

---

## 13. README outline

1. Project title, one-line description, hero photo or GIF placeholder.
2. Features: DoF list, tendon-driven underactuated fingers, homing and soft limits, serial/glove/EMG control, gesture presets.
3. How it works: three short paragraphs (structure, tendon fingers, control), each linking to the detailed doc.
4. Hardware summary table and link to `hardware/BOM.csv`.
5. Wiring summary and link to `docs/electronics.md`.
6. Getting started: print the parts, assemble, flash the firmware (`pio run -t upload`), run `python host/cli.py`, run `HOME`, try `GESTURE FIST`.
7. Serial command quick reference (top 8 commands) and link to `docs/protocol.md`.
8. Calibration summary and link.
9. Project status and roadmap: N20 linear-actuator fingers with linkages, wrist flexion, EMG pattern recognition, PETG/aluminium v2 frame.
10. Lessons learned (author fills in).
11. License and credits (tendon finger concept inspired by open-source prosthetic and robot hand projects).