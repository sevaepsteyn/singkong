"""The reference replies for the simulator's display must still be what KingSong's display program queues.

Run: .venv/bin/python -m unittest discover -s sim/tests -t .
Needs the display program (firmware/display) and its starting memory (analysis/display/1.13/ram.bin).
"""
import json, unittest
from sim import display_frames

NEEDED = [display_frames.display_model.IMAGE, display_frames.display_model.RAM]


@unittest.skipUnless(all(p.exists() for p in NEEDED), 'needs the display program')
class TestDisplayFrames(unittest.TestCase):
    def test_reference_is_what_the_display_program_queues(self):
        """sim/engine/test/display-frames.json equals the replies the display program queues in the emulator now."""
        self.assertEqual(json.loads(display_frames.OUT.read_text()), display_frames.frames())

    def test_every_reply_has_the_start_mark_and_a_right_sum(self):
        """Each reply is a zero, A5 55, ten bytes and their sum with the low byte first."""
        for kind, (_, reply) in display_frames.frames().items():
            b = bytes.fromhex(reply)
            self.assertEqual((kind, b[:3], b[13] | b[14] << 8), (kind, b'\x00\xa5\x55', sum(b[3:13])))
