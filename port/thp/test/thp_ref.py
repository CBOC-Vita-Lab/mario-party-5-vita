#!/usr/bin/env python3
"""Compare this port's THP decoder (mp5_thp_test --raw / --wav) with ffmpeg's, frame by frame, for every .thp given.
usage: thp_ref.py <mp5_thp_test command (may hold a runner such as "qemu-arm ./thp_test_arm")> <work dir> file.thp..."""
import os
import shlex
import subprocess
import sys
import wave

import numpy as np


def main():
    cmd, work, files = shlex.split(sys.argv[1]), sys.argv[2], sys.argv[3:]
    os.makedirs(work, exist_ok=True)
    bad, total, worst_max, worst_mean = [], 0, 0, 0.0
    for f in files:
        base = os.path.basename(f)
        raw, wav = os.path.join(work, "ours.fifo"), os.path.join(work, base + ".wav")
        if os.path.exists(raw):
            os.unlink(raw)
        os.mkfifo(raw)
        ref = subprocess.Popen(["ffmpeg", "-v", "error", "-nostdin", "-i", f, "-map", "0:v", "-f", "rawvideo", "-pix_fmt", "yuvj420p", "-"],
                               stdout=subprocess.PIPE)
        ours = subprocess.Popen(cmd + ["--raw", raw, "--wav", work, f], stdout=subprocess.PIPE, text=True)
        with open(f, "rb") as t:
            hdr = t.read(48)
            t.seek(int.from_bytes(hdr[32:36], "big") + 20)
            info = t.read(8)
        w, h, n = int.from_bytes(info[:4], "big"), int.from_bytes(info[4:], "big"), int.from_bytes(hdr[20:24], "big")
        size = w * h * 3 // 2
        frames, fmax, fmean = 0, 0, 0.0
        with open(raw, "rb") as o:
            while True:
                a, b = o.read(size), ref.stdout.read(size)
                if len(a) < size or len(b) < size:
                    break
                d = np.abs(np.frombuffer(a, np.uint8).astype(np.int16) - np.frombuffer(b, np.uint8))
                fmax, fmean = max(fmax, int(d.max())), max(fmean, float(d.mean()))
                frames += 1
        out = ours.communicate()[0]
        ref.stdout.read()
        ref.wait()
        os.unlink(raw)
        ra = subprocess.run(["ffmpeg", "-v", "error", "-nostdin", "-i", f, "-map", "0:a", "-f", "s16le", "-"], capture_output=True).stdout
        with wave.open(wav) as wv:
            oa = wv.readframes(wv.getnframes())
        os.unlink(wav)
        audio = "same" if oa == ra else "DIFFERS (%d vs %d bytes)" % (len(oa), len(ra))
        print("%-16s %dx%d %d/%d frames, worst pixel %d, worst frame mean %.3f, audio %s" % (base, w, h, frames, n, fmax, fmean, audio), flush=True)
        total += frames
        worst_max, worst_mean = max(worst_max, fmax), max(worst_mean, fmean)
        if ours.returncode or frames != n or "ERRORS" in out or audio != "same":
            bad.append(base)
            print(out)
    print("files %d, frames %d, worst pixel difference %d, worst frame mean %.3f, files with errors: %s" % (len(files), total, worst_max, worst_mean, bad or "none"))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
