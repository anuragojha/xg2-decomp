/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[4][4]; } MT;
typedef struct { V3 a; u8 padC[0xB0 - 0xC]; s32 fB0; } PL;
typedef struct { s32 f0; u8 pad4[0x28 - 4]; s32 f28; u8 pad2C[0x4C - 0x2C]; f32 f4C; f32 f50; } MI;
typedef struct {
    u8 pad0[0xC]; MI *P32 fC; u8 pad10[0x1C - 0x10]; V3 f1C; u8 pad28[0x124 - 0x28]; V3 f124; s32 f130;
    u8 pad134[0x15C - 0x134]; V3 f15C; s32 f168; u8 pad16C[0x298 - 0x16C]; V3 pos; u8 pad2A4[0x334 - 0x2A4];
    V3 f334; u8 pad340[0x4D8 - 0x340]; s32 f4D8; s32 f4DC; u8 pad4E0[0x558 - 0x4E0]; s32 f558;
} RC;
typedef struct {
    u8 pad0[0xC]; V3 fC; Gfx *P32 f18; f32 f24[3]; u8 pad30[0x5C - 0x30]; MT f5C; f32 fA0[3]; u8 padAC[0x9C - 0xAC + 0x10];
} SH_;
typedef struct {
    u8 pad0[0xC]; V3 fC; Gfx *P32 f18; u8 pad1C[8]; f32 f24[3]; u8 pad30[0x5C - 0x30]; MT f5C; RC *P32 f9C; f32 fA0[3]; s32 fAC;
    u8 padB0[0xB7 - 0xB0]; u8 fB7; u8 padB8[0xBC - 0xB8]; s32 fBC;
} SH;
extern Gfx *P32 D_80178690;
extern Gfx *P32 *P32 D_8017CAC4, *P32 *P32 D_8017CAC8, *P32 *P32 D_8017CACC;
extern s32 D_8017C8A4, D_8017C118;
extern u8 *P32 D_8017C7F0;
extern Gfx *P32 D_80093B08;
extern Gfx D_8015C450[];
void func_80056788(f32 *x, f32 *y, f32 *z);
void func_800FD030(V3 *, V3 *, f32 *);
void func_80057B74(f32 *a, f32 *b, f32 *o);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056E5C(MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80056C2C(f32 *mf, s32 *m, f32 x, f32 y, f32 z);
f32 sqrtf(f32);
#define RAW(w0_, w1_) { Gfx *_g = D_80178690++; _g->w0 = (w0_); _g->w1 = (w1_); }

void func_80126450(PL * P32 pl, SH * P32 sh, s32 vp) {
    MT unused;
    MT ms;
    MT mt;
    V3 p;
    V3 q;
    V3 n;
    f32 t[3];
    MT *m;
    RC *r;
    Gfx *g;
    Gfx *dl;
    s32 v, flag, out;
    f32 d, s, lim, c;

    r = sh->f9C;
    dl = D_80178690;
    sh->f18 = dl;
    if (sh->fAC == 0) {
        RAW(0xDF000000, 0);
        return;
    }
    switch (v = sh->f9C->fC->f28) {
    case 0:
        RAW(0xDF000000, 0);
        return;
    case -1:
        g = *D_8017CAC4;
        break;
    case -2:
        g = *D_8017CAC8;
        break;
    case -3:
        g = *D_8017CACC;
        break;
    default:
        g = (Gfx *)PC_ADDR(sh->f9C->fC->f28);
        break;
    }
    if (sh->fBC == D_8017C8A4) {
        goto draw;
    }
    sh->fBC = D_8017C8A4;
    n.x = r->pos.x;
    n.y = r->pos.y;
    n.z = r->pos.z;
    func_80056788(&n.x, &n.y, &n.z);
    flag = 1;
    if ((r->f15C.x == 0.0f && r->f15C.y == 0.0f && r->f15C.z == 0.0f && r->f124.x == 0.0f && r->f124.y == 0.0f && r->f124.z == 0.0f) ||
        r->f168 > 0 || r->f130 > 0 || r->f4D8 != 10 || r->f4DC != r->f4D8) {
        flag = 0;
    }
    if (flag == 0) {
        do {
            p.x = r->f1C.x;
            p.y = r->f1C.y;
            p.z = r->f1C.z;
            sh->fC.x = n.x * 768.0f + p.x;
            sh->fC.y = n.y * 768.0f + p.y;
            sh->fC.z = n.z * 768.0f + p.z;
            q = sh->fC;
            func_800FD030(&p, &sh->fC, sh->f24);
            p.x = p.x - sh->fC.x;
            p.y = p.y - sh->fC.y;
            p.z = p.z - sh->fC.z;
            d = sqrtf(p.x * p.x + p.y * p.y + p.z * p.z) * 0.25f;
            if (128.0f < d) {
                d = 128.0f;
            }
            { u8 *pa = &sh->fB7; *pa = 128.0f - d; }
        } while (0);
    } else {
        sh->f24[0] = r->f15C.x;
        sh->f24[1] = r->f15C.y;
        sh->f24[2] = r->f15C.z;
        s = (r->fC->f4C + r->fC->f50) * 0.5f - 5.0f;
        sh->fC.x = r->f1C.x + n.x * s;
        sh->fC.y = r->f1C.y + n.y * s;
        sh->fC.z = r->f1C.z + n.z * s;
        sh->fB7 = 128;
    }
    if (sh->f24[0] != 0.0f || sh->f24[1] != 0.0f || sh->f24[2] != 0.0f) {
        func_80056788(&sh->f24[0], &sh->f24[1], &sh->f24[2]);
        func_80057B74(&r->f334.x, sh->f24, t);
        func_80057B74(sh->f24, t, sh->fA0);
    } else {
        sh->f24[0] = -r->pos.x;
        sh->f24[1] = -r->pos.y;
        sh->f24[2] = -r->pos.z;
        *(V3 *)sh->fA0 = r->f334;
    }
    if (r->f558 != 0) {
        sh->fB7 = sh->fB7 * (255 - r->f558) / 255;
    }
    d = sqrtf(sh->fA0[0] * sh->fA0[0] + sh->fA0[1] * sh->fA0[1] + sh->fA0[2] * sh->fA0[2]);
    c = sh->fA0[1] * sh->f24[1];
    do {
        c = sh->fA0[0] * sh->f24[0] + c + sh->fA0[2] * sh->f24[2];
    } while (0);
    if (!(d == 0.0f)) {
        c = c / d / sqrtf(sh->f24[0] * sh->f24[0] + sh->f24[1] * sh->f24[1] + sh->f24[2] * sh->f24[2]);
    } else {
        c = 1.0f;
    }
    if (c == 1.0f || c == -1.0f) {
        RAW(0xDF000000, 0);
        return;
    }
    func_80058294(&sh->f5C, sh->fA0[0], sh->fA0[1], sh->fA0[2], sh->f24[0], sh->f24[1], sh->f24[2]);
    lim = pl->fB0 + 500;
    p.z = pl->a.z - sh->fC.z;
    p.y = pl->a.y - sh->fC.y;
    p.x = pl->a.x - sh->fC.x;
    out = 0;
    if (p.x > lim || p.x < -lim) {
        out = 1;
    }
    if (p.y > lim || p.y < -lim) {
        out = 1;
    }
    if (p.z > lim || p.z < -lim) {
        out = 1;
    }
    if (out != 0) {
        RAW(0xDF000000, 0);
        return;
    }
draw:
    if (sh->fB7 == 0) {
        RAW(0xDF000000, 0);
        return;
    }
    m = &sh->f5C;
    if (sh->f9C->fC->f0 == 0) {
        func_80056E5C(&ms, 0.5f, 0.5f, 0.5f);
        func_80056EA8(&sh->f5C, &ms, &mt);
        m = &mt;
        func_80056C2C(m, D_8017C7F0 + D_8017C118 * 128 + vp * 64, sh->fC.x - pl->a.x, sh->fC.y - pl->a.y, sh->fC.z - pl->a.z);
    } else {
        func_80056C2C(m, D_8017C7F0 + D_8017C118 * 128 + vp * 64, sh->fC.x - pl->a.x, sh->fC.y - pl->a.y, sh->fC.z - pl->a.z);
    }
    RAW(0xDA380003, (u32)(D_8017C7F0 + D_8017C118++ * 128 + vp * 64));
    RAW(0xDE000000, (u32)D_80093B08);
    RAW(0xDE000000, (u32)D_8015C450);
    RAW(0xFA000000, sh->fB7);
    RAW(0xDE000000, (u32)g);
    RAW(0xDF000000, 0);
}
