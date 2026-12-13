/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[4][4]; } MT;
typedef struct { u8 pad0[0x3B2]; s16 f3B2; u8 pad3B4[0x3D0 - 0x3B4]; V3 f3D0[1]; } RC;
typedef struct { V3 a; V3 b; V3 up; u8 pad24[0xB0 - 0x24]; s32 fB0; u8 padB4[0xD0 - 0xB4]; RC *P32 fD0; u8 padD4[0x1E0 - 0xD4]; s32 f1E0; } PL;
typedef struct { f32 f0; s32 f4; s32 f8; V3 pos; f32 dir[3]; u8 pad24[0x3C - 0x24]; } PT;
typedef struct { u8 pad0[0xC]; V3 pos; u8 pad18[0x24 - 0x18]; s32 f24; s32 f28; u8 pad2C[0x44 - 0x2C]; PT parts[12]; } EF;
typedef struct { u8 v[4][16]; } VQ;
extern Gfx *P32 D_80173CC0;
extern u8 *P32 D_8016B690[4];
extern Gfx D_80093A98[];
extern s32 D_8017C118, D_80091E74;
extern u8 *P32 D_8017C7F0;
extern VQ D_8015D178[];
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80057B74(f32 *a, f32 *b, f32 *o);
void func_80056E5C(MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80056C2C(f32 *mf, s32 *m, f32 x, f32 y, f32 z);
#ifdef TARGET_PC
void xg2_mtx_id(void *id, void *view, s32 far); /* port/src/interp.cpp: the next matrix is this particle's */
#endif
#define RAW(w0_, w1_) { Gfx *_g = D_80173CC0++; _g->w0 = (w0_); _g->w1 = (w1_); }
#define gSPDisplayList(pkt, dl) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDE000000; _g->w1 = (u32)(dl); }
#define gSPMatrix(pkt, m, p) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDA380000 | (p); _g->w1 = (u32)(m); }

void func_8012E408(PL * P32 pl, EF * P32 ef, s32 vp) {
    s32 *g107_1;
    Gfx *P32 *g105_3;
    Gfx *P32 *gp10;
    s32 *gp1;
    MT unused;
    MT ms;
    MT mt;
    MT m0;
    MT m1;
    V3 d;
    V3 up;
    V3 c;
    V3 e;
    MT *mp;
    MT *src;
    u8 *tex;
    PT *p;
    V3 *n;
    s32 i;
    s32 fr;
    f32 r;
    f32 d2;

    r = pl->fB0;
    if (pl->fD0 == 0 || pl->f1E0 != 0) {
        return;
    }
    switch ((u32)ef->f28) {
    case 0:
        tex = D_8016B690[0];
        break;
    case 1:
        tex = D_8016B690[1];
        break;
    case 2:
        tex = D_8016B690[2];
        break;
    case 3:
        tex = D_8016B690[3];
        break;
    default:
        return;
    }
    d.x = pl->b.x - pl->a.x;
    d.y = pl->b.y - pl->a.y;
    d.z = pl->b.z - pl->a.z;
    up.x = pl->up.x;
    up.y = pl->up.y;
    up.z = pl->up.z;
    e.x = pl->a.x - ef->pos.x;
    e.y = pl->a.y - ef->pos.y;
    e.z = pl->a.z - ef->pos.z;
    d2 = e.x * e.x + e.y * e.y + e.z * e.z;
    if (!(d2 < r * r * 5.0f)) {
        return;
    }
    if (!(e.x * d.x + e.y * d.y + e.z * d.z < 0.0f)) {
        return;
    }
    if (d2 < r * r * 1.5f) {
        gSPDisplayList(D_80173CC0++, D_80093A98);
        RAW(0xFCFFFFFF, 0xFFFCF238);
        RAW(0xFD500000, (u32)tex);
        RAW(0xF5500000, 0x07080200);
        RAW(0xE6000000, 0);
        RAW(0xF3000000, 0x073BF0AB);
        RAW(0xE7000000, 0);
        RAW(0xF5401800, 0x00080200);
        RAW(0xF2000000, 0x002FC04C);
        RAW(0xFD100000, (u32)(tex + 1920));
        RAW(0xE8000000, 0);
        RAW(0xF5000100, 0x07000000);
        RAW(0xE6000000, 0);
        RAW(0xF0000000, 0x0703C000);
        RAW(0xE7000000, 0);
        n = &pl->fD0->f3D0[pl->fD0->f3B2];
        func_80058294(&m0, d.x, d.y, d.z, -n->x, -n->y, -n->z);
        func_80058294(&m1, -d.x, -d.y, -d.z, -n->x, -n->y, -n->z);
        mp = &m0;
        if (ef->f28 == 0) {
            mp = &m1;
            g105_3 = &D_80173CC0;
        } else {
            g105_3 = &D_80173CC0;
        }
        g107_1 = &D_80091E74;
        for (i = 0; i < 12; i++) {
            gp1 = &(*g107_1);
            p = &ef->parts[i];
            if (!(0.0f < p->f0)) {
                continue;
            }
            e.x = p->pos.x - pl->a.x;
            e.y = p->pos.y - pl->a.y;
            e.z = p->pos.z - pl->a.z;
#ifdef TARGET_PC
            xg2_mtx_id(p, pl, 450);
#endif
            if (ef->f28 == 2) {
                fr = p->f8 / 4;
                if (fr < 0) {
                    fr = 0;
                }
            } else if (ef->f28 == 3) {
                fr = ((*gp1) / 2 + i) & 7;
            } else {
                fr = ((s32)p->f0 / 3) & 7;
            }
            if (ef->f28 != 0) {
                func_80057B74(&e, &up, &c);
                mp = (c.x * p->dir[0] + c.y * p->dir[1] + c.z * p->dir[2] < 0.0f) ? &m0 : &m1;
                gp10 = &(*g105_3);
            } else {
                gp10 = &(*g105_3);
            }
            if (ef->f28 == 2) {
                func_80056E5C(&ms, 2.0f, 2.0f, 2.0f);
                func_80056EA8(mp, &ms, &mt);
                func_80056C2C(&mt, D_8017C7F0 + D_8017C118 * 128 + vp * 64, e.x, e.y, e.z);
            } else if (ef->f28 == 3) {
                func_80056E5C(&ms, 1.25f, 1.25f, 1.25f);
                func_80056EA8(mp, &ms, &mt);
                func_80056C2C(&mt, D_8017C7F0 + D_8017C118 * 128 + vp * 64, e.x, e.y, e.z);
            } else {
                func_80056C2C(mp, D_8017C7F0 + D_8017C118 * 128 + vp * 64, e.x, e.y, e.z);
            }
            do {
                gSPMatrix((*gp10)++, D_8017C7F0 + D_8017C118++ * 128 + vp * 64, 3);
                RAW(0x01004008, (u32)&D_8015D178[fr]);
            } while (0);
            RAW(0x06000204, 0x406);
        }
        RAW(0xE7000000, 0);
    }
    if ((ef->f28 != 2 && ef->f28 != 3) || d2 < r * r * 2.0f) {
        ef->f24 = D_80091E74;
    }
}
