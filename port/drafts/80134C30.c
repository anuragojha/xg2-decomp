/* CC_FLAGS: -fforce-addr */
typedef struct { f32 x, y, z; } V3;
typedef struct { u8 pad0[8]; u8 r, g, b; u8 padB; V3 pos; f32 size; u8 pad1C[0x2C - 0x1C]; s32 f2C; u8 pad30[4]; } LT;
typedef struct { u8 pad[0x88]; } LA;
typedef struct { V3 pos; V3 next; u8 pad18[0xB0 - 0x18]; s32 rad; u8 padB4[0x228 - 0xB4]; } PL;
typedef struct { u8 pad[5848]; s32 mode; } GS;
extern GS D_80182EA8;
extern s32 D_8016B72C, D_80091E74, D_8016B83C, D_8016B840, D_8016B844, D_8016B848;
extern s32 D_80173BC8, D_8016BE30, D_8017C950;
extern f32 D_80174728;
extern V3 D_8016B6F0, D_8016B700, D_8016B710;
extern LT D_8016B850[];
extern LA D_8016B9F0[];
extern PL D_80090EA0[];
void func_8005CFE0(s32 a0, s32 a1);
s32 func_8005CCE0(s32 a0, f32 a1, s32 a2, s32 a3, s32 a4);
void func_8005CD90(s32 a0, f32 a1, s32 a2, s32 a3, s32 a4);
void func_8005CE14(s32 a0);
s32 func_800F1604(LA *, V3 *, V3 *);
void func_800EED20(LT *);
f32 func_80134C1C(f32 x);
f32 fabsf(f32);

#define FMIN(v, hi) ((v) <= (hi) ? (v) : (hi))
#define FCLAMP(v, hi) (FMIN(v, hi) <= 0.0f ? 0.0f : FMIN(v, hi))

void func_80134C30(void) {
    V3 d;
    V3 e;
    V3 out;
    s32 i, j, ph, vol, v2;
    f32 r, k, a, w, v, sz;
    f32 k_c200;
    f32 a_165;
    f32 a_165_c166;
    f32 k_161;
    PL *p;
    s32 early;

    if (D_80182EA8.mode != 14) {
        switch (D_8016B72C) {
        case 0:
            if (D_80091E74 >= 480) {
                func_8005CFE0(106, -1);
                func_8005CCE0(21, 0.6f, 40000, 64, 0);
                func_8005CCE0(27, 1.0f, 40000, 64, 0);
                D_8016B83C = func_8005CCE0(26, 1.0f, 30000, 64, 0);
                D_8016B72C++;
            }
            break;
        case 1:
            if (D_80091E74 >= 540) {
                func_8005CFE0(107, -1);
                func_8005CCE0(21, 0.6f, 40000, 64, 0);
                D_8016B72C++;
            }
            break;
        case 2:
            if (D_80091E74 >= 600) {
                func_8005CFE0(108, -1);
                func_8005CCE0(21, 0.6f, 40000, 64, 0);
                D_8016B72C++;
            }
            break;
        case 3:
            if (D_80091E74 >= 660) {
                func_8005CFE0(109, -1);
                func_8005CCE0(21, 0.8f, 30000, 64, 0);
                func_8005CCE0(28, 1.0f, 0x10000, 64, 0);
                func_8005CE14(D_8016B83C);
                D_8016B72C++;
            }
            break;
        }
        if (D_80091E74 >= 660) {
            if (D_8016B840 != 0) {
                func_8005CE14(D_8016B840);
                D_8016B840 = 0;
            }
            if (D_8016B844 != 0) {
                func_8005CE14(D_8016B844);
                D_8016B844 = 0;
            }
            if (D_8016B848 != 0) {
                func_8005CE14(D_8016B848);
                D_8016B848 = 0;
            }
        } else {
            if (D_80091E74 < 30) {
                vol = D_80091E74 * 40000 / 30;
            } else if (D_80091E74 >= 480) {
                vol = (660 - D_80091E74) * 40000 / 180;
            } else {
                vol = 40000;
            }
            if (D_8016B840 == 0) {
                D_8016B840 = func_8005CCE0(101, 1.0f, vol, 64, 0);
            } else {
                func_8005CD90(D_8016B840, 1.0f, vol, 64, 0);
            }
            if (D_80091E74 >= 480) {
                vol = 0;
            } else if (D_80091E74 >= 420) {
                vol = (480 - D_80091E74) * 40000 / 60;
            }
            if (D_80091E74 > 300) {
                v2 = vol * 3 / 2;
                if (D_8016B844 == 0) {
                    if (D_80091E74 < 360) {
                        D_8016B844 = func_8005CCE0(103, 1.0f, v2, 100, 48);
                    }
                } else {
                    func_8005CD90(D_8016B844, 1.0f, v2, 100, 48);
                }
            }
            if (D_80091E74 > 60) {
                v2 = vol * 3 / 2;
                if (D_8016B848 != 0) {
                    if (D_80091E74 < 120) {
                        D_8016B848 = func_8005CCE0(104, 1.0f, v2, 8, 0);
                    }
                } else {
                    func_8005CD90(D_8016B848, 1.0f, v2, 8, 0);
                }
            }
        }
    }
    if (D_80091E74 >= 660) {
        D_80173BC8 = 0;
        D_80174728 = 1.0f;
        if (D_8016BE30 != 0) {
            for (i = 0; i < D_8017C950; i++) {
                p = &D_80090EA0[i];
                d.x = p->pos.x - D_8016B6F0.x;
                d.y = p->pos.y - D_8016B6F0.y;
                d.z = p->pos.z - D_8016B6F0.z;
                a = p->rad + 500;
                if (d.x * d.x + d.y * d.y + d.z * d.z > a * a) {
                    continue;
                }
                if (d.x * D_8016B700.x + d.y * D_8016B700.y + d.z * D_8016B700.z < 0.0f) {
                    return;
                }
                e.x = p->next.x - p->pos.x;
                e.y = p->next.y - p->pos.y;
                e.z = p->next.z - p->pos.z;
                if (d.x * e.x + d.y * e.y + d.z * e.z < 0.0f) {
                    return;
                }
            }
            D_8016BE30 = 0;
        }
        return;
    }
    early = D_80091E74 <= 480;
    if (!early) {
        D_80173BC8 = 1;
    }
    if (D_80091E74 > 480) {
        D_80174728 = (D_80091E74 - 480) / 180.0f;
        if (D_80174728 < 0.5f) {
            D_80174728 = D_80174728 * D_80174728 * 2.0f;
        } else {
            D_80174728 = 1.0f - (1.0f - D_80174728) * (1.0f - D_80174728) * 2.0f;
        }
    }
    j = 0;
    k_161 = FMIN(D_80091E74 / 240.0f, 1.0f);
    k_161 = k_161 * (1.0f - D_80174728);
    for (vol = 0, ph = 0; vol < 6; ph += 42) {
        a_165 = 1.0f - ((D_80091E74 * 2 + ph) & 0xFF) / 256.0f;
        w = fabsf(0.5f - a_165) * 4.0f;
        v = FCLAMP(2.0f - w, 1.0f);
        if (vol == 2 || vol == 3 || vol == 5) {
            D_8016B850[vol].r = v * (k_161 * 192.0f);
            D_8016B850[vol].g = v * (k_161 * 192.0f);
            D_8016B850[vol].b = v * (k_161 * 192.0f);
            sz = 262144.0f;
            D_8016B850[vol].size = sz;
        } else {
            D_8016B850[vol].r = v * (k_161 * 128.0f);
            D_8016B850[vol].g = v * (k_161 * 32.0f);
            D_8016B850[vol].b = v * (k_161 * 32.0f);
            sz = 589824.0f;
            D_8016B850[vol].size = sz;
        }
        D_8016B850[vol].pos.x = D_8016B6F0.x - D_8016B700.x * func_80134C1C((a_165));
        D_8016B850[vol].pos.y = D_8016B6F0.y - D_8016B700.y * func_80134C1C((a_165));
        D_8016B850[vol].pos.z = D_8016B6F0.z - D_8016B700.z * func_80134C1C((a_165));
        if (vol & 1) {
            D_8016B850[vol].pos.x += D_8016B710.x * 490.0f;
            D_8016B850[vol].pos.y += D_8016B710.y * 490.0f;
            D_8016B850[vol].pos.z += D_8016B710.z * 490.0f;
        } else {
            D_8016B850[vol].pos.x -= D_8016B710.x * 490.0f;
            D_8016B850[vol].pos.y -= D_8016B710.y * 490.0f;
            D_8016B850[vol].pos.z -= D_8016B710.z * 490.0f;
        }
        D_8016B850[vol].f2C = 0;
        func_800F1604(&D_8016B9F0[j], &D_8016B850[vol].pos, &out);
        func_800EED20(&D_8016B850[vol++]);
        j++;
    }
    k = FMIN(D_80091E74 / 120.0f, 1.0f);
    k_c200 = k;
    k_c200 = k_c200 * (1.0f - D_80174728);
    for (i = 0; i < 2; i++) {
        a = ((D_80091E74 * 4 / 3 + (i << 7)) & 0xFF) / 256.0f;
        w = fabsf(0.5f - a) * 4.0f;
        v = FCLAMP(2.0f - w, 1.0f);
        D_8016B850[j].r = 0;
        D_8016B850[j].g = 0;
        D_8016B850[j].b = v * (k_c200 * 96.0f);
        if (i != 0) {
            D_8016B850[j].size = 4194304.0f;
        } else {
            D_8016B850[j].size = 589824.0f;
        }
        D_8016B850[j].pos.x = D_8016B6F0.x - D_8016B700.x * func_80134C1C(a);
        D_8016B850[j].pos.y = D_8016B6F0.y - D_8016B700.y * func_80134C1C(a);
        D_8016B850[j].pos.z = D_8016B6F0.z - D_8016B700.z * func_80134C1C(a);
        D_8016B850[j].f2C = 0;
        func_800F1604(&D_8016B9F0[j], &D_8016B850[j].pos, &out);
        func_800EED20(&D_8016B850[j++]);
    }
}
