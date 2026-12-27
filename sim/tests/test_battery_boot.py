"""The reference recording of the battery program from power-on must still be what the program does in the boot probe.

Run: .venv/bin/python -m unittest sim.tests.test_battery_boot
Needs the battery programs (firmware/bms). About a minute.
"""
import json, unittest
from sim import battery_boot
from sim.battery import files


@unittest.skipUnless('2.19' in files() and 'boot' in files(), 'needs firmware/bms')
class TestBatteryBoot(unittest.TestCase):
    def test_reference_is_what_the_program_does(self):
        """sim/engine/test/battery-boot.json equals a new recording."""
        self.assertEqual(json.loads(battery_boot.OUT.read_text()), battery_boot.record())
