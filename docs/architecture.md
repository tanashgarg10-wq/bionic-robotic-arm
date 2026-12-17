# Arm architecture

The design calls for a human-scale 3D-printed arm with the following joints.

- a rotating base (stepper),
- an elbow joint (stepper with a worm drive, pending backdrive tests),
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

## Signal and power paths

```mermaid
flowchart TD
  PC[Python host] -->|USB serial| MCU[ESP32]
  G[Flex glove] -->|ADC1| MCU
  M[Optional EMG] -->|ADC1| MCU
  S[Reference switches] --> MCU
  MCU -->|I2C| P[PCA9685]
  P --> F[Six servos]
  MCU -->|STEP and DIR| T[Two TMC2209 drivers]
  T --> J[Base and elbow]
  E[Physical E-stop] -->|Sense| MCU
  E -->|Interrupt power| A[Actuator supply]
  A --> T
  A --> B[Servo buck converter]
  B --> F
```

## State transitions

```mermaid
stateDiagram-v2
  [*] --> BOOT
  BOOT --> HOMING: HOME with outputs enabled
  HOMING --> IDLE: elbow then base referenced
  HOMING --> BOOT: STOP
  IDLE --> MOVING: motion requested
  MOVING --> IDLE: targets reached or STOP
  MOVING --> ESTOP: physical stop
  ESTOP --> HOMING: released and HOME
  HOMING --> FAULT: timeout or switch error
  FAULT --> BOOT: CLEAR
```

The stop input takes priority in every state. A pre-existing fault remains latched after release. A software stop during homing invalidates both references. See [firmware](firmware.md) for the commissioning lock and [electronics](electronics.md) for the separate power cutoff.
