/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { s16 x, y, z; u16 flag; s16 s, t; u8 c[4]; } Vtx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z; } V3;
typedef struct { s16 x, y, z; } S3;
typedef struct { V3 p; V3 f0C; V3 up; } CAM;
typedef struct {
    u8 pad0[4];
    Vtx *P32 f4;
    u8 pad8[0x20 - 0x8];
    V3 p0;
    V3 p1;
    V3 hist[16];
    S3 off[3][16];
    u8 pad218[0x224 - 0x218];
    f32 lim;
    f32 step0;
    f32 step1;
    s32 count;
    s32 head;
    u8 pad238[0x244 - 0x238];
    s32 f244;
    u8 pad248[0x298 - 0x248];
    V3 pos;
    Gfx *P32 f2A4;
} TL;
extern Gfx *P32 D_80178690;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
extern u32 D_801747D0[];
extern u8 D_80093A98[], D_8015CF98[], D_8015CFC8[], D_8015CFD8[], D_8015D088[], D_800B3F00[];
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80057B74(V3 *, V3 *, V3 *);
void func_8007AC98(f32 *, f32 *, f32 *);
void func_80056980(MT *, f32);
void func_80056ADC(MT *, MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80057884(MT *, void *);
s16 func_80058940(s32);
void func_80056B80(void *, f32, f32, f32);

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define gDPSetPrimColor(pkt, m, l, r, g, b, a) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (_SHIFTL(0xFA, 24, 8) | _SHIFTL(m, 8, 8) | _SHIFTL(l, 0, 8)); _g->w1 = (_SHIFTL(r, 24, 8) | _SHIFTL(g, 16, 8) | _SHIFTL(b, 8, 8) | _SHIFTL(a, 0, 8)); }
#define GFX2(a, b) { Gfx *g = D_80178690++; g->w0 = (a); g->w1 = (u32)(b); }

void func_8012B444(CAM * P32 cam, TL * P32 t_A, s32 idx) { TL * t = t_A;
    MT m1;
    MT m2;
    MT m3;
    V3 c;
    V3 a;
    V3 b;
    Vtx *vb = 0;
    u16 st[4] = { 0x700, 0x100, 0x100, 0x100 };
    Vtx *v;
    f32 sc, step;
    s32 k, j, i, m, sh;

    if (t->f244 != idx) {
        vb = (Vtx *)D_80178690;
        D_80178690 = (Gfx *)(vb + 64);
    }
    t->f2A4 = D_80178690;
    a.x = cam->f0C.x;
    a.y = cam->f0C.y;
    a.z = cam->f0C.z;
    b.x = cam->up.x;
    b.y = cam->up.y;
    b.z = cam->up.z;
    func_80057B74(&a, &b, &c);
    func_8007AC98(&c.x, &c.y, &c.z);
    a.x = t->pos.x - cam->p.x;
    a.y = t->pos.z - cam->p.y;
    a.z = t->pos.y - cam->p.z;
    func_80056980(&m2, (c.x * a.x + c.y * a.y + c.z * a.z) * 0.1f);
    func_80056ADC(&m2, &m3, 0.0f, 0.0f, -10.0f);
    {
    u32 cmd;
    cmd = 0xDA380000;
    func_80058294(&m1, cam->p.x - cam->f0C.x, cam->p.y - cam->f0C.y, cam->p.z - cam->f0C.z, cam->up.x, cam->up.y, cam->up.z);
    GFX2(0xDE000000, D_80093A98);
    GFX2(0xDE000000, D_8015CF98);
    GFX2(0xFCFFB3FF, 0xFFFDFE38);
    GFX2(0xFD88000F, D_801747D0[0]);
    GFX2(0xF5880400, 0x07014050);
    GFX2(0xE6000000, 0);
    GFX2(0xF4000000, 0x0703E07C);
    GFX2(0xE7000000, 0);
    GFX2(0xF5800400, 0x00014050);
    GFX2(0xF2000000, 0x0007C07C);
    GFX2(0xD7000002, 0x40004000);
    GFX2(0xF2000000, 0x00040040);
    cmd |= 3;
    func_80056ADC(&m1, &m2, t->p0.x - cam->p.x, t->p0.y - cam->p.y, t->p0.z - cam->p.z);
    func_80056EA8(&m3, &m2, &m2);
    func_80057884(&m2, D_8017C7F0 + D_8017C118 * 128 + idx * 64);
    GFX2(cmd, D_8017C7F0 + D_8017C118++ * 128 + idx * 64);
    func_80058940(64);
#ifdef TARGET_PC
    /* (three random numbers in one expression: C fixes no order; the N64 draws red, green, blue. tools/evalorder.py) */
    { s32 c0 = func_80058940(64) + 192, c1 = func_80058940(64) + 192;
      gDPSetPrimColor(D_80178690++, 0, 0, c0, c1, func_80058940(64) + 192, 0xFF); }
#else
    gDPSetPrimColor(D_80178690++, 0, 0, func_80058940(64) + 192, func_80058940(64) + 192, func_80058940(64) + 192, 0xFF);
#endif
    GFX2(0xDE000000, D_800B3F00);
    func_80056ADC(&m1, &m2, t->p1.x - cam->p.x, t->p1.y - cam->p.y, t->p1.z - cam->p.z);
    func_80056EA8(&m3, &m2, &m2);
    func_80057884(&m2, D_8017C7F0 + D_8017C118 * 128 + idx * 64);
    GFX2(cmd, D_8017C7F0 + D_8017C118++ * 128 + idx * 64);
    GFX2(0xDE000000, D_800B3F00);
    }
    if (t->f244 != idx) {
        sc = 5.0f;
        step = t->step0;
        t->f244 = idx;
        t->f4 = vb;
        j = t->head;
        k = j + 1;
        if (k >= t->count) {
            k = 0;
        }
        j = k;
        for (i = 0; i < t->count; i++) {
            sh = 0x1F80;
            if (i != 0) {
                if (i == 15) {
                    sh = 0x80;
                } else {
                    sh = (15 - i) << 9;
                }
            }
            vb[i * 4].x = t->hist[j].x;
            vb[i * 4].y = t->hist[j].y;
            vb[i * 4].z = t->hist[j].z;
            vb[i * 4].s = sh;
            vb[i * 4].t = st[0];
            for (m = 0; m < 3; m++) {
                vb[i * 4 + m + 1].x = t->hist[j].x + t->off[m][j].x * sc * 0.00024414062f;
                vb[i * 4 + m + 1].y = t->hist[j].y + t->off[m][j].y * sc * 0.00024414062f;
                vb[i * 4 + m + 1].z = t->hist[j].z + t->off[m][j].z * sc * 0.00024414062f;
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
    GFX2(0xDE000000, D_80093A98);
    GFX2(0xDE000000, D_8015CF98);
    GFX2(0xDE000000, D_8015CFC8);
    GFX2(0xFD100000, D_801747D0[25]);
    GFX2(0xF5100000, 0x07010060);
    GFX2(0xE6000000, 0);
    GFX2(0xF3000000, 0x073FF080);
    GFX2(0xE7000000, 0);
    GFX2(0xF5102000, 0x00010060);
    GFX2(0xF2000000, 0x000FC03C);
    GFX2(0xFD900000, D_801747D0[26]);
    GFX2(0xF5900100, 0x07010060);
    GFX2(0xE6000000, 0);
    GFX2(0xF3000000, 0x070FF200);
    GFX2(0xE7000000, 0);
    GFX2(0xF5800900, 0x01010060);
    GFX2(0xF2000000, 0x010FC03C);
    func_80056B80(D_8017C7F0 + D_8017C118 * 128 + idx * 64, t->p0.x - cam->p.x, t->p0.y - cam->p.y, t->p0.z - cam->p.z);
    GFX2(0xDA380003, D_8017C7F0 + D_8017C118++ * 128 + idx * 64);
    GFX2(0x01020040, t->f4);
    GFX2(0xDE000000, D_8015CFD8);
    GFX2(0x01020040, t->f4 + 28);
    GFX2(0xDE000000, D_8015CFD8);
    GFX2(0x01008010, t->f4 + 56);
    GFX2(0xDE000000, D_8015D088);
    func_80056B80(D_8017C7F0 + D_8017C118 * 128 + idx * 64, t->p1.x - cam->p.x, t->p1.y - cam->p.y, t->p1.z - cam->p.z);
    GFX2(0xDA380003, D_8017C7F0 + D_8017C118++ * 128 + idx * 64);
    GFX2(0x01020040, t->f4);
    GFX2(0xDE000000, D_8015CFD8);
    GFX2(0x01020040, t->f4 + 28);
    GFX2(0xDE000000, D_8015CFD8);
    GFX2(0x01008010, t->f4 + 56);
    GFX2(0xDE000000, D_8015D088);
    GFX2(0xDF000000, 0);
}
