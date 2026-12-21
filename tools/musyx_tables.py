"""Generate the MusyX synthesizer gain and compressor tables."""

import math
import sys
from pathlib import Path


def attenuation(index):
    # One step is half a decibel. Round the gain before converting to Q15.
    return int(32767 * round(10 ** (-index / 40), 6))


def scale_index(scale):
    if scale == 0:
        return 193
    # The inverse curve rounds to hundredths of a step before rounding up ties.
    return int(round(-40 * math.log10(scale / 1023), 2) + 0.5)


def compressor_gains():
    # Each row covers 160 samples. One unit of attenuation is 0.0025 dB.
    # The first eleven rows approach 4 dB from 0, 0.4, ..., 4 dB.
    # The next ten rows each release 0.4 dB from their starting level.
    for level in range(11):
        for sample in range(1, 161):
            steps = level * 160 + (10 - level) * sample
            yield int(32768 * 10 ** (-steps / 8000))
    for level in range(1, 11):
        for sample in range(1, 161):
            steps = level * 160 - sample
            yield int(32768 * 10 ** (-steps / 8000))


def table(declaration, values, width=16):
    items = list(map(str, values))
    rows = ["    " + ", ".join(items[i:i + width]) + "," for i in range(0, len(items), width)]
    return declaration + " = {\n" + "\n".join(rows) + "\n};\n"


def generate():
    # DLS volume saturates at index 127 and has one additional full-scale entry.
    volumes = (f"{min(i, 127) ** 2 / 127 ** 2:.6f}f" for i in range(129))
    return "\n".join([
        table("u16 dspAttenuationTab[194]", map(attenuation, range(194))),
        table("u8 dspScale2IndexTab[1024]", map(scale_index, range(1024))),
        table("float dspDLSVolTab[129]", volumes, 8),
        table("u16 dspCompressorTable[3360] ATTRIBUTE_ALIGN(32)", compressor_gains()),
    ])


if __name__ == "__main__":
    output = Path(sys.argv[1])
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(generate(), encoding="ascii")
