/* the palette lives in asset data, which the port keeps in N64 (big-endian) byte order */
#ifdef TARGET_PC
#define PAL16(v) ((u16)((((v) >> 8) & 0xFF) | ((v) << 8)))
#else
#define PAL16(v) (v)
#endif
typedef struct { u8 pad[12]; s32 fC; } IMG; typedef struct { u8 pad[36]; u16 f24; } O; extern u8 D_800E1618[]; extern f32 D_800E4658[5]; IMG *P32 func_800639B0(u16); void func_800BA184(O * P32 o) { IMG *img = func_800639B0(o->f24); u16 *pal; s32 i, j, n, r, g, b; pal = (u16 *)((u8 *)img + img->fC); for (i = 0; i < 5; i++) { n = D_800E4658[i] * 31.0f + 0.25f; for (j = 0; j < n; j++) { r = D_800E1618[i * 6 + 0] * (n - j); g = D_800E1618[i * 6 + 1] * (n - j); b = D_800E1618[i * 6 + 2] * (n - j); r = (r + D_800E1618[i * 6 + 3] * j) / n; g = (g + D_800E1618[i * 6 + 4] * j) / n; b = (b + D_800E1618[i * 6 + 5] * j) / n; ((u16 *)PC_ADDR(((s32)pal + ((i * 32 + 127 - j) << 1))))[4] = PAL16(((r << 8) & ~0x7FF) | ((g << 3) & 0x7C0) | ((b >> 2) & 0x3E) | 1); } for (; j < 32; j++) ((u16 *)PC_ADDR(((s32)pal + ((i * 32 + 127 - j) << 1))))[4] = PAL16(0x4211); } }
