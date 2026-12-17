import unittest
from pathlib import Path
from unittest.mock import Mock
from arm import Arm, ArmError
from sequence import load
from hand_tracking import curl


class ProtocolTests(unittest.TestCase):
    def setUp(self):
        self.arm = Arm()
        self.arm.io = Mock()

    def test_event_and_fragmented_status(self):
        self.arm.io.readline.side_effect = [
            b"EVT state=MOVING\n",
            b"OK state=IDLE j0=2.0 ",
            b"j1=3 f=1,2,3,4,5,6,0 mode=SERIAL homed=1\n",
        ]
        result = self.arm.status()
        self.assertTrue(result["homed"])
        self.assertEqual(result["f"][4], 5)
        self.assertEqual(self.arm.events.pop(), "EVT state=MOVING")

    def test_error(self):
        self.arm.io.readline.return_value = b"ERR NOT_HOMED command rejected\n"
        with self.assertRaisesRegex(ArmError, "NOT_HOMED"):
            self.arm.move_joint(0, 30)
        self.arm.io.write.assert_called_once_with(b"J0 30\n")

    def test_single_command(self):
        with self.assertRaises(ValueError):
            self.arm.command("HOME\nJ0 60")
        self.arm.io.write.assert_not_called()

    def test_sequence(self):
        steps = load(Path(__file__).parent / "examples/demo_sequence.json")
        self.assertEqual(steps[0]["cmd"], "HOME")
        self.assertEqual(steps[-1]["cmd"], "GESTURE OPEN")

    def test_curl(self):
        pts = [Mock(x=x, y=0, z=0) for x in (0, 1, 2)]
        self.assertEqual(curl(pts, 0, 1, 2), 0)
