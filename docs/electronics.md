# Electronics and power distribution

This is a proposed wiring plan. Confirm the carrier silkscreen, supply voltages, motor ratings and measured current before connecting a load. The [connection table](../hardware/wiring.md) and [BOM](../hardware/BOM.csv) describe the design defaults. No PCB layout, Gerbers or as-built schematic have been supplied.

## Power domains

| Branch | Proposed path | Validation |
| --- | --- | --- |
| Logic | Unswitched 12 V → 5 V buck → compatible DevKit VIN | Check the actual board's USB and VIN power selection. Avoid backfeeding USB. |
| Digital I/O | ESP32 3.3 V → PCA9685 VCC, driver VIO and sensor dividers | Confirm I²C pull-ups terminate at 3.3 V. |
| Servo | Switched 12 V → 6 V buck → PCA9685 V+ | Verify exact servo voltage rating and simultaneous peak current. Place 1000 µF across V+ and ground. |
| Steppers | Switched 12 V → each TMC2209 VM | Put 100 µF near each module, check polarity and set driver current for the actual motor and carrier. |

Connect the grounds at a low-impedance return. Keep motor return currents out of sensor traces. The 12 V, 5 A and 6 V, 5 A figures are starting estimates. Check inrush, stall current, voltage drop, protection, connector ratings and thermal margin before selecting supplies. Never unplug a motor from a live driver.

## Stop circuit

Use a properly rated independent latching cutoff for both actuator branches. Keep the logic branch alive. A separate isolated auxiliary contact pulls GPIO23 to ground when pressed. Never route 12 V to a GPIO. The sense lead is active low and a broken wire can look like a released switch. Firmware cannot guarantee torque removal. An I²C fault can prevent PWM shutdown. Releasing the stop must not automatically energise an unsafe mechanism. Review the physical restart interlock and support suspended parts independently.

## PCB review before fabrication

Check actual footprints and pin order against the modules. Separate high-current connectors, bulk capacitors and switched supplies from flex inputs. Confirm copper and fuse ratings from measured current and fabrication data. Review the ground path, driver cooling, default disabled enable level, continuity and shorts before applying power. Reconcile this plan against the actual schematic and board files when available.

[Adafruit PCA9685 pinout](https://learn.adafruit.com/16-channel-pwm-servo-driver/pinouts) · [TMC2209 datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/TMC2209_Datasheet_rev1.09.pdf)

<!-- ![Wiring photograph](../images/wiring.jpg) -->
