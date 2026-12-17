# Verification plan

## Reproducible software checks

From the project root, with PlatformIO and pyserial installed, run the following.

```sh
pio test -d firmware -e native
pio run -d firmware -e esp32dev -e finger_test
python -m unittest discover -s host -v
python host/sequence.py host/examples/demo_sequence.json
```

The C++ tests cover parser errors, servo and step conversions, presets, sensor handling and latches. The host uses a mock serial transport. The sequence command previews the example offline. None of these checks measures physical motion.

## Hardware acceptance

Keep each box open until a dated run records the firmware revision, hardware configuration, method and result. Use an independent support for the elbow and keep people outside the mechanism's sweep.


- [ ] Each finger opens and closes fully, smoothly, without servo hum
- [ ] 100 open/close cycles with no knot slip or fraying
- [ ] Homing succeeds 5 times in a row from random start positions
- [ ] Soft limits reject out-of-range commands
- [ ] E-stop stops all motion within 100 ms
- [ ] Elbow holds position with power off (worm gear)
- [ ] Glove mode tracks all five fingers

For the stop test, log the independent cut signal and motor rail with suitable instrumentation. Establish mechanical stopping time separately. Start homing trials only within a verified approach region. The stock timeout cannot cover full travel. Inspect tendons after the first 50 cycles and stop at any damage.
