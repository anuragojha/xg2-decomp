/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
extern Gfx *P32 D_80173CC0;
extern u16 D_800E6B90;
extern s32 D_800B3228;
extern s32 D_8017C8A4;
extern u8 D_80182078[];
extern u8 D_80181EB0[];
s32 func_800639B0(u16);
void func_8009EDA8(s32);

#define G(a, b) { Gfx *g = D_80173CC0++; g->w0 = (a); g->w1 = (b); }

void func_800D422C(void) {
    s32 x = func_800639B0(D_800E6B90);

    D_800B3228 = 0;
    func_8009EDA8(x);
    D_800B3228 = 1;
    G(0xE7000000, 0);
    G(0xDA380007, (u32)D_80182078);
    G(0xDA380003, (u32)D_80181EB0);
    G(0xD9FCFFFF, 0);
    G(0xD7000002, -1);
    G(0xE3000A01, 0);
    G(0xE3001001, 0x8000);
    G(0xE3001801, 0);
    G(0xE3001A01, 32);
    G(0xD9FFFFFF, 1024);
    G(0xDB040004, 1);
    G(0xDB04000C, 1);
    G(0xDB040014, 0xFFFF);
    G(0xDB04001C, 0xFFFF);
    D_8017C8A4++;
}

