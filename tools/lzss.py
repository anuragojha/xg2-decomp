"""LZSS decoder for Extreme-G 2 blocks (Okumura-style variants)."""
import struct

def decode(buf, pos, out_size, n=4096, f=18, thresh=2, init=None, msb=False, lenfirst=False):
    init = (n - f) if init is None else init
    win = bytearray(n)
    r = init
    out = bytearray()
    flags = 0
    nbits = 0
    while len(out) < out_size:
        if nbits == 0:
            if pos >= len(buf): break
            flags = buf[pos]; pos += 1; nbits = 8
        if msb:
            bit = (flags >> 7) & 1; flags = (flags << 1) & 0xFF
        else:
            bit = flags & 1; flags >>= 1
        nbits -= 1
        if bit:
            if pos >= len(buf): break
            c = buf[pos]; pos += 1
            out.append(c); win[r] = c; r = (r + 1) % n
        else:
            if pos + 1 >= len(buf): break
            b1, b2 = buf[pos], buf[pos + 1]; pos += 2
            if lenfirst:
                length = (b1 >> 4) + thresh + 1
                off = ((b1 & 0xF) << 8) | b2
            else:
                off = b1 | ((b2 & 0xF0) << 4)
                length = (b2 & 0x0F) + thresh + 1
            for k in range(length):
                c = win[(off + k) % n]
                out.append(c); win[r] = c; r = (r + 1) % n
                if len(out) >= out_size: break
    return bytes(out), pos

def read_block(rom, off):
    assert rom[off:off+4] == b'LZSS'
    usize, csize = struct.unpack('>II', rom[off+4:off+12])
    return usize, csize
