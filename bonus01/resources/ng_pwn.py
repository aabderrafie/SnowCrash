#!/usr/bin/env python3
"""bonus01: send the ng shm-channel magic (0x13370042 LE) and race for the flag."""
import mmap, os, time

fd = os.open("/dev/shm/ng_channel", os.O_RDWR)
m  = mmap.mmap(fd, 64)
m[0:8] = bytes.fromhex("4200371300000000")   # bytes 42 00 37 13 = 0x13370042 LE, byte1 masked
m.flush()

for _ in range(400):
    d = bytes(m[:64])
    if any(b for b in d[8:]):
        printable = bytes(b for b in d if 32 <= b < 127).decode(errors="replace")
        print(printable)
        break
    time.sleep(0.005)
else:
    print("no response (window missed?); re-run")
