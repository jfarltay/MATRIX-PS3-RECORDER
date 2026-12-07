#!/usr/bin/env python3
"""Generate the original MATRIX startup signature tone as 48 kHz mono WAV."""
import math, struct, wave
RATE = 48000
DURATION = 1.8
with wave.open("assets/audio/MATRIX_SIGNATURE.wav", "wb") as out:
    out.setnchannels(1)
    out.setsampwidth(2)
    out.setframerate(RATE)
    frames = bytearray()
    for i in range(int(RATE * DURATION)):
        t = i / RATE
        env = min(1.0, t * 30.0) * max(0.0, min(1.0, (DURATION - t) * 4.0))
        freq = 440.0 if t < 0.55 else (660.0 if t < 1.15 else 880.0)
        sample = (math.sin(2 * math.pi * freq * t) +
                  0.22 * math.sin(4 * math.pi * freq * t)) * 0.22 * env
        frames += struct.pack("<h", int(max(-1, min(1, sample)) * 32767))
    out.writeframes(frames)
