"""One command in flight at a time. Keep asynchronous telemetry out of responses."""

import time
from collections import deque
import serial
from serial.tools import list_ports

GESTURES = "OPEN FIST POINT PINCH PEACE THUMBSUP ROCK GRIP".split()


def detect_port():
    ports = list(list_ports.comports())
    candidates = [p.device for p in ports if p.vid is not None]
    if len(candidates) != 1:
        raise RuntimeError("Pass --port explicitly. USB ports: " + str(candidates))
    return candidates[0]


class ArmError(RuntimeError):
    pass


class Arm:
    def __init__(self, port=None, timeout=2):
        self.port = port
        self.timeout = timeout
        self.io = None
        self.events = deque(maxlen=32)

    def connect(self):
        self.io = serial.Serial(
            self.port or detect_port(), 115200, timeout=0.12, write_timeout=1
        )
        # DTR can reset an ESP32 DevKit when the port opens.
        time.sleep(2)
        self.io.reset_input_buffer()
        return self

    def close(self):
        if self.io:
            self.io.close()

    def __enter__(self):
        return self.connect()

    def __exit__(self, *args):
        self.close()

    def command(self, text):
        if (
            not text.strip()
            or len(text) > 127
            or not text.isascii()
            or not text.isprintable()
        ):
            raise ValueError(
                "Expected one printable ASCII command, up to 127 characters"
            )
        if self.io is None:
            raise ArmError("Connect first")
        self.io.write((text + "\n").encode("ascii"))
        deadline = time.monotonic() + self.timeout
        buf = b""
        while time.monotonic() < deadline:
            buf += self.io.readline()
            if not buf.endswith(b"\n"):
                continue
            line = buf.decode("ascii", "replace").strip()
            buf = b""
            if line.startswith("EVT "):
                self.events.append(line)
            elif line.startswith("ERR "):
                raise ArmError(line)
            elif line == "OK" or line.startswith("OK "):
                return line
        self.close()
        raise TimeoutError(
            "Reply timed out. Check the arm and reconnect before sending more commands."
        )

    def status(self):
        fields = dict(x.split("=", 1) for x in self.command("STATUS").split()[1:])
        for key in ("j0", "j1"):
            fields[key] = float(fields[key])
        fields["homed"] = fields["homed"] == "1"
        fields["f"] = [int(x) for x in fields["f"].split(",")]
        return fields

    def wait_idle(self, timeout=45):
        end = time.monotonic() + timeout
        while time.monotonic() < end:
            state = self.status()
            if state["state"] in ("FAULT", "ESTOP", "BOOT"):
                raise ArmError(str(state))
            if state["homed"] and state["state"] == "IDLE":
                return state
            time.sleep(0.08)
        self.command("STOP")
        raise TimeoutError("Motion timed out")

    def home(self, wait=True):
        result = self.command("HOME")
        return self.wait_idle() if wait else result

    def move_joint(self, joint, angle):
        return self.command(f"J{joint} {angle}")

    def set_finger(self, index, pct):
        return self.command(f"F {index} {pct}")

    def gesture(self, name):
        return self.command(f"GESTURE {name}")
