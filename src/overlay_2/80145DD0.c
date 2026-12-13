/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { s16 x, y, z; u16 flag; s16 s, t; u8 c[4]; } Vtx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z; } V3;
typedef struct { V3 p; V3 f0C; V3 up; } CAM;
typedef struct { V3 p; s16 alive; u8 pad[6]; } TP;
typedef struct { u8 pad[0x398]; V3 vel; u8 pad3A4[0x568 - 0x3A4]; CAM *P32 f568; u8 pad56C[0x588 - 0x56C]; s32 f588; } PL;
typedef struct { u8 pad[0x164]; f32 f164; } XO;
typedef struct {
    PL *P32 owner;
    XO *P32 f4;
    TP pts[30];
    u8 pad260[0x26C - 0x260];
    V3 org;
    s32 f278;
    s32 mode;
    s32 head;
    s32 f284;
    s32 f288;
    s32 f28C;
    s32 f290;
    u8 pad294[0x2A4 - 0x294];
    Vtx *P32 f2A4;
} TR;
extern Gfx *P32 D_80178690;
extern s32 D_8017C118, D_80091E74;
extern u8 *P32 D_8017C7F0;
extern u8 D_80093A98[], D_80160400[];
f32 sqrtf(f32);
f32 func_80058A00(f32 a, f32 b, f32 t);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_800576FC(f32 *m, f32 *v, f32 *o);
s16 func_8007B768(s32);
s16 func_80079F28(s32);
void func_80056B80(u32 *m, f32 x, f32 y, f32 z);

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define __gsSP1Triangle_w1(v0, v1, v2) (_SHIFTL((v0) * 2, 16, 8) | _SHIFTL((v1) * 2, 8, 8) | _SHIFTL((v2) * 2, 0, 8))
#define __gsSP1Triangle_w1f(v0, v1, v2, flag) (((flag) == 0) ? __gsSP1Triangle_w1(v0, v1, v2) : ((flag) == 1) ? __gsSP1Triangle_w1(v1, v2, v0) : __gsSP1Triangle_w1(v2, v0, v1))
#define gSP2Triangles(pkt, v00, v01, v02, flag0, v10, v11, v12, flag1) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (_SHIFTL(0x06, 24, 8) | __gsSP1Triangle_w1f(v00, v01, v02, flag0)); _g->w1 = __gsSP1Triangle_w1f(v10, v11, v12, flag1); }
#define gSPVertex(pkt, v, n, v0) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0x01, 24, 8) | _SHIFTL((n), 12, 8) | _SHIFTL((v0) + (n), 1, 7); _g->w1 = (u32)(v); }
#define gDPPipeSync(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xE7000000; _g->w1 = 0; }
#define gDPSetPrimColor(pkt, m, l, r, g, b, a) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (_SHIFTL(0xFA, 24, 8) | _SHIFTL(m, 8, 8) | _SHIFTL(l, 0, 8)); _g->w1 = (_SHIFTL(r, 24, 8) | _SHIFTL(g, 16, 8) | _SHIFTL(b, 8, 8) | _SHIFTL(a, 0, 8)); }

void func_80145DD0(CAM * P32 cam, Vtx * P32 v, s32 idx) {
    s32 k160_7;
    TR *t;
    V3 cur;
    V3 tmp;
    V3 r;
    V3 u;
    V3 A;
    V3 B;
    V3 pts[30];
    V3 d;
    MT mt;
    PL *p;
    Vtx *vtx;
    TP *e;
    f32 spd, step, acc, rem, sn, cs, w, top, dw, al, da;
    s32 n, h, k, done, prev, j, m, cnt, ang;
    u8 cr, cg, cb;

    t = (TR *)v;

    p = t->owner;
    if (p != 0) {
        if (p->f588 == 5) {
            spd = 0.0f;
        } else {
            spd = sqrtf(p->vel.x * p->vel.x + p->vel.y * p->vel.y + p->vel.z * p->vel.z);
        }
    } else {
        spd = t->f4->f164;
    }
    if (spd < 0.0f) {
        spd = 0.0f;
    }
    if (40.0f < spd) {
        spd = 40.0f;
    }
    n = 1;
    step = func_80058A00(5.0f, 0.1f, spd * 102.4f);
    acc = step;
    rem = step;
    cur.x = 0.0f;
    cur.y = 0.0f;
    cur.z = 0.0f;
    pts[0] = cur;
    h = t->head;
    k = 0;
    if (t->mode == 2) {
        h++;
        if (h >= 30) {
            h = 0;
        }
    }
    e = &t->pts[h];
    done = 0;
    d.x = e->p.x - t->org.x;
    d.y = e->p.y - t->org.y;
    d.z = e->p.z - t->org.z;
    for (;;) {
        while (1.0f <= rem) {
            cur.x = e->p.x - t->org.x;
            cur.y = e->p.y - t->org.y;
            cur.z = e->p.z - t->org.z;
            prev = h;
            h++;
            rem -= 1.0f;
            if (h >= 30) {
                h = 0;
            }
            e = &t->pts[h];
            k++;
            if (e->alive == 0 || k >= 30) {
                done = 1;
                break;
            }
            d.x = e->p.x - t->pts[prev].p.x;
            d.y = e->p.y - t->pts[prev].p.y;
            d.z = e->p.z - t->pts[prev].p.z;
        }
        if (done) {
            break;
        }
        pts[n].x = cur.x + d.x * rem;
        pts[n].y = cur.y + d.y * rem;
        pts[n].z = cur.z + d.z * rem;
        rem += acc;
        n++;
        acc += step;
        if (n >= 30) {
            break;
        }
    }
    vtx = (Vtx *)D_80178690;
    ((TR *)v)->f2A4 = vtx + n * 4;
    D_80178690 = (Gfx *)(vtx + n * 4);
    func_80058294(&mt, cam->f0C.x - cam->p.x, cam->f0C.y - cam->p.y, cam->f0C.z - cam->p.z, cam->up.x, cam->up.y, cam->up.z);
    tmp.x = 1.0f;
    tmp.y = 0.0f;
    tmp.z = 0.0f;
    func_800576FC(&mt, &tmp, &r);
    tmp.x = 0.0f;
    tmp.y = 1.0f;
    func_800576FC(&mt, &tmp, &u);
    ang = ((D_80091E74 * 4) % 360) * 182;
    ang = (ang * t->f28C) & 0xFFF8;
    sn = func_8007B768(ang) * 3.0517578125e-05f;
    cs = func_80079F28(ang) * 3.0517578125e-05f;
    cur = t->org;
    w = 5.0f;
    v = vtx;
    if (t->owner != 0) {
        top = 280.0f;
        dw = top / n;
    } else {
        top = 140.0f;
        dw = top / n;
    }
    h = 0;
    for (j = 0; j < n; j++) {
        tmp.x = r.x * cs + u.x * sn;
        tmp.y = r.y * cs + u.y * sn;
        tmp.z = r.z * cs + u.z * sn;
        u.x = u.x * cs - r.x * sn;
        u.y = u.y * cs - r.y * sn;
        u.z = u.z * cs - r.z * sn;
        r = tmp;
        A.x = r.x * w + u.x * w;
        A.y = r.y * w + u.y * w;
        A.z = r.z * w + u.z * w;
        B.x = r.x * w - u.x * w;
        B.y = r.y * w - u.y * w;
        B.z = r.z * w - u.z * w;
        tmp = pts[h];
        v->x = tmp.x - A.x;
        v->y = tmp.y - A.y;
        v->z = tmp.z - A.z;
        v->s = 0;
        v->t = 0;
        v++;
        v->x = tmp.x + A.x;
        v->y = tmp.y + A.y;
        v->z = tmp.z + A.z;
        v->s = (4096);
        v->t = (4096);
        v++;
        v->x = tmp.x + B.x;
        v->y = tmp.y + B.y;
        v->z = tmp.z + B.z;
        v->s = (4096);
        v->t = 0;
        v++;
        v->x = tmp.x - B.x;
        v->y = tmp.y - B.y;
        v->z = tmp.z - B.z;
        v->s = 0;
        v->t = (4096);
        v++;
        h++;
        if (h >= 30) {
            h = 0;
        }
        w += dw;
    }
    func_80056B80(D_8017C7F0 + D_8017C118 * 128 + idx * 64, cur.x - cam->p.x, cur.y - cam->p.y, cur.z - cam->p.z);
    { Gfx *g = D_80178690++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + idx * 64); }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093A98; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_80160400; }
    { Gfx *g = D_80178690++; g->w0 = 0xF2000000 | ((t->f284 & 0xFFF) << 12) | (t->f288 & 0xFFF); g->w1 = 0x0107C07C; }
    if (t->f290 == 2) {
        al = t->f278;
        if (al < 192.0f) {
            da = t->f278 / n;
        } else {
            da = 192.0f / n;
        }
    } else {
        da = 192.0f / n;
        al = 255.0f;
    }
    n *= 4;
    if (t->owner != 0) {
        if (p->f588 == 4 || p->f588 == 5) {
            cb = 0;
            cg = 0;
            cr = 0;
        } else {
            if (p->f568 == cam) {
                al *= 0.5f;
                da *= 0.5f;
            }
            cb = 255;
            cg = 255;
            cr = 255;
        }
    } else {
        cr = 0;
        cb = 255;
        cg = 255;
    }
    while (n != 0) {
        if (n < 32) {
            m = n;
            gSPVertex(D_80178690++, vtx, m, 0);
            vtx += m;
            n = 0;
        } else {
            m = 32;
            n -= 32;
            gSPVertex(D_80178690++, vtx, 32, 0);
            vtx += 32;
        }
        for (j = 0; j < m; j += 4) {
            gDPPipeSync(D_80178690++);
            gDPSetPrimColor(D_80178690++, 0, 0, cr, cg, cb, (u32)al);
            al -= da;
            gSP2Triangles(D_80178690++, j, j + 1, j + 2, 0, j, j + 3, j + 1, 0);
        }
    }
    { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
}
