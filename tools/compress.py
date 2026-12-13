#!/usr/bin/env python3
"""Encoders for the game's two code/asset formats, written to reproduce the original streams.

lzss_encode(data)  -> bytes   Okumura LZSS (N=4096, F=18, THRESHOLD=2, LSB-first flags, zero window)
lhuf_encode(data)  -> bytes   Yoshizaki LZHUF (N=4096, F=60, adaptive Huffman, zero window)

Both follow the classic reference encoders (binary-tree match finder, same tie-breaking),
so a faithful port reproduces the original compressed bytes.  Self-test:
    py tools/compress.py      # re-encodes the 4 code blocks and compares with baserom.us.z64
"""
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lhuf  # noqa: E402

N = 4096


class _Tree:
    """Okumura binary search tree over the ring buffer (shared by LZSS and LZHUF)."""

    def __init__(self, f, lzhuf):
        self.F = f
        self.lzhuf = lzhuf
        self.NIL = N
        self.text = bytearray(N + f - 1)
        self.lson = [N] * (N + 1)
        self.rson = [N] * (N + 257)
        self.dad = [N] * (N + 1)
        self.match_length = 0
        self.match_position = 0

    def insert(self, r):
        F, NIL, text = self.F, self.NIL, self.text
        lson, rson, dad = self.lson, self.rson, self.dad
        cmp = 1
        p = N + 1 + text[r]
        rson[r] = lson[r] = NIL
        self.match_length = 0
        while True:
            if cmp >= 0:
                if rson[p] != NIL:
                    p = rson[p]
                else:
                    rson[p] = r
                    dad[r] = p
                    return
            else:
                if lson[p] != NIL:
                    p = lson[p]
                else:
                    lson[p] = r
                    dad[r] = p
                    return
            i = 1
            while i < F:
                cmp = text[r + i] - text[p + i]
                if cmp != 0:
                    break
                i += 1
            if self.lzhuf:
                if i > 2:
                    if i > self.match_length:
                        self.match_position = ((r - p) & (N - 1)) - 1
                        self.match_length = i
                        if i >= F:
                            break
                    if i == self.match_length:
                        c = ((r - p) & (N - 1)) - 1
                        if c < self.match_position:
                            self.match_position = c
            else:
                if i > self.match_length:
                    self.match_position = p
                    self.match_length = i
                    if i >= F:
                        break
        dad[r] = dad[p]
        lson[r] = lson[p]
        rson[r] = rson[p]
        dad[lson[p]] = r
        dad[rson[p]] = r
        if rson[dad[p]] == p:
            rson[dad[p]] = r
        else:
            lson[dad[p]] = r
        dad[p] = NIL

    def delete(self, p):
        NIL = self.NIL
        lson, rson, dad = self.lson, self.rson, self.dad
        if dad[p] == NIL:
            return
        if rson[p] == NIL:
            q = lson[p]
        elif lson[p] == NIL:
            q = rson[p]
        else:
            q = lson[p]
            if rson[q] != NIL:
                while True:
                    q = rson[q]
                    if rson[q] == NIL:
                        break
                rson[dad[q]] = lson[q]
                dad[lson[q]] = dad[q]
                lson[q] = lson[p]
                dad[lson[p]] = q
            rson[q] = rson[p]
            dad[rson[p]] = q
        dad[q] = dad[p]
        if rson[dad[p]] == p:
            rson[dad[p]] = q
        else:
            lson[dad[p]] = q
        dad[p] = NIL


def _drive(data, f, lzhuf, emit_literal, emit_match):
    """The shared Okumura encode loop.  Calls emit_literal(c) / emit_match(length, position)."""
    t = _Tree(f, lzhuf)
    text = t.text
    src = 0
    s = 0
    r = N - f
    ln = 0
    while ln < f and src < len(data):
        text[r + ln] = data[src]
        src += 1
        ln += 1
    for i in range(1, f + 1):
        t.insert(r - i)
    t.insert(r)
    while ln > 0:
        if t.match_length > ln:
            t.match_length = ln
        if t.match_length <= 2:
            t.match_length = 1
            emit_literal(text[r])
        else:
            emit_match(t.match_length, t.match_position)
        last = t.match_length
        i = 0
        while i < last and src < len(data):
            c = data[src]
            src += 1
            t.delete(s)
            text[s] = c
            if s < f - 1:
                text[s + N] = c
            s = (s + 1) & (N - 1)
            r = (r + 1) & (N - 1)
            t.insert(r)
            i += 1
        while i < last:
            i += 1
            t.delete(s)
            s = (s + 1) & (N - 1)
            r = (r + 1) & (N - 1)
            ln -= 1
            if ln:
                t.insert(r)


def lzss_encode(data):
    out = bytearray()
    code = bytearray([0])
    mask = [1]

    def flush_bit():
        mask[0] <<= 1
        if mask[0] == 0x100:
            out.extend(code)
            code[:] = b"\x00"
            mask[0] = 1

    def lit(c):
        code[0] |= mask[0]
        code.append(c)
        flush_bit()

    def match(length, pos):
        code.append(pos & 0xFF)
        code.append(((pos >> 4) & 0xF0) | (length - 3))
        flush_bit()

    _drive(data, 18, False, lit, match)
    if len(code) > 1:
        out.extend(code)
    return bytes(out)


def lhuf_encode(data):
    huff = lhuf._Huff()
    bits = []

    def put(nbits, value):  # value holds the code in its top nbits of 16
        for k in range(nbits):
            bits.append((value >> (15 - k)) & 1)

    def enc_char(c):
        i = 0
        j = 0
        k = huff.prnt[c + lhuf.T]
        while True:
            i >>= 1
            if k & 1:
                i += 0x8000
            j += 1
            k = huff.prnt[k]
            if k == lhuf.R:
                break
        put(j, i)
        huff.update(c)

    def lit(c):
        enc_char(c)

    def match(length, pos):
        enc_char(255 - 2 + length)
        i = pos >> 6
        put(lhuf.P_LEN[i], lhuf.P_CODE[i] << 8)
        put(6, (pos & 0x3F) << 10)

    _drive(data, 60, True, lit, match)
    while len(bits) % 8:
        bits.append(0)
    out = bytearray(len(bits) // 8)
    for n in range(len(out)):
        v = 0
        for b in bits[n * 8:n * 8 + 8]:
            v = (v << 1) | b
        out[n] = v
    return bytes(out)


BLOCKS = [("code_main", 0x162C, b"LZSS"), ("overlay_0", 0x2CBB4, b"LHUF"),
          ("overlay_1", 0x3D994, b"LHUF"), ("overlay_2", 0x54C24, b"LHUF")]


def main():
    rom = open(os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "baserom.us.z64"), "rb").read()
    names = sys.argv[1:] or [b[0] for b in BLOCKS]
    for name, off, magic in BLOCKS:
        if name not in names:
            continue
        m, usize, csize = struct.unpack(">4sII", rom[off:off + 12])
        assert m == magic
        data = open(f"extracted/{name}.bin", "rb").read()
        enc = lzss_encode(data) if magic == b"LZSS" else lhuf_encode(data)
        orig = rom[off + 12:off + 12 + csize]
        same = enc == orig
        first = next((i for i in range(min(len(enc), len(orig))) if enc[i] != orig[i]), None)
        print(f"{name}: ours {len(enc)} B, original {csize} B -> {'IDENTICAL' if same else f'differs at byte {first}'}", flush=True)


if __name__ == "__main__":
    main()
