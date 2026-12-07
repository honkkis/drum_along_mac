"""Write a deterministic 48 kHz chord progression for the VST3 smoke test."""

import math
import struct
import sys
import wave


def write_fixture(path):
    rate = 48000
    eighth_note = rate // 4
    chords = ((48, 55, 60, 64), (45, 52, 57, 60), (41, 48, 53, 57), (43, 50, 55, 59))
    with wave.open(path, "wb") as audio:
        audio.setparams((1, 2, rate, 0, "NONE", "not compressed"))
        for chord in chords * 6:
            frequencies = [440 * 2 ** ((note - 69) / 12) for note in chord]
            for step, level in enumerate((1.0, 0.36, 0.72, 0.36, 0.85, 0.36, 0.72, 0.36)):
                notes = frequencies if step % 2 == 0 else frequencies[1:]
                samples = []
                for sample in range(eighth_note):
                    t = sample / rate
                    envelope = min(t / 0.004, 1.0, (eighth_note - sample) / 120) * math.exp(-17 * t)
                    tone = 0.0
                    for frequency in notes:
                        angle = math.tau * frequency * t
                        tone += math.sin(angle) + 0.35 * math.sin(2 * angle) + 0.15 * math.sin(3 * angle)
                    samples.append(round(5200 * level * envelope * tone))
                audio.writeframes(struct.pack(f"<{eighth_note}h", *samples))


if __name__ == "__main__":
    write_fixture(sys.argv[1])
