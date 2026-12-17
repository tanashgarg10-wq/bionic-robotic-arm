# Assembly order

| Stage | Work | Proceed when |
| --- | --- | --- |
| 1. Single digit | Print the [coupon and rig](../cad/README.md). Fit one M3 joint, then route both [tendons](tendon-system.md). | Full intended passive movement is free of binding. |
| 2. Hand | Label the five flex drives and the thumb linkage. Keep horns disconnected during electrical tests. | Each line is traceable and no pair crosses. |
| 3. Electronics | Check rail polarity and references with motors disconnected. Validate the physical cutoff independently of the MCU. | Logic stays powered while all actuator supplies drop. |
| 4. Elbow | Support the forearm, align bearings and worm drive and verify the home switch by hand. | No unsupported load can fall if the motor turns off. |
| 5. Base | Fit the turntable, align pulleys and route the cable loop. Establish a reachable reference at the negative end of travel. | The measured home coordinate and travel agree with configuration. |
| 6. Glove | Check five separate ADC dividers with a meter, record flat and bent readings and inspect their span. | Each channel changes monotonically. |

Review [commissioning](firmware.md) before energising a drive. A physical stop, independent support and an unloaded test area are prerequisites for validating the mechanism.

<!-- ![Complete bench layout](../images/bench.jpg) -->
