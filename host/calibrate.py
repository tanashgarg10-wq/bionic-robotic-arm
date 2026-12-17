"""Interactive calibration. The user selects and confirms every endpoint."""

import argparse
from arm import Arm, ArmError


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--port")
    p.add_argument("--wrist", action="store_true")
    args = p.parse_args()
    with Arm(args.port) as arm:
        if (
            input(
                "Verify support, travel, E-stop and unloaded tendons. Type HOME to move: "
            )
            != "HOME"
        ):
            return
        arm.home()
        try:
            for i in range(7 if args.wrist else 6):
                value = int(input(f"F{i}: known safe starting pulse in us? "))
                arm.command(f"CAL SERVO {i} RAW {value}")
                for end in ["OPEN", "CLOSED"]:
                    while True:
                        change = input(
                            f"F{i} {end} at {value} us. +/-10, +/-25, set (back off 30–50 us), or quit: "
                        ).strip()
                        if change == "quit":
                            return
                        if change == "set":
                            arm.command(f"CAL SERVO {i} {end} {value}")
                            break
                        if change not in ("+10", "-10", "+25", "-25"):
                            continue
                        try:
                            arm.command(f"CAL SERVO {i} RAW {value+int(change)}")
                            value += int(change)
                        except ArmError as exc:
                            if "OUT_OF_RANGE" not in str(exc):
                                raise
                            print(exc)
                arm.set_finger(i, 0)
                arm.wait_idle()
            if input("Capture glove endpoints? [y/N] ") == "y":
                for pose in ["FLAT", "FIST"]:
                    input(f"Hold {pose} and press Enter")
                    arm.command("CAL GLOVE " + pose)
            if input("Type SAVE to write settings: ") == "SAVE":
                print(arm.command("CAL SAVE"))
        finally:
            arm.command("STOP")


if __name__ == "__main__":
    main()
