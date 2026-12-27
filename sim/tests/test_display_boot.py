"""The reference recording of the display program from power-on must still be what the program does in the emulator.

Run: .venv/bin/python -m unittest sim.tests.test_display_boot
Needs the display program (firmware/display). The run takes about half a minute.
"""
import base64, json, unittest
from sim import display_boot

NEEDED = display_boot.boot_display.IMAGE


@unittest.skipUnless(NEEDED.exists(), 'needs the display program')
class TestDisplayBoot(unittest.TestCase):
    @classmethod
    def setUpClass(cls): cls.now, cls.kept = display_boot.record(), json.loads(display_boot.OUT.read_text())

    def test_reference_is_what_the_program_does(self):
        """sim/engine/test/display-boot.json equals a new recording."""
        self.assertEqual(self.kept, self.now)

    def test_supply_and_first_light(self):
        """The supply pin goes on once, 0.12 s after power-on, and off once after the last message; the first dot is lit at 0.74 s."""
        self.assertEqual((self.now['power'], self.now['first_light']), ([[0.12, True], [13.11, False]], 0.74))

    def test_pins_show_the_programs_own_screen(self):
        """In every pass the picture read from the pins is the program's own copy of the screen."""
        self.assertEqual((self.now['passes'], self.now['differ']), (1599, 0))
        for m in self.now['moments']: self.assertEqual((m['time'], m['rows']), (m['time'], m['own']))

    def test_pulses_show_the_programs_own_colours(self):
        """At each kept moment the colours read from the pulses are the program's own memory for the strips, and the pulses
        are only the two lengths and the zeros around them: 600 and 3 for the three strips together, 200 and 1 for the one."""
        for m in self.now['moments']:
            self.assertEqual((m['time'], m['strips']), (m['time'], m['colours']))
            for name, each in (('three', 3), ('one', 1)):
                p = base64.b64decode(m['pulses'][name])
                self.assertEqual((len(p), set(p[:200 * each]), set(p[-each:])), (2121 * each, {0}, {0}))
                self.assertLessEqual(set(p[200 * each:-each]), {22, 66})

    def test_the_moments_show_what_the_story_says(self):
        """The alarm moment has red strips (sent as green 0, red 138, blue 4), and a pass switches about 1,850 pins."""
        alarm = self.now['moments'][4]
        self.assertEqual((alarm['time'], alarm['strips'][0][:6]), (10.0, '008a04'))
        for m in self.now['moments']: self.assertEqual(len(base64.b64decode(m['pins'])), 1848)
