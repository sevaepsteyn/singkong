"""What the S16 Pro controller program needs from its chip in order to start. Used by the boot probe.

Each entry of ANSWERS is a made-up hardware answer, with the reason it is needed. Addresses in the program are for 2.55.
"""
BASE = 0x8008000                                      # where the controller program sits in the chip


# Clock control: every clock source that is switched on reports "ready" at once (bits 0, 16, 24 -> bits 1, 17, 25)
def clocks_ready(probe, value): return value | (value & 0x01010001) << 1


# Clock choice: the chip runs from the clock that was chosen (bits 0-1 -> bits 2-3)
def clock_chosen(probe, value): return value & ~0xC | (value & 3) << 2


# Flash status: never busy and no errors. As plain memory it would keep the "clear the flags" value the program writes, which reads as busy
def flash_idle(probe, value): return 0


# Converter control: calibration and its reset (bits 2 and 3) are finished as soon as they are asked for
def calibrated(probe, value): return value & ~0xC


# Flash control: "start" (bit 6) with "erase page" (bit 1) blanks the 2,048-byte page named in the address register.
# Writing to flash needs no help here: flash is plain memory in the probe. A real chip can only turn 1 bits into 0
def flash_erase(probe, value):
    if value & 0x42 == 0x42: probe.u.mem_write(probe.word(0x40022014) & ~0x7FF, b'\xff' * 0x800)


# SPI status: always ready to send (bit 1) and always holding a received byte (bit 0). The byte itself reads as 0: no sensor is modelled
def spi_ready(probe, value): return value | 3


ANSWERS = {0x40021000: clocks_ready, 0x40021004: clock_chosen, 0x4002200C: flash_idle, 0x40012408: calibrated, 0x40012808: calibrated,
           0x40013008: spi_ready}
EFFECTS = {0x40022010: flash_erase}

# Values after reset, from the chip's manual (RM0008): every pin is a floating input (4), except the debug pins PA13-15 and PB3-4.
# With these the pin settings can be read from the log: a pin the program never sets up keeps its 4
START = {0x40010800: 0x44444444, 0x40010804: 0x88844444, 0x40010C00: 0x44484444, 0x40010C04: 0x44444444,
         0x40011000: 0x44444444, 0x40011004: 0x44444444, 0x40011400: 0x44444444, 0x40011404: 0x44444444}
