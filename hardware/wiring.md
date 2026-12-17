# Proposed signal connections

See [power and stop wiring](../docs/electronics.md) before connecting the supply. Use a common logic reference. Check all assignments against [pins.h](../firmware/include/pins.h).

## ESP32 pin map [CONFIRM]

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

## PCA9685 channel map [CONFIRM]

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


## Carrier connections

Use the STEP and DIR inputs on each carrier and join the two active-low enable inputs to GPIO13. Verify a disabled state through reset with the real carrier. Set MS1 and MS2 low for the proposed 8 microsteps. Identify the two motor coil pairs from the motor datasheet or continuity readings with all power disconnected. Connect each pair to a separate driver phase.

Each flex divider runs from 3.3 V through the flex element to the ADC tap, then through 47 kΩ to ground. Check each tap at both extremes before connecting the ESP32. The optional EMG input is disabled. No body-connected circuit has been verified.
