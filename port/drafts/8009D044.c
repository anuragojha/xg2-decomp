/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[4][4]; } MT;
typedef struct { s16 ob[3]; u16 flag; s16 tc[2]; u8 cn[4]; } Vtx;
typedef struct { V3 a; V3 b; V3 c; u8 pad24[0xB4 - 0x24]; s32 fB4; } CM;
typedef struct { V3 p; u8 col[3]; u8 padF; u16 ang; u16 pad12; u16 size; u16 pad16; u8 on; u8 alpha; s16 t; } PT;
typedef struct {
    u8 pad0[0xC]; V3 pos; Gfx *P32 dl; u8 pad1C[0x24 - 0x1C]; PT pt[8]; u8 pad104[0x108 - 0x104]; V3 scl;
    u8 pad114[0x120 - 0x114]; V3 dir; u8 c0[3]; u8 am; u8 c1[3]; u8 pad133[0x138 - 0x133]; u16 tx; u16 ty;
} SO;
extern Gfx *P32 D_80178690;
extern u8 D_80093A98[], D_800B3230[];
extern s32 D_800B3228, D_800B2A20;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
void func_80056E5C(MT *, f32, f32, f32);
void func_80056850(f32 *m, f32 a);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80056C2C(f32 *mf, s32 *m, f32 x, f32 y, f32 z);
void func_80057B74(f32 *a, f32 *b, f32 *o);
void func_80056788(f32 *x, f32 *y, f32 *z);
s16 func_8007B768(PC_DECL_AS(u16, s32));
s16 func_80079F28(PC_DECL_AS(u16, s32));
s32 func_800589DC(s32 a0, s32 a1, s32 a2);
#define RAW(w0_, w1_) { Gfx *_g = D_80178690++; _g->w0 = (w0_); _g->w1 = (w1_); }

void func_8009D044(CM * P32 cm, SO * P32 o_A, s32 vp) { SO *o = o_A;
    f32 k86_1;
    s32 k84_1;
    MT m2;
    MT m1;
    MT m3;
    MT m4;
    V3 fwd;
    V3 up;
    V3 r;
    V3 a;
    V3 b;
    Vtx *base;
    Vtx *v;
    MT *m;
    PT *p;
    f32 s, c;
    f32 c_95;
    f32 s_95;
    s32 i, mn;

    base = (Vtx *)D_80178690;
    D_80178690 = (Gfx *)(base + 32);
    o->dl = D_80178690;
    RAW(0xDE000000, (u32)D_80093A98);
    RAW(0xDE000000, (u32)D_800B3230);
    v = base;
    if (D_800B3228 != 0) {
        RAW(0xE200001C, 0xC8104B50);
    } else {
        RAW(0xE200001C, 0xC8104340);
    }
    func_80056E5C(&m1, o->scl.x, o->scl.y, o->scl.z);
    if (D_800B2A20 != 0) {
        fwd.x = 0.0f;
        fwd.y = 0.0f;
        up.x = 0.0f;
        up.z = 0.0f;
        fwd.z = 1.0f;
        up.y = 1.0f;
        func_80056850(&m2, 90.0f);
        func_80058294(&m3, o->dir.x, o->dir.y, o->dir.z, o->pos.x - cm->a.x, o->pos.y - cm->a.y, o->pos.z - cm->a.z);
        func_80056EA8(&m2, &m3, &m4);
        func_80056EA8(&m4, &m1, &m3);
        m = &m3;
    } else {
        fwd.x = cm->b.x - cm->a.x;
        fwd.y = cm->b.y - cm->a.y;
        fwd.z = cm->b.z - cm->a.z;
        up.x = cm->c.x;
        up.y = cm->c.y;
        up.z = cm->c.z;
        m = &m1;
    }
    func_80056C2C(m, D_8017C7F0 + D_8017C118 * 128 + vp * 64, o->pos.x - cm->a.x, o->pos.y - cm->a.y, o->pos.z - cm->a.z);
    RAW(0xDA380003, (u32)(D_8017C7F0 + D_8017C118++ * 128 + vp * 64));
    func_80057B74(&up, &fwd, &r);
    func_80057B74(&fwd, &r, &up);
    func_80056788(&r.x, &r.y, &r.z);
    func_80056788(&up.x, &up.y, &up.z);
    k84_1 = 4;
    k86_1 = 3.0517578e-05f;
    for (i = 0; i < 8; i++) {
        p = &o->pt[i];
        if (p->on == 0) {
            v += k84_1;
            continue;
        }
        s_95 = func_8007B768(PC_NUM_AS(u16, p->ang));
        c_95 = func_80079F28(PC_NUM_AS(u16, p->ang));
        a.x = (r.x * s_95 + up.x * c_95) * (p->size * k86_1);
        a.y = (r.y * s_95 + up.y * c_95) * (p->size * k86_1);
        a.z = (r.z * s_95 + up.z * c_95) * (p->size * k86_1);
        s = func_8007B768(PC_NUM_AS(u16, p->ang + 0x4000));
        c = func_80079F28(PC_NUM_AS(u16, p->ang + 0x4000));
        b.x = (r.x * s + up.x * c) * (p->size * k86_1);
        b.y = (r.y * s + up.y * c) * (p->size * k86_1);
        b.z = (r.z * s + up.z * c) * (p->size * k86_1);
        v->ob[0] = p->p.x + a.x;
        v->ob[1] = p->p.y + a.y;
        v->ob[2] = p->p.z + a.z;
        v->tc[0] = 0;
        v->tc[1] = 4096;
        v++;
        v->ob[0] = p->p.x + b.x;
        v->ob[2] = p->p.z + b.z;
        v->tc[0] = 0;
        v->ob[1] = p->p.y + b.y;
        v->tc[1] = 0;
        v++;
        v->ob[0] = p->p.x - a.x;
        v->ob[1] = p->p.y - a.y;
        v->tc[0] = 4096;
        v->ob[2] = p->p.z - a.z;
        v->tc[1] = 0;
        v++;
        v->ob[2] = p->p.z - b.z;
        v->ob[1] = p->p.y - b.y;
        v->tc[0] = 4096;
        v->ob[0] = p->p.x - b.x;
        v->tc[1] = 4096;
        v++;
        p->col[0] = func_800589DC(o->c0[0], o->c1[0], p->t);
        p->col[1] = func_800589DC(o->c0[1], o->c1[1], p->t);
        p->col[2] = func_800589DC(o->c0[2], o->c1[2], p->t);
    }
    RAW(0xF2000000 | ((o->tx & 0xFFF) << 12) | (o->ty & 0xFFF), 0x0107C07C);
    RAW(0x01020040, (u32)base);
    { __typeof__(&o->pt[0]) _p1 = &o->pt[0]; for (i = 0; i < 8; i++, _p1++) {
        if (_p1->on != 0) {
            RAW(0xE7000000, 0);
            RAW(0xFA000000, (_p1->col[0] << 24) | (_p1->col[1] << 16) | (_p1->col[2] << 8) | ((_p1->alpha * o->am / 255) & 0xFF));
            RAW(0x06000000 | (((i * 8) & 0xFF) << 16) | (((i * 8 + 2) & 0xFF) << 8) | ((i * 8 + 4) & 0xFF), (((i * 8) & 0xFF) << 16) | (((i * 8 + 4) & 0xFF) << 8) | ((i * 8 + 6) & 0xFF));
        }
    } }
    mn = 995 - (995 - cm->fB4) / 16;
    RAW(0xDB080000, ((128000 / (1000 - mn)) << 16) | (((500 - mn) * 256 / (1000 - mn)) & 0xFFFF));
    RAW(0xE7000000, 0);
    RAW(0xDF000000, 0);
}
