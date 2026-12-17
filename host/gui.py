"""Send sliders on release to avoid saturating the serial link."""

import argparse
import tkinter as tk
from tkinter import ttk
from arm import Arm, ArmError, GESTURES


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--port")
    p.add_argument("--wrist", action="store_true")
    args = p.parse_args()
    with Arm(args.port) as arm:
        root = tk.Tk()
        root.title("Bionic arm • bench control")
        status = tk.StringVar()
        error = tk.StringVar()

        def send(line):
            try:
                arm.command(line)
                error.set("")
            except (ArmError, OSError, ValueError) as exc:
                error.set(str(exc))

        def poll():
            try:
                status.set(arm.command("STATUS"))
            except (ArmError, OSError, ValueError) as exc:
                error.set(str(exc))
                return
            root.after(400, poll)

        def close():
            send("STOP")
            root.destroy()

        root.protocol("WM_DELETE_WINDOW", close)
        for i, action in enumerate(["HOME", "STOP", "CLEAR", "MODE SERIAL"]):
            ttk.Button(root, text=action, command=lambda a=action: send(a)).grid(
                row=0, column=i, sticky="ew"
            )
        labels = [
            "Base",
            "Elbow",
            "Thumb",
            "Index",
            "Middle",
            "Ring",
            "Pinky",
            "Thumb swing",
        ] + (["Wrist"] if args.wrist else [])
        for i, label in enumerate(labels):
            lo, hi = [(-170, 170), (0, 135)][i] if i < 2 else (0, 100)
            cmd = f"J{i}" if i < 2 else f"F {i-2}"
            ttk.Label(root, text=label).grid(row=i + 1, column=0, sticky="w")
            scale = tk.Scale(root, from_=lo, to=hi, orient="horizontal", length=360)
            scale.set(0)
            scale.grid(row=i + 1, column=1, columnspan=3)
            scale.bind(
                "<ButtonRelease-1>", lambda e, c=cmd: send(f"{c} {e.widget.get()}")
            )
        for i, g in enumerate(GESTURES):
            ttk.Button(root, text=g, command=lambda x=g: send("GESTURE " + x)).grid(
                row=11 + i // 4, column=i % 4, sticky="ew"
            )
        ttk.Label(root, textvariable=status).grid(row=13, columnspan=4)
        ttk.Label(root, textvariable=error, foreground="firebrick").grid(
            row=14, columnspan=4
        )
        root.bind("<Escape>", lambda e: send("STOP"))
        poll()
        root.mainloop()


if __name__ == "__main__":
    main()
