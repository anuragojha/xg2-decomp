typedef struct { s16 a, b; } SP;
#ifdef TARGET_PC /* the low half of the s32 lap/progress word at 0xC0: at +2 on the big-endian N64, +0 on PC */
typedef struct { u8 pad[192]; u16 f194; } TK;
#else
typedef struct { u8 pad[194]; u16 f194; } TK;
#endif
extern s32 D_80184580, D_8018D9E0, D_80170CB0, D_8018DB2C, D_8018DBB8, D_80091E74;
extern SP *P32 D_8018DBB4;
extern TK *P32 D_8018D884;

s32 func_800AE05C(s32 * P32 out) {
    s32 w, lo, hi, t;

    if (D_80184580 != 1 || D_8018D9E0 == 0) {
        return 0;
    }
    w = D_80170CB0;
    if ((w >> 16) != D_8018DB2C) {
        *out = D_8018DBB8 - D_80091E74;
        return 1;
    }
    lo = (w & 0xFFFF) / 4;
    t = D_8018D884->f194;
    hi = t / 4;
    if (hi < lo) {
        *out = D_80091E74 - D_8018DBB4[hi].a - D_8018DBB8;
    } else {
        *out = D_8018DBB4[lo].b + D_8018DBB8 - D_80091E74;
    }
    return 1;
}