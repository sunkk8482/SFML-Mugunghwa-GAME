"""Generate original, CC0-style chiptune WAV assets using only Python's standard library."""
import math
import random
import struct
import wave
from pathlib import Path

OUT = Path(__file__).resolve().parents[1] / 'assets'
RATE = 22050


def write(name, samples):
    with wave.open(str(OUT / name), 'wb') as audio:
        audio.setparams((1, 2, RATE, 0, 'NONE', 'not compressed'))
        audio.writeframes(b''.join(struct.pack('<h', max(-32767, min(32767, int(x * 32767)))) for x in samples))


def melody(notes, duration, volume=0.25):
    result = []
    step = duration / len(notes)
    for i in range(int(duration * RATE)):
        t = i / RATE
        freq = notes[min(int(t / step), len(notes) - 1)]
        local = t % step
        envelope = min(1.0, local * 35, (step - local) * 15)
        result.append(volume * max(0, envelope) * (math.sin(2 * math.pi * freq * local) + 0.25 * math.sin(4 * math.pi * freq * local)) / 1.25)
    return result


OUT.mkdir(exist_ok=True)
notes = [392, 440, 494, 523, 494, 440, 392, 330]
for name, duration in [('sou.wav', 6.5), ('sou2.wav', 3.25), ('sou4.wav', 1.625), ('sou8.wav', 1.0)]:
    write(name, melody(notes, duration))
write('backmusic.wav', melody([262, 330, 392, 330, 294, 349, 440, 349], 8, 0.12))
write('degimusic.wav', melody([392, 494, 587, 494, 440, 523, 659, 523], 8, 0.12))
rng = random.Random(42)
write('GUNSHOT.wav', [(rng.random() * 2 - 1) * math.exp(-i / RATE * 18) * 0.4 for i in range(int(RATE * 0.35))])
