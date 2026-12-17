# Finger fit study

Open any SCAD file, set the part selector and render with F6 before exporting STL. All dimensions are millimetres. These are parametric fit studies. No measured fit or print result is available.

| File | Selectors | First check |
| --- | --- | --- |
| tolerance_coupon.scad | One strip | Notched end starts at 2.8 mm and increases by 0.1 mm per hole to 3.3 mm. Check M3 clearance. |
| finger.scad | set, proximal, middle, distal | Nominal 45, 28 and 24 mm spans. Check fork, tongue, drill access and both channels. |
| finger_test_rig.scad | set, pulley, guide, knuckle, base | Loose pieces. Check horn pattern and clamp positions against the servo. |

For the PLA trial use 0.12–0.16 mm layers, four walls and 30–40% gyroid. Lay the broad dorsal face down. Support the elevated tongues where needed and keep support out of the line paths. Print the plate, guide and coupon on their large faces, the pulley flat and the knuckle fork upward. Ream cheek holes to 3.0 mm and tongue holes to 3.2 mm only after checking a coupon. Dry-fit the joint before drilling the horn mount. Align and clamp the separate guide and knuckle to the plate.

The rounded bosses, clearance and line exits need physical review. The models omit a complete arm, assembled servo mount, validated joint stops and any production tolerances. See [tendon geometry](../docs/tendon-system.md).
