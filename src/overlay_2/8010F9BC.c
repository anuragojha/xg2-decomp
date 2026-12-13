/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { s16 x, y, z; u16 flag; s16 s, t; u8 c[4]; } Vtx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z; } V3;
typedef struct { s16 x, y, z; } S3;
typedef struct { V3 p; V3 f0C; V3 up; } CAM;
typedef struct {
    V3 f0;
    u8 padC[0x4C - 0xC];
    V3 hist[16];
    S3 off[3][16];
    u32 f22C;
    Vtx *P32 f230;
    u8 pad234[0x23C - 0x234];
    f32 lim;
    f32 step0;
    f32 step1;
    u8 pad248[0x252 - 0x248];
    s16 tex1;
    s16 tex2;
    u8 pad256[0x25C - 0x256];
    s16 count;
    s16 head;
    u8 pad260[2];
    s16 f262;
    u8 pad264[0x26E - 0x264];
    s16 f26E;
    u8 pad270[0x298 - 0x270];
    V3 pos;
    Gfx *P32 f2A4;
} TL;
extern Gfx *P32 D_80178690, *P32 D_80173CC0;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
extern u32 D_80093B08;
extern u32 D_801747D0[];
extern u8 D_80093A98[], D_8015B910[], D_8015B948[], D_8015B9B8[], D_8015CFD8[], D_8015D088[];
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056C2C(f32 *mf, s32 *m, f32 x, f32 y, f32 z);
void func_80057B74(f32 *a, f32 *b, f32 *o);
void func_800567DC(f32 *x, f32 *y, f32 *z);
void func_80056980(f32 *m, f32 a);
void func_80056ADC(f32 *a, f32 *b, f32 x, f32 y, f32 z);
void func_80056EA8(MT *, MT *, MT *);
void func_80057884(f32 *mf, s32 *m);
s16 func_80058940(s32);
void func_80056B80(u32 *m, f32 x, f32 y, f32 z);

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define gDPSetPrimColor(pkt, m, l, r, g, b, a) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (_SHIFTL(0xFA, 24, 8) | _SHIFTL(m, 8, 8) | _SHIFTL(l, 0, 8)); _g->w1 = (_SHIFTL(r, 24, 8) | _SHIFTL(g, 16, 8) | _SHIFTL(b, 8, 8) | _SHIFTL(a, 0, 8)); }

void func_8010F9BC(CAM * P32 cam, TL * P32 t_A, s32 idx) { TL *t = t_A;
    s16 k123_1;
    MT m1;
    MT m2;
    MT m3;
    V3 a;
    V3 b;
    V3 c;
    u16 st[4] = { 0x700, 0x100, 0x100, 0x100 };
    u32 cmd;
    Vtx *vb;
    Vtx *v;
    V3 *base;
    f32 sc, step;
    s32 k, j, i, m, sh;

    vb = 0;
    if (t->f26E != idx) {
        vb = (Vtx *)D_80178690;
        D_80178690 = (Gfx *)(vb + 64);
    }
    t->f2A4 = D_80178690;
    if (t->f262 != 999) {
        cmd = 0xDA380000;
        func_80058294(&m1, t->f0.x, t->f0.y, t->f0.z, cam->up.x, cam->up.y, cam->up.z);
        cmd |= 3;
        func_80056C2C(&m1, D_8017C7F0 + D_8017C118 * 128 + idx * 64, t->pos.x - cam->p.x, t->pos.y - cam->p.y, t->pos.z - cam->p.z);
        { Gfx *g = D_80173CC0++; g->w0 = cmd; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + idx * 64); }
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = D_80093B08; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015B910; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = t->f22C; }
        a.x = cam->f0C.x;
        a.y = cam->f0C.y;
        a.z = cam->f0C.z;
        b.x = cam->up.x;
        b.y = cam->up.y;
        b.z = cam->up.z;
        func_80057B74(&a, &b, &c);
        func_800567DC(&c.x, &c.y, &c.z);
        a.x = t->pos.x - cam->p.x;
        a.y = t->pos.z - cam->p.y;
        a.z = t->pos.y - cam->p.z;
        func_80056980(&m3, (c.x * a.x + c.y * a.y + c.z * a.z) * 0.1f);
        func_80058294(&m1, cam->p.x - cam->f0C.x, cam->p.y - cam->f0C.y, cam->p.z - cam->f0C.z, cam->up.x, cam->up.y, cam->up.z);
        { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093A98; }
        { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015B948; }
        { Gfx *g = D_80178690++; g->w0 = 0xFD88000F; g->w1 = D_801747D0[0]; }
        { Gfx *g = D_80178690++; g->w0 = 0xF5880400; g->w1 = 0x07014050; }
        { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
        { Gfx *g = D_80178690++; g->w0 = 0xF4000000; g->w1 = 0x07040080; }
        { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80178690++; g->w0 = 0xF5800400; g->w1 = 0x00014050; }
        { Gfx *g = D_80178690++; g->w0 = 0xF2000000; g->w1 = 0x00080080; }
        func_80056ADC(&m1, &m2, t->pos.x - cam->p.x, t->pos.y - cam->p.y, t->pos.z - cam->p.z);
        func_80056EA8(&m3, &m2, &m2);
        func_80057884(&m2, D_8017C7F0 + D_8017C118 * 128 + idx * 64);
        { Gfx *g = D_80178690++; g->w0 = cmd; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + idx * 64); }
        func_80058940(64);
#ifdef TARGET_PC
        /* (three random numbers in one expression: C fixes no order; the N64 draws red, green, blue. tools/evalorder.py) */
        { s32 c0 = func_80058940(64) + 192, c1 = func_80058940(64) + 192;
          gDPSetPrimColor(D_80178690++, 0, 0, c0, c1, func_80058940(64) + 192, 0x80); }
#else
        gDPSetPrimColor(D_80178690++, 0, 0, func_80058940(64) + 192, func_80058940(64) + 192, func_80058940(64) + 192, 0x80);
#endif
        { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015B9B8; }
    }
    sc = 5.0f;
    step = t->step0;
    j = t->head;
    k = j + 1;
    if (k >= t->count) {
        k = 0;
    }
    j = k;
    if (t->f26E != idx) {
        t->f26E = idx;
        t->f230 = vb;
        k123_1 = 15;
        for (i = 0; i < t->count; i++) {
            sh = 0x2F80;
            if (i != 0) {
                if (i == k123_1) {
                    sh = 0x80;
                } else {
                    sh = (k123_1 - i) * 0x300;
                }
            }
            a.x = t->hist[j].x - t->hist[k].x;
            a.y = t->hist[j].y - t->hist[k].y;
            a.z = t->hist[j].z - t->hist[k].z;
            vb[i * 4].x = a.x;
            vb[i * 4].y = a.y;
            vb[i * 4].z = a.z;
            vb[i * 4].s = sh;
            vb[i * 4].t = st[0];
            for (m = 0; m < 3; m++) {
                vb[i * 4 + m + 1].x = a.x + t->off[m][j].x * sc * 0.00024414062f;
                vb[i * 4 + m + 1].y = a.y + t->off[m][j].y * sc * 0.00024414062f;
                vb[i * 4 + m + 1].z = a.z + t->off[m][j].z * sc * 0.00024414062f;
                vb[i * 4 + m + 1].s = sh;
                vb[i * 4 + m + 1].t = st[m + 1];
            }
            sc += step;
            if (t->lim <= sc) {
                step = t->step1;
            }
            j++;
            if (j >= t->count) {
                j = 0;
            }
        }
    }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093A98; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015B948; }
    { Gfx *g = D_80178690++; g->w0 = 0xFD100000; g->w1 = D_801747D0[t->tex1]; }
    { Gfx *g = D_80178690++; g->w0 = 0xF5100000; g->w1 = 0x07010070; }
    { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF3000000; g->w1 = 0x075FF056; }
    { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF5103000; g->w1 = 0x00010070; }
    { Gfx *g = D_80178690++; g->w0 = 0xF2000000; g->w1 = 0x0017C03C; }
    { Gfx *g = D_80178690++; g->w0 = 0xFD900000; g->w1 = D_801747D0[t->tex2]; }
    { Gfx *g = D_80178690++; g->w0 = 0xF5900180; g->w1 = 0x07010070; }
    { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF3000000; g->w1 = 0x0717F156; }
    { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF5800D80; g->w1 = 0x01010070; }
    { Gfx *g = D_80178690++; g->w0 = 0xF2000000; g->w1 = 0x0117C03C; }
    func_80056B80(D_8017C7F0 + D_8017C118 * 128 + idx * 64, t->hist[k].x - cam->p.x, t->hist[k].y - cam->p.y, t->hist[k].z - cam->p.z);
    { Gfx *g = D_80178690++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + idx * 64); }
    { Gfx *g = D_80178690++; g->w0 = 0xFA000000; g->w1 = 0xFFFFFF80; }
    { Gfx *g = D_80178690++; g->w0 = 0x01020040; g->w1 = (u32)t->f230; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015CFD8; }
    { Gfx *g = D_80178690++; g->w0 = 0x01020040; g->w1 = (u32)(t->f230 + 28); }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015CFD8; }
    { Gfx *g = D_80178690++; g->w0 = 0x01008010; g->w1 = (u32)(t->f230 + 56); }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015D088; }
    { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
}
