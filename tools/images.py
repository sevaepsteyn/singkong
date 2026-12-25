"""What disassemble.py, build_firmware.py and test_rebuild.py need to know about each file. Not run by itself."""
import pathlib

R = pathlib.Path(__file__).resolve().parent.parent


class Image:
    """One firmware file. Addresses were found by reading the code; the scripts stop if they do not add up."""
    # The first values are required; the ones set below are changed only where a file needs it
    def __init__(self, part, version, file, base, cpu, **more):
        self.part, self.version, self.base, self.cpu = part, version, base, cpu
        self.path, self.analysis = R / 'firmware' / part / file, R / 'analysis' / part / version
        self.source = R / 'rebuild' / part / version / f'{part}.s'
        self.vectors_end = base + 0x130             # end of the interrupt table
        self.header = None                          # (start, end) of a block that must stay at its address
        self.unreached = []                         # code that nothing jumps to directly
        self.unused_words = set()                   # numbers between functions that nothing refers to
        self.biased = {}                            # instruction -> table; it points before the table and indexes into it
        self.jump_sizes = {}                        # jump table instruction -> entries, where the size check is somewhere else
        self.encrypted = None                       # the file as KingSong publishes it, if that is different
        self.__dict__.update(more)


IMAGES = {i.part: i for i in (
    Image('display', '1.13', 'KS-S16DIS_v113_id41.bin', 0x8004000, 'cortex-m3', code_end=0x800aade, scatter=0x800acf4,
          limit=0x803D000,                          # the update flag
          header=(0x8004300, 0x8004320),
          # Copy routines named in the start-up table, exception stubs, unused library parts
          unreached=[0x800416c, 0x80041c8, 0x8004216, 0x8004222, 0x8004224, 0x80042f0, 0x80042f2, 0x80042f4, 0x8004764, 0x800a08c,
                     0x800a29c, 0x800a634, 0x800a740, 0x800a854, 0x800a858, 0x800a86a, 0x800a914],
          biased={0x800a0fc: 0x800a2c0, 0x800a44e: 0x800a554}),
    Image('controller', '2.55', 'KS-S16Pt_v255-decrypted.bin', 0x8008000, 'cortex-m3', code_end=0x801b9c8, scatter=0x801ee4c,
          limit=0x8040000, header=(0x8008300, 0x8008320),
          unreached=[0x800816c, 0x80081c8, 0x8008216, 0x8008222, 0x8008224, 0x80082f0, 0x80082f2, 0x80082f4, 0x8008638, 0x800f4de, 0x800f4e0,
                     0x801070a, 0x8011b16, 0x8011c3e, 0x8015794, 0x801595a, 0x80159a6, 0x80165e4, 0x801b7a4, 0x801b8f0, 0x801b8f4, 0x801b906],
          encrypted=R / 'firmware/controller/KS-S16Pt_v255.bin'),
    Image('bms', '2.19', 'KSS16+A_v219_id1049.bin', 0x8003000, 'cortex-m0plus', code_end=0x8011c6c, scatter=0x80122b0,
          limit=0x801C000, vectors_end=0x80030c8, unused_words={0x8004300},
          unreached=[0x80036aa, 0x800310c, *range(0x8003190, 0x800319a, 2), *range(0x800319c, 0x80031a2, 2), *range(0x80031a4, 0x80031ac, 2),
                     0x80031b0, 0x80031b2, 0x80031b6, 0x80031b8, 0x80031bc, 0x80031be, *range(0x80031c6, 0x80031d2, 2),
                     *range(0x80031d8, 0x80031e2, 2), 0x80034cc, 0x8003594, 0x8003596, 0x8003598, 0x800363e, 0x80036a8, 0x8005428, 0x8005c72,
                     0x8009a42, 0x800a77a, 0x800bc7e, 0x80106ea, 0x801090a, 0x8010ff4, 0x801182c, 0x8011b9c, 0x8011bee]),
)}
