"""The reference replies for the simulator's battery pack must still be what KingSong's battery program sends.

Run: .venv/bin/python -m unittest discover -s sim/tests -t .
Needs the battery program (firmware/bms) and its starting memory (analysis/bms/2.19/ram.bin).
"""
import json, unittest
from sim import pack_frames

NEEDED = [pack_frames.R / 'firmware/bms/KSS16+A_v219_id1049.bin', pack_frames.R / 'analysis/bms/2.19/ram.bin']


@unittest.skipUnless(all(p.exists() for p in NEEDED), 'needs the battery program')
class TestPackFrames(unittest.TestCase):
    def test_reference_is_what_the_battery_program_sends(self):
        """sim/engine/test/pack-frames.json equals the messages the battery program builds in the emulator now."""
        self.assertEqual(json.loads(pack_frames.OUT.read_text()), pack_frames.frames())

    def test_reference_covers_the_four_requests_and_every_fault(self):
        """There is a reply to each request the controller makes, and a status message for healthy and for each of 17 faults."""
        now = pack_frames.frames()
        self.assertEqual(sorted(now['requests']), ['42', '44', 'C1', 'C2'])
        self.assertEqual(len(now['status']), 18)
