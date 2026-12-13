typedef struct { s32 a; s32 f[53]; } ENT;
typedef struct { ENT e[12]; u8 padA20[0xB24 - 0xA20]; s32 m[5]; s32 bits[13]; } GS;
extern u8 D_800E4418[];
extern GS D_80182EA8;

s32 func_800DF880(u8 * P32 code) {
    s32 idx[12];
    s32 i;
    u32 j;
    u32 sum;
    u64 v;
    s32 r;
    s32 n;

    for (i = 0; i < 12; i++) {
        for (j = 0; j < 29; j++) {
            if (code[i] == D_800E4418[j] || (code[i] >= 'a' && code[i] <= 'z' && code[i] == D_800E4418[j] + 32)) {
                idx[i] = j;
                break;
            }
        }
        if (j >= 29) {
            return 0;
        }
    }
    i = 0;
    for (n = 0; n < 11; n++) {
        switch (n % 3) {
        case 0:
            i += code[n];
            break;
        case 1:
            i += code[n] * 2;
            break;
        case 2:
            i += code[n] >> 1;
            break;
        }
    }
    if (code[11] != D_800E4418[(u32)i % 29]) {
        return 0;
    }
    if (code[12] != 0) {
        return 0;
    }
    v = 0;
    for (i = 10; i >= 0; i--) {
        v *= 29;
        v += idx[i];
    }
    v ^= 0x536861776EULL;
    if ((v / 0x16345785D8A000ULL) != 0) {
        return 0;
    }
    for (i = 12; i >= 0; i--) {
        D_80182EA8.bits[i] = v & 1;
        v >>= 1;
    }
    i = v % 5;
    v = v / 5;
    r = i;
    if (i < D_80182EA8.m[4]) {
        r = D_80182EA8.m[4];
    }
    D_80182EA8.m[4] = r;
    i = v % 5;
    v = v / 5;
    r = i;
    if (i < D_80182EA8.m[3]) {
        r = D_80182EA8.m[3];
    }
    D_80182EA8.m[3] = r;
    i = v % 5;
    v = v / 5;
    r = i;
    if (i < D_80182EA8.m[2]) {
        r = D_80182EA8.m[2];
    }
    D_80182EA8.m[2] = r;
    i = v % 5;
    v = v / 5;
    r = i;
    if (i < D_80182EA8.m[1]) {
        r = D_80182EA8.m[1];
    }
    D_80182EA8.m[1] = r;
    i = v % 5;
    v = v / 5;
    r = i;
    if (i < D_80182EA8.m[0]) {
        r = D_80182EA8.m[0];
    }
    D_80182EA8.m[0] = r;
    for (i = 11; i >= 0; i--) {
        switch ((s32)(v % 5)) {
        default:
            n = -1;
            break;
        case 3:
            n = 2;
            break;
        case 4:
            n = 5;
            break;
        case 2:
            n = 1;
            break;
        case 1:
            n = 0;
            break;
        }
        for (; n >= 0; n--) {
            D_80182EA8.e[i].f[n] = 1;
        }
        v = (v / 5);
    }
    return 1;
}
