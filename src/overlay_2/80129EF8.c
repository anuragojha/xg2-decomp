typedef struct { s16 ob[3]; u16 flag; s16 tc[2]; u8 cn[4]; } Vt;
typedef struct { u8 pad0[0x30]; s32 f30; } WO;
extern s32 D_8015C480;
extern Vt *P32 D_8016B678[];
extern Vt *P32 D_8016B680[];
extern s32 D_8017C8A4;
extern s32 D_80091E74;
extern f32 D_8015C648[];
extern f32 D_8015C670[];
extern f32 D_8015C698[];
s16 func_8007B768(PC_DECL_AS(u16, s32));

void func_80129EF8(s32 a0, WO * P32 w, s32 n) {
    s32 a[10];
    s32 b[10];
    s32 i, j, k, idx;
    Vt *v0, *v1;

    if (D_8015C480 == 0) {
        return;
    }
    D_8015C480 = 0;
    v0 = D_8016B678[n];
    v1 = D_8016B680[n];
    if (w->f30 == D_8017C8A4) {
        return;
    }
    w->f30 = D_8017C8A4;
    for (i = 0; i < 10; i++) {
        a[i] = func_8007B768(PC_NUM_AS(u16, i * 25000 + D_80091E74 * 703)) * 0.00390625f;
        b[i] = func_8007B768(PC_NUM_AS(u16, i * 20000 + D_80091E74 * 640)) * 0.00390625f;
    }
    idx = 0;
    for (j = 0; j < 10; j++) {
        for (k = 0; k < 10; k++) {
            f32 dx, dz, d;
            s32 t;

            i = (a[k] + b[j]) / 8 + 160;
            dx = fabsf(k - 4.5f);
            dz = fabsf(j - 4.5f);

            if (dz < dx) {
                d = dx + dz * 0.5f;
            } else {
                d = dz + dx * 0.5f;
            }
            t = 80.0f - fabsf((f32)((D_80091E74 & 0x7F) - 40) - d * 8.0f) * 10.0f;
            if (t > 0) {
                i -= t;
            }
            { f32 q = D_8015C648[j] * 2048.0f;
            v0[idx].tc[0] = (k - 4.5f) * q * 0.11111111f + 1024.0f + a[k]; }
            v0[idx].tc[1] = (1.0f - D_8015C648[9 - j]) * 2048.0f + b[j];
            v0[idx].cn[0] = i;
            v0[idx].cn[1] = i;
            v0[idx].cn[2] = i;
            { f32 q = D_8015C670[j] * 2048.0f;
            v1[idx].tc[0] = (k - 4.5f) * q * 0.11111111f + 1024.0f + a[k]; }
            v1[idx].tc[1] = (1.0f - D_8015C698[9 - j]) * 1024.0f + b[j];
            v1[idx].cn[0] = i;
            v1[idx].cn[1] = i;
            v1[idx].cn[2] = i;
            idx++;
        }
    }
}
