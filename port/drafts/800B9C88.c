extern s32 D_800DFF80[][5];
extern u8 D_800E15F8[];
extern s32 D_80092B5C;

#define BL(c_, a_, k_) (((c_) * (a_) + (255 - (a_)) * (k_)) / 255)
#define PACK0(r_, g_, b_) ((((r_) << 8) & 0xF800) | (((g_) << 3) & 0x7C0) | (((b_) >> 2) & 0x3E) | 1)
#ifdef TARGET_PC /* TLUTs are read in N64 (big-endian) byte order */
#define PACK(r_, g_, b_) ((s16)(((PACK0(r_, g_, b_) >> 8) & 0xFF) | (PACK0(r_, g_, b_) << 8)))
#else
#define PACK(r_, g_, b_) PACK0(r_, g_, b_)
#endif

void func_800B9C88(s16 * P32 dst, s32 idx, s32 trk, s32 a) {
    s32 k, n, ofs, i, r, g, b, d;
    s32 d_c19;
    s32 k_c17;

    k = 255 - D_800DFF80[trk % 13][idx] * 255 / 9;
    i = 0;
    n = 255 - k * k / 255;
    ofs = D_80092B5C * 4 % 384 - 64;
    for (; i < n; i++) {
        k = (D_800E15F8[idx * 6 + 0] * (n - i) + D_800E15F8[idx * 6 + 3] * i) / n;
        g = (D_800E15F8[idx * 6 + 1] * (n - i) + D_800E15F8[idx * 6 + 4] * i) / n;
        b = (D_800E15F8[idx * 6 + 2] * (n - i) + D_800E15F8[idx * 6 + 5] * i) / n;
        do {
            d = ofs - i;
        } while (0);
        k_c17 = k;
        if (d < 0) {
            d = i - ofs;
        }
        d_c19 = d;
        d_c19 = 48 - d_c19;
        if (d_c19 > 0) {
            k_c17 += d_c19 * 2;
            if (k_c17 > 255) {
                k_c17 = 255;
            }
            g += d_c19 * 2;
            if (g > 255) {
                g = 255;
            }
            b += d_c19 * 2;
            if (b > 255) {
                b = 255;
            }
        }
        dst[i] = PACK(BL(k_c17, a, 128), BL(g, a, 160), BL(b, a, 255));
    }
    for (; i < 255; i++) {
        dst[i] = PACK(BL(64, a, 128), BL(64, a, 160), BL(64, a, 255));
    }
    dst[255] = PACK(BL(0, a, 128), BL(0, a, 160), BL(0, a, 255));
}
