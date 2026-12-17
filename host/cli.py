import argparse
from arm import Arm, ArmError


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--port")
    with Arm(parser.parse_args().port) as arm:
        print(arm.command("STATUS"))
        while True:
            try:
                line = input("arm> ").strip()
                if line.lower() in ("quit", "exit"):
                    break
                if not line:
                    continue
                response = arm.command(line)
                while arm.events:
                    print(arm.events.popleft())
                print(response)
            except (ArmError, ValueError) as e:
                print(e)
            except (EOFError, KeyboardInterrupt):
                break
        arm.command("STOP")


if __name__ == "__main__":
    main()
