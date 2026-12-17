"""Delay each step until the previous move has completed."""

import json, argparse, time
from pathlib import Path
from arm import Arm


def load(path):
    text = Path(path).read_text(encoding="utf-8")
    if str(path).endswith((".yaml", ".yml")):
        import yaml

        steps = yaml.safe_load(text)
    else:
        steps = json.loads(text)
    if not isinstance(steps, list) or not steps:
        raise ValueError("Expected a nonempty list")
    for step in steps:
        if (
            not isinstance(step, dict)
            or not isinstance(step.get("cmd"), str)
            or not 0 <= float(step.get("hold", 0)) <= 60
        ):
            raise ValueError(step)
    return steps


def main():
    p = argparse.ArgumentParser()
    p.add_argument("file")
    p.add_argument("--port")
    p.add_argument("--run", action="store_true")
    a = p.parse_args()
    steps = load(a.file)
    if not a.run:
        for s in steps:
            print(s)
        return
    with Arm(a.port) as arm:
        try:
            for s in steps:
                print(s["cmd"])
                arm.command(s["cmd"])
                arm.wait_idle()
                time.sleep(float(s.get("hold", 0)))
        finally:
            arm.command("STOP")


if __name__ == "__main__":
    main()
