#!/usr/bin/env python3
# Reads what the recorder left on a card image, owing nothing to FatFs or rec.c: test 12's FAT reader, taught to walk
# one folder, and a Standard MIDI File parser written from the file format's specification.
#   midi.py IMG list            the names in MIDI/
#   midi.py IMG dump NAME       the file's header, tempo and every track's events, one a line
import os
import struct
import sys

here = os.path.dirname(os.path.abspath(__file__))
src = open(os.path.join(here, "..", "test12", "fat.py")).read()
fat_ns = {"__name__": "fat"}
exec(src.replace("\nmain()\n", "\n"), fat_ns)
Fat = fat_ns["Fat"]


def entries(fat, secs):
    for s in secs:
        b = fat.rd(s, 1)
        for o in range(0, 512, 32):
            e = b[o:o + 32]
            if e[0] == 0:
                return
            if e[0] != 0xE5 and e[11] & 0x0F != 0x0F and not e[11] & 0x08 and e[0] != 0x2E:
                name = e[0:8].decode().rstrip() + ("." + e[8:11].decode().rstrip() if e[8:11].strip() else "")
                first = struct.unpack_from("<H", e, 26)[0] | (struct.unpack_from("<H", e, 20)[0] << 16 if fat.bits == 32 else 0)
                yield name, e[11], first, struct.unpack_from("<I", e, 28)[0]


def folder(fat):
    for name, attr, first, _ in entries(fat, fat.root_secs()):
        if name == "MIDI" and attr & 0x10:
            secs = []
            for c in fat.chain(first):
                secs += range(fat.clus_sec(c), fat.clus_sec(c) + fat.spc)
            return {n: (f, size) for n, a, f, size in entries(fat, secs)}
    return {}


def vlq(d, i):
    v = 0
    for k in range(4):
        v = v << 7 | d[i] & 0x7F
        i += 1
        if not d[i - 1] & 0x80:
            return v, i
    raise ValueError("a delta time over four bytes")


def parse(d):
    assert d[:4] == b"MThd" and struct.unpack_from(">I", d, 4)[0] == 6, "no MThd"
    fmt, ntrk, div = struct.unpack_from(">HHH", d, 8)
    print(f"format {fmt} tracks {ntrk} division {div}")
    i = 14
    for t in range(ntrk):
        assert d[i:i + 4] == b"MTrk", "no MTrk where the last one's length ends"
        n = struct.unpack_from(">I", d, i + 4)[0]
        i, end, at, done, on = i + 8, i + 8 + n, 0, False, set()
        assert end <= len(d), "a track longer than the file"
        while i < end:
            assert not done, "events after End of Track"
            dt, i = vlq(d, i)
            at += dt
            st = d[i]
            i += 1
            assert st & 0x80, "running status or a data byte where a status should be"
            if st == 0xFF:
                kind, ln = d[i], d[i + 1]
                body = d[i + 2:i + 2 + ln]
                i += 2 + ln
                if kind == 0x2F:
                    done = True
                    print(f"{t} {at} end")
                elif kind == 0x51:
                    print(f"{t} {at} tempo {int.from_bytes(body, 'big')}")
                elif kind == 3:
                    print(f"{t} {at} name {body.decode()}")
                else:
                    raise ValueError("an unexpected meta event")
            else:
                assert st < 0xF0, "a system message in a track"
                size = 1 if st & 0xF0 in (0xC0, 0xD0) else 2
                a = d[i:i + size]
                i += size
                assert all(x < 0x80 for x in a), "a data byte over 127"
                if st & 0xF0 == 0x90 and a[1]:
                    assert (st & 15, a[0]) not in on, "a note on twice"
                    on.add((st & 15, a[0]))
                elif st & 0xF0 in (0x80, 0x90):
                    assert (st & 15, a[0]) in on, "a note off with no note on"
                    on.remove((st & 15, a[0]))
                print(f"{t} {at} {st:02x} " + " ".join(str(x) for x in a))
        assert done and i == end, "a track without its End of Track, or a wrong length"
        assert not on, "notes left on at the track's end"
    assert i == len(d), "bytes after the last track"


fat = Fat(sys.argv[1])
files = folder(fat)
if sys.argv[2] == "list":
    print(" ".join(sorted(files)))
else:
    if sys.argv[3] not in files:
        sys.exit("not there")
    first, size = files[sys.argv[3]]
    d = b"".join(fat.rd(fat.clus_sec(c), fat.spc) for c in fat.chain(first)) if size else b""
    assert len(d) >= size, "the file's chain is shorter than its size"
    parse(d[:size])
