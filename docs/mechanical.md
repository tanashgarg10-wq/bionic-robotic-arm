# Mechanical design

### 2.1 Base
- Turntable bearing (lazy-susan type) carries the full weight of the arm. The stepper never carries axial load.
- NEMA 17 drives the turntable through a GT2 belt, 20-tooth motor pulley to 80-tooth turntable pulley (4:1).
- An endstop switch at a known angle is used for homing.
- Rotation is limited in software to ±170° so cables crossing the base do not wind up.

### 2.2 Upper arm and elbow
- Upper arm: printed PETG (or 2020 aluminium extrusion) column.
- Elbow: 30:1 worm gear. Self-locking is a design assumption. Support the forearm independently until backdrive testing is complete.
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

Because one tendon drives all three joints of a finger, the finger is underactuated: it can conform to an object if friction and joint geometry allow it.

### 2.6 Materials and printing
- PLA for finger segments and test parts; PETG for load-bearing parts (elbow, base, servo bay).
- 0.12–0.16 mm layers for fingers, 4 walls, 30–40 % gyroid infill.
- Finger segments printed dorsal side down; pin holes modeled at 2.8 mm and drilled to 3.0 mm (fork cheeks) and 3.2 mm (tongues).
- [OpenSCAD prototypes](../cad/) cover the finger and test fixture only.

The numbers above are targets. The draft finger model does not implement validated hard stops or a full joint clearance envelope. Check for collisions before applying tension.

<!-- ![Finger assembly](../images/finger.jpg) -->
