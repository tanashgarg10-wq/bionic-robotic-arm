# Troubleshooting at the bench

Remove actuator power and support the links before handling the arm.

| Symptom | First measurement | Next action |
| --- | --- | --- |
| HOME returns FAULT | Read STATUS reason | OUTPUT_LOCK is intentional. Review commissioning. PWM_INIT means the board did not initialise. |
| HOME_TIMEOUT | Measure approach distance and confirm DIR polarity without a load | Check switch wiring and the configured approach region. Avoid repeatedly driving into a stop. |
| SWITCH_STUCK or SWITCH_LOST | Test switch continuity across its mechanical travel | Correct the lever position and measured backoff. |
| Finger will not straighten | Inspect the dorsal line and guide friction | Re-thread the opposite groove and take up slack. |
| Hum at an endpoint | Check tension with actuator power removed | Reduce travel before retesting. Verify the horn has clearance. |
| Jerky motion or missed steps | Check pulley slip, driver temperature and supply droop | Reduce speed and acceleration. Re-home after a lost step. |
| ESP32 resets | Measure the logic rail when servos start | Check supply separation, return paths, buck rating and local capacitance. |
| Glove stops responding | Measure the five dividers and check for a rail reading | Repair open circuits and recapture endpoints. A stuck midrange reading can evade the watchdog. |
| Python sees multiple ports | Run python -m serial.tools.list_ports | Supply --port with the controller's device path. Close other serial monitors. |
