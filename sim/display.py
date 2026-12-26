"""KingSong's display program in the boot probe: what it needs from its chip, and from the wheel, in order to run.

Usage: .venv/bin/python -m sim.probe --part display [version, default 1.13] [steps, default 72,000,000]
No hardware access. The chip is taken to be of the controller's family (STM32F103 style), so the part names and the made-up
answers are the controller's (sim/controller.py). The display program needs three of them: the clocks report ready, the
chosen clock is in use, and the converter's calibration ends at once.

Beyond the boot probe, which serves only the tick and the task switch, this gives the program the interrupts it switches on:
  timers 2 and 6   an update every (divider + 1) x (top + 1) cycles while the timer runs
  transfer 4       a message from the controller every 20 ms (the STORY below, made up), put straight into the memory the
                   program named for it; the reply it had ready for that transfer is kept in `replies`
  transfers 2, 6   the light strips: a round is finished after one timer period for each set of compare values, and the
                   next round starts at once; the values of the latest round are kept in `pulses`
Simplified: no bytes move on the SPI wire, nothing arrives from the microphone (it reads 0), and an interrupt that is not
switched on when its moment comes is dropped. Time is the probe's: two cycles for every instruction, 64 million cycles a second
(the program sets the tick to 640,000 cycles, and the tick is 10 ms).
"""
import heapq, pathlib, re, struct, sys
from sim.probe import Probe, R
from sim.controller import ANSWERS as CHIP, EFFECTS as FLASH_EFFECTS, START

sys.path.insert(0, str(R / 'tools'))
from display_model import make_frame, status         # noqa: E402

BASE, HZ = 0x8004000, 64_000_000
ANSWERS = {a: CHIP[a] for a in (0x40021000, 0x40021004, 0x40012408, 0x4002200C)}
EFFECTS = dict(FLASH_EFFECTS)
TIMERS = {0x40000000: 28, 0x40001000: 54}             # timer 2 and timer 6: register address -> interrupt number
TRANSFERS, FLAGS, CLEAR = 0x40020008, 0x40020000, 0x40020004      # channel 1's registers; 20 bytes for each channel
MESSAGE, REPLY = 4, 5                                 # the channels that take the controller's message and send the reply
STRIPS = {2: (0x40012C00, 12), 6: (0x40000400, 16)}   # channel -> the timer that asks for it, and the channel's interrupt
MESSAGE_EVERY = HZ // 50


# What the controller says, by the time in seconds: one made-up message of each kind the display program knows.
# The last one asks for update mode, after which the program restarts the chip (the probe only notes the request)
def STORY(t):
    o = dict(battery=(86, 84), options=0)
    if t < .2: return None
    if t < .3: return status(screen=0, **o)
    if t < .32: return status(screen=1, **o)
    if t < .8: return status(screen=3, **o)
    if t < 1.2: m = status(screen=3, speed=25, **o); m[7] = 0x80 | 12; return m       # a voice message, and the unknown pin PA2
    if t < 1.5: return status(screen=3, speed=45, icons=0x10, **o)                    # at the third alarm speed
    if t < 1.52: return [9, 0, 1, 3, 1]                                               # light settings: preview an effect
    if t < 1.54: return [0x23]                                                        # version query
    if t < 1.56: return [0x5C, 0x46, 0x4D, 1, 2, 1]                                   # Find My: pulses on PA7
    if t < 1.58: return [0x5C, 0x46, 0x4D, 2]                                         # Find My: PA8 low
    if t < 1.8: return status(screen=3, battery=(86, 84), options=2)                  # music spectrum on
    if t < 1.9: return status(screen=9, **o)                                          # switching off
    if t < 1.92: return [0xB0]                                                        # enter update mode
    return None


class DisplayProbe(Probe):
    """The boot probe with the display's timers, transfers and messages. story(seconds) gives a message's data bytes or None."""
    def __init__(self, image, story=STORY):
        effects = dict(EFFECTS); effects[CLEAR] = self.clear
        for timer in TIMERS: effects[timer] = lambda p, v, timer=timer: self.timer_set(timer)
        for channel in STRIPS: effects[TRANSFERS + 20 * (channel - 1)] = lambda p, v, channel=channel: self.strip_set(channel)
        super().__init__(image, BASE, ANSWERS, effects, START)
        self.story, self.waiting, self.added, self.running, self.sending = story, [], 0, set(), set()
        self.pulses, self.rounds, self.replies, self.messages, self.dropped = {}, {}, [], 0, 0
        self.after(MESSAGE_EVERY, self.message)

    # Run this when the probe's clock has gone on by so many cycles
    def after(self, cycles, run): self.added += 1; heapq.heappush(self.waiting, (self.cycles() + cycles, self.added, run))

    # Ask for a chip interrupt, if the program has switched it on
    def ask(self, irq):
        if irq in self.enabled: self.pending.add(16 + irq)
        else: self.dropped += 1

    # Cycles in one period of a timer
    def period(self, timer): return ((self.word(timer + 0x28) & 0xFFFF) + 1) * ((self.word(timer + 0x2C) & 0xFFFF) + 1)

    # The program wrote a timer's control register: if that started it, plan its first update
    def timer_set(self, timer):
        if self.word(timer) & 1 and timer not in self.running: self.running.add(timer); self.after(self.period(timer), lambda: self.update(timer))

    # A timer's update: set its flag, ask for its interrupt if chosen, and plan the next one
    def update(self, timer):
        if not self.word(timer) & 1: self.running.discard(timer); return
        self.put(timer + 0x10, self.word(timer + 0x10) | 1)
        if self.word(timer + 0x0C) & 1: self.ask(TIMERS[timer])
        self.after(self.period(timer), lambda: self.update(timer))

    # The four registers of a transfer channel: control, count, register address, memory address
    def channel(self, n): return [self.word(TRANSFERS + 20 * (n - 1) + 4 * k) for k in range(4)]

    # A channel has moved all its values: set its "half" and "finished" flags and ask for its interrupt if chosen.
    # A channel that goes round (bit 5 of its control register) keeps its count and starts again; another stops at 0
    def finished(self, n, irq):
        control = self.word(TRANSFERS + 20 * (n - 1))
        if not control & 0x20: self.put(TRANSFERS + 20 * (n - 1) + 4, 0)
        self.put(FLAGS, self.word(FLAGS) | 7 << 4 * (n - 1))
        if control & 2: self.ask(irq)

    # The program clears transfer flags by writing 1s; a channel's lowest flag stands for all four
    def clear(self, probe, value):
        for n in range(7):
            if value >> 4 * n & 1: value |= 0xF << 4 * n
        self.put(FLAGS, self.word(FLAGS) & ~value)

    # The program wrote a strip channel's control register: when that switches the channel on, start sending
    def strip_set(self, n):
        if not self.word(TRANSFERS + 20 * (n - 1)) & 1: self.sending.discard(n)
        elif n not in self.sending: self.sending.add(n); self.strip_send(n)

    # Keep the compare values the channel is about to send, and plan the end of the round. The timer asks for one set of
    # values in each of its periods (three values a set on timer 1). The program lets the channel go round for ever
    def strip_send(self, n):
        control, count, _, memory = self.channel(n); timer, irq = STRIPS[n]
        if n not in self.sending or not count: self.sending.discard(n); return
        self.pulses[n] = bytes(self.u.mem_read(memory, count)); self.rounds[n] = self.rounds.get(n, 0) + 1
        sets = -(-count // ((self.word(timer + 0x48) >> 8 & 31) + 1))
        self.after(sets * self.period(timer), lambda: self.strip_round(n))

    # A round of a strip channel has ended
    def strip_round(self, n):
        if n not in self.sending: return
        self.finished(n, STRIPS[n][1])
        if self.word(TRANSFERS + 20 * (n - 1)) & 0x20: self.strip_send(n)
        else: self.sending.discard(n)

    # Every 20 ms the controller clocks 21 bytes each way: its message arrives, and the display's reply has gone
    def message(self):
        self.after(MESSAGE_EVERY, self.message)
        data = self.story(self.cycles() / HZ)
        control, count, _, memory = self.channel(MESSAGE)
        if data is None or not control & 1 or not count: return
        reply = self.channel(REPLY)
        if reply[0] & 1: self.replies.append(bytes(self.u.mem_read(reply[3], reply[1]))); self.finished(REPLY, 15)
        self.fill(memory, make_frame(data).ljust(count, b'\0')[:count]); self.messages += 1
        self.finished(MESSAGE, 14)

    # Before each block of code: do what has come due outside the program
    def block(self, u, address, size, _):
        while self.waiting and self.waiting[0][0] <= self.cycles(): heapq.heappop(self.waiting)[2]()
        super().block(u, address, size, _)


# The display files as {version: path}: 1.04 to 1.13, and the "db" copy of 1.08 as 1.08-db
def files():
    out = {}
    for f in sorted((R / 'firmware/display').glob('KS-S16DIS*_v*_id*.bin')):
        v = re.search(r'_v(\d)(\d\d)_', f.name); out[f'{v[1]}.{v[2]}' + ('-db' if 'DISdb' in f.name else '')] = f
    return out


# The display file of one version, such as 1.13
def display_image(version):
    found = files()
    if version not in found: raise SystemExit(f'no display file for {version}; there are: {", ".join(found) or "none"}')
    return found[version].read_bytes()
