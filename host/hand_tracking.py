"""Estimate curl from landmark angles. Keep thumb opposition at zero."""

import argparse, time, math
from arm import Arm


def curl(points, a, b, c):
    u = [getattr(points[a], k) - getattr(points[b], k) for k in "xyz"]
    v = [getattr(points[c], k) - getattr(points[b], k) for k in "xyz"]
    cosine = sum(x * y for x, y in zip(u, v)) / max(
        1e-9, math.hypot(*u) * math.hypot(*v)
    )
    angle = math.degrees(math.acos(max(-1, min(1, cosine))))
    return round(max(0, min(100, (170 - angle) * 100 / 90)))


def main():
    import cv2
    import mediapipe as mp

    p = argparse.ArgumentParser()
    p.add_argument("--port")
    a = p.parse_args()
    with Arm(a.port) as arm, mp.solutions.hands.Hands(max_num_hands=1) as tracker:
        if input("Confirm clear workspace. Type HOME to start tracking: ") != "HOME":
            return
        arm.home()
        camera = cv2.VideoCapture(0)
        last = 0
        tracking = False
        try:
            while camera.isOpened():
                ok, frame = camera.read()
                if not ok:
                    break
                result = tracker.process(cv2.cvtColor(frame, cv2.COLOR_BGR2RGB))
                now = time.monotonic()
                if result.multi_hand_landmarks and now - last >= 1 / 18:
                    hand = result.multi_hand_landmarks[0].landmark
                    values = [curl(hand, i, i + 1, i + 2) for i in (2, 5, 9, 13, 17)]
                    arm.command("HAND " + " ".join(map(str, values)) + " 0")
                    last = now
                    tracking = True
                elif not result.multi_hand_landmarks and tracking:
                    arm.command("STOP")
                    tracking = False
                cv2.imshow("Hand input | Esc to stop", frame)
                if cv2.waitKey(1) == 27:
                    break
        finally:
            camera.release()
            cv2.destroyAllWindows()
            arm.command("STOP")


if __name__ == "__main__":
    main()
