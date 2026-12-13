"""LZHUF (adaptive Huffman + LZSS, Yoshizaki) decoder for 'LHUF' blocks."""

N = 4096
F = 60
THRESHOLD = 2
N_CHAR = 256 - THRESHOLD + F
T = N_CHAR * 2 - 1
R = T - 1
MAX_FREQ = 0x8000

P_LEN = [3, 4, 4, 4, 5, 5, 5, 5, 5, 5, 5, 5, 6, 6, 6, 6,
         6, 6, 6, 6, 6, 6, 6, 6] + [7] * 24 + [8] * 16
P_CODE = [0x00, 0x20, 0x30, 0x40, 0x50, 0x58, 0x60, 0x68,
          0x70, 0x78, 0x80, 0x88, 0x90, 0x94, 0x98, 0x9C,
          0xA0, 0xA4, 0xA8, 0xAC, 0xB0, 0xB4, 0xB8, 0xBC,
          0xC0, 0xC2, 0xC4, 0xC6, 0xC8, 0xCA, 0xCC, 0xCE,
          0xD0, 0xD2, 0xD4, 0xD6, 0xD8, 0xDA, 0xDC, 0xDE,
          0xE0, 0xE2, 0xE4, 0xE6, 0xE8, 0xEA, 0xEC, 0xEE,
          0xF0, 0xF1, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0xF7,
          0xF8, 0xF9, 0xFA, 0xFB, 0xFC, 0xFD, 0xFE, 0xFF]


def _tables():
    d_code = [None] * 256
    d_len = [0] * 256
    for s in range(64):
        span = 1 << (8 - P_LEN[s])
        for i in range(P_CODE[s], P_CODE[s] + span):
            assert d_code[i] is None, "overlapping prefix codes"
            d_code[i] = s
            d_len[i] = P_LEN[s]
    assert None not in d_code, "incomplete prefix codes"
    return d_code, d_len


D_CODE, D_LEN = _tables()


class _Huff:
    def __init__(self):
        self.freq = [0] * (T + 1)
        self.prnt = [0] * (T + N_CHAR)
        self.son = [0] * T
        for i in range(N_CHAR):
            self.freq[i] = 1
            self.son[i] = i + T
            self.prnt[i + T] = i
        i, j = 0, N_CHAR
        while j <= R:
            self.freq[j] = self.freq[i] + self.freq[i + 1]
            self.son[j] = i
            self.prnt[i] = self.prnt[i + 1] = j
            i += 2
            j += 1
        self.freq[T] = 0xFFFF
        self.prnt[R] = 0

    def reconst(self):
        freq, son, prnt = self.freq, self.son, self.prnt
        j = 0
        for i in range(T):
            if son[i] >= T:
                freq[j] = (freq[i] + 1) // 2
                son[j] = son[i]
                j += 1
        i = 0
        j = N_CHAR
        while j < T:
            k = i + 1
            f = freq[j] = freq[i] + freq[k]
            k = j - 1
            while f < freq[k]:
                k -= 1
            k += 1
            l = j - k
            freq[k + 1:k + 1 + l] = freq[k:k + l]
            freq[k] = f
            son[k + 1:k + 1 + l] = son[k:k + l]
            son[k] = i
            i += 2
            j += 1
        for i in range(T):
            k = son[i]
            if k >= T:
                prnt[k] = i
            else:
                prnt[k] = prnt[k + 1] = i

    def update(self, c):
        freq, son, prnt = self.freq, self.son, self.prnt
        if freq[R] == MAX_FREQ:
            self.reconst()
        c = prnt[c + T]
        while True:
            freq[c] += 1
            k = freq[c]
            l = c + 1
            if k > freq[l]:
                l += 1
                while k > freq[l]:
                    l += 1
                l -= 1
                freq[c] = freq[l]
                freq[l] = k
                i = son[c]
                prnt[i] = l
                if i < T:
                    prnt[i + 1] = l
                j = son[l]
                son[l] = i
                prnt[j] = c
                if j < T:
                    prnt[j + 1] = c
                son[c] = j
                c = l
            c = prnt[c]
            if c == 0:
                break


def decode(buf, pos, out_size, init_fill=0x00):  # the game zero-fills the window (func_8005B7D8)
    huff = _Huff()
    text = bytearray([init_fill]) * N
    r = N - F
    out = bytearray()
    bitpos = pos * 8
    nbits_total = len(buf) * 8

    def getbit():
        nonlocal bitpos
        if bitpos >= nbits_total:
            return 0
        b = (buf[bitpos >> 3] >> (7 - (bitpos & 7))) & 1
        bitpos += 1
        return b

    def getbits(n):
        v = 0
        for _ in range(n):
            v = (v << 1) | getbit()
        return v

    son = huff.son
    while len(out) < out_size:
        c = son[R]
        while c < T:
            c = son[c + getbit()]
        c -= T
        huff.update(c)
        if c < 256:
            out.append(c)
            text[r] = c
            r = (r + 1) & (N - 1)
        else:
            i = getbits(8)
            hi = D_CODE[i] << 6
            j = D_LEN[i] - 2
            while j > 0:
                i = (i << 1) | getbit()
                j -= 1
            pos_ = hi | (i & 0x3F)
            start = (r - pos_ - 1) & (N - 1)
            length = c - 255 + THRESHOLD
            for k in range(length):
                ch = text[(start + k) & (N - 1)]
                out.append(ch)
                text[r] = ch
                r = (r + 1) & (N - 1)
                if len(out) >= out_size:
                    break
    return bytes(out), (bitpos + 7) // 8
