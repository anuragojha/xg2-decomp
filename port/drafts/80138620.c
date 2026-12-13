/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z; } V3;
typedef struct { s16 x, y, z; u16 flag; s16 s, t; u8 r, g, b, a; } Vtx;
typedef struct { V3 eye; V3 at; V3 up; } CAM;
typedef struct { s16 f0, idx; u8 pad4[4]; V3 a[2]; V3 b[2]; V3 c[2]; V3 d[2]; u8 pad68[0x20]; } TP;
typedef struct { u8 pad0[0xDC]; V3 fDC; u8 padE8[0xC]; V3 fF4; u8 pad100[0x334 - 0x100]; V3 f334; u8 pad340[0x3B0 - 0x340]; TP trk; u8 pad438[0x558 - 0x438]; s32 f558; u8 pad55C[0xC]; void *P32 f568; } EL;
typedef struct { V3 pos; s32 age; } SEG;
typedef struct { u8 pad0[0xC]; V3 pos; Gfx *P32 dl; u8 pad1C[8]; EL *P32 pl; u8 pad28[0xC]; u8 r, g, b, f37; u8 pad38; u8 head; u8 pad3A[2]; s32 f3C; s32 f40; f32 f44; u8 pad48[0x38]; SEG seg[8]; } TR;
extern Gfx *P32 D_80178690;
extern s32 D_8017C118, D_80091E74;
extern u8 *P32 D_8017C7F0;
extern u8 D_80093A98[], D_8015BCA8[], D_8015BBB0[], D_80181EB0[];
extern u32 D_8016BE38, D_8016BE3C, D_8016BE40;
void func_80056E5C(MT *, f32, f32, f32);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80056C2C(f32 *mf, s32 *m, f32 x, f32 y, f32 z);
void func_800567DC(f32 *x, f32 *y, f32 *z);
void func_80057B74(f32 *a, f32 *b, f32 *o);
void func_80056788(f32 *x, f32 *y, f32 *z);
#ifdef TARGET_PC
/* 60 fps: the trail's vertices are written here each frame: tag them (per trail) so the renderer blends them with
   last frame's (port/src/interp.cpp) */
void xg2_trail_tag(void *v, s32 n, void *id);
void xg2_mtx_id(void *id, void *view, s32 far); /* the next matrix is this trail's (its glow) */
#endif

void func_80138620(CAM * P32 cam, TR * P32 t, s32 buf) {
    TR *o;
    V3 d;
    V3 u;
    V3 c;
    V3 n1;
    V3 n2;
    V3 x;
    MT ms;
    MT ml;
    MT mm;
    EL *p;
    s32 k;
    Vtx *vtx;
    s32 a;
    s32 b;
    s32 sel;
    Vtx *q;
    Vtx *v;
    u8 *mtx;
    f32 f;
    f32 w;
    s32 i;
    s32 j;
    s32 n;
    s32 side;
    s32 col;
    s32 last;
    SEG *s;

    o = t;

    p = o->pl;
    k = 255 - p->f558;
    a = k * o->f3C / 255;
    sel = p->f568 != cam;
    b = k * o->f40 / 255;
    if (a <= 0 || o->seg[o->head].age < 0) {
        Gfx *g = D_80178690;
        D_80178690 = g + 1;
        o->dl = g;
        g->w0 = 0xDF000000;
        g->w1 = 0;
        return;
    }
    vtx = (Vtx *)D_80178690;
    if (sel != 0) {
        D_80178690 = (Gfx *)(vtx + 4);
    } else {
        D_80178690 = (Gfx *)(vtx + 16);
    }
    if (o->f37 != 0) {
        q = (Vtx *)D_80178690;
        D_80178690 = (Gfx *)(q + 4);
    } else {
        q = 0;
    }
    t->dl = D_80178690;
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093A98; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015BCA8; }
    d = o->pos;
    if (o->f37 != 0) {
        func_80056E5C(&ms, 12.0f, 1.5f, 1.0f);
    } else {
        func_80056E5C(&ms, o->f44 + 1.2f, 2.0f * o->f44 + 1.2f, 1.0f);
    }
    func_80058294(&ml, cam->eye.x - cam->at.x, cam->eye.y - cam->at.y, cam->eye.z - cam->at.z, d.x - cam->eye.x, d.y - cam->eye.y, d.z - cam->eye.z);
    func_80056EA8(&ms, &ml, &mm);
#ifdef TARGET_PC
    xg2_mtx_id(t, cam, 2000);
#endif
    func_80056C2C(&mm, D_8017C7F0 + D_8017C118 * 128 + buf * 64, d.x - cam->eye.x, d.y - cam->eye.y, d.z - cam->eye.z);
    { Gfx *g = D_80178690++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + buf * 64); }
    if (o->f37 != 0) {
        Gfx *g = D_80178690++;
        g->w0 = 0xFA000000;
        g->w1 = ((b / 4) & 0xFF) | 0xFF000000;
    } else {
        Gfx *g = D_80178690++;
        g->w0 = 0xFA000000;
        f = o->f44 * 255.0f;
        { u32 cr = (u32)((f <= o->r) ? o->r : f); g->w1 = (cr << 24) | (((u32)(o->g * (1.0f - o->f44)) & 0xFF) << 16) | (((u32)(o->b * (1.0f - o->f44)) & 0xFF) << 8) | ((a * 3 / 4) & 0xFF); }
    }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015BBB0; }
    { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
    n1 = p->fF4;
    n2 = p->fDC;
    func_800567DC(&n1.x, &n1.y, &n1.z);
    func_800567DC(&n2.x, &n2.y, &n2.z);
    f = n1.x * n2.x + n1.y * n2.y + n1.z * n2.z;
    if (!(f >= 0.0f)) {
        f = 0.0f;
    }
    a = a * f;
    if (o->f37 == 0) {
        a = a * (1.0f - o->f44);
    }
    if (a > 0) {
        i = o->head;
        n = 0;
        if (o->seg[i].age >= 0) {
            do {
                j = i - 1;
                s = &o->seg[i];
                if (j < 0) {
                    j = 7;
                }
                side = 0;
                if (sel == 0 || i == o->head || j == o->head || o->seg[j].age < 0) {
                    do {
                        if (sel != 0) {
                            w = 6.0f;
                            if (o->f37 != 0) {
                                w = 10.0f;
                            }
                        } else {
                            if (s->age < 3) {
                                w = s->age * 0.5f;
                            } else {
                                w = (8 - s->age) * 0.2f;
                            }
                            if (o->f37 != 0) {
                                w = w * 20.0f + 0.5f;
                            } else {
                                w = w * 6.0f + 0.75f;
                            }
                        }
                        if (side != 0) {
                            w = -w;
                        }
                        x.x = s->pos.x - cam->eye.x;
                        x.y = s->pos.y - cam->eye.y;
                        x.z = s->pos.z - cam->eye.z;
                        func_80057B74(&x, &p->f334, &c);
                        func_800567DC(&c.x, &c.y, &c.z);
                        vtx[n].x = (s->pos.x - cam->eye.x) + c.x * w;
                        vtx[n].y = (s->pos.y - cam->eye.y) + c.y * w;
                        vtx[n].t = side << 9;
                        vtx[n].z = (s->pos.z - cam->eye.z) + c.z * w;
                        vtx[n].s = (s->age << 13) / 7;
                        if (sel != 0) {
                            col = 0;
                            if (s->age < 2) {
                                col = 160;
                            }
                        } else {
                            col = 255;
                            if (s->age >= 2) {
                                col = (s->age == 2) << 7;
                            }
                        }
                        vtx[n].r = col;
                        vtx[n].g = col;
                        vtx[n].b = col;
                        vtx[n].a = 255;
                        side++;
                        n++;
                    } while (side < 2);
                }
                i = j;
            } while (i != o->head && o->seg[i].age >= 0);
        }
        if (n >= 4) {
#ifdef TARGET_PC
            xg2_trail_tag(vtx, n, t);
#endif
            { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093A98; }
            { Gfx *g = D_80178690++; g->w0 = 0xE200001C; g->w1 = 0x00504A50; }
            { Gfx *g = D_80178690++; g->w0 = 0xFC621620; g->w1 = 0x3FFDFFF8; }
            { Gfx *g = D_80178690++; g->w0 = 0xE3001001; g->w1 = 0; }
            { Gfx *g = D_80178690++; g->w0 = 0xD7000002; g->w1 = 0x80008000; }
            { Gfx *g = D_80178690++; g->w0 = 0xFD900000; g->w1 = D_8016BE38; }
            { Gfx *g = D_80178690++; g->w0 = 0xF5900000; g->w1 = 0x0708C270; }
            { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
            { Gfx *g = D_80178690++; g->w0 = 0xF3000000; g->w1 = 0x071FF080; }
            { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
            { Gfx *g = D_80178690++; g->w0 = 0xF5882000; g->w1 = 0x0008C270; }
            { Gfx *g = D_80178690++; g->w0 = 0xF2000000; g->w1 = 0x001FC01C; }
            { Gfx *g = D_80178690++; g->w0 = 0xFD100000; g->w1 = D_8016BE3C; }
            { Gfx *g = D_80178690++; g->w0 = 0xF5100100; g->w1 = 0x0700C070; }
            { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
            { Gfx *g = D_80178690++; g->w0 = 0xF3000000; g->w1 = 0x073FF040; }
            { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
            { Gfx *g = D_80178690++; g->w0 = 0xF5104100; g->w1 = 0x0100C070; }
            /* two tile sizes, as on the N64: tile 1's size, then its time-scrolled origin (the draft merged them) */
            { Gfx *g = D_80178690++; g->w0 = 0xF2000000; g->w1 = 0x011FC01C; }
            { Gfx *g = D_80178690++; g->w0 = 0xF2000000 | (((D_80091E74 * 16) & 0xFFF) << 12); g->w1 = 0x01000000; }
            if (o->f37 != 0) {
                Gfx *g = D_80178690++;
                g->w0 = 0xFA000000;
                g->w1 = (a & 0xFF) | 0xFF000000;
            } else {
                Gfx *g = D_80178690++;
                g->w0 = 0xFA000000;
                f = o->f44 * 255.0f;
                { u32 cr = (u32)((f <= o->r) ? o->r : f); g->w1 = (cr << 24) | (((u32)(o->g * (1.0f - o->f44)) & 0xFF) << 16) | (((u32)(o->b * (1.0f - o->f44)) & 0xFF) << 8) | ((a * 3 / 4) & 0xFF); }
            }
            { Gfx *g = D_80178690++; g->w0 = 0xDA380003; g->w1 = (u32)D_80181EB0; }
            { Gfx *g = D_80178690++; g->w0 = 0x01000000 | ((n & 0xFF) << 12) | ((n & 0x7F) * 2); g->w1 = (u32)vtx; }
            last = 255;
            i = o->head;
            for (side = 0; side < n; side += 2) {
                if (o->seg[i].age == last + 1) {
                    Gfx *g = D_80178690++;
                    do {
                        g->w0 = 0x06000000 | ((((side - 2) * 2) & 0xFF) << 16) | ((((side - 1) * 2) & 0xFF) << 8) | ((side * 2) & 0xFF);
                        g->w1 = ((((side - 1) * 2) & 0xFF) << 16) | (((side * 2) & 0xFF) << 8) | (((side + 1) * 2) & 0xFF);
                    } while (0);
                }
                last = o->seg[i].age;
                i--;
                if (i < 0) {
                    i = 7;
                }
            }
            { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
            if (o->f37 != 0) {
                d.x = o->pos.x - cam->eye.x;
                d.y = o->pos.y - cam->eye.y;
                d.z = o->pos.z - cam->eye.z;
                u.x = -cam->up.x;
                u.y = -cam->up.y;
                u.z = -cam->up.z;
                func_80056788(&u.x, &u.y, &u.z);
                u.x *= 24.0f;
                u.y *= 24.0f;
                u.z *= 24.0f;
                n1.x = d.x - u.x;
                n1.y = d.y - u.y;
                n1.z = d.z - u.z;
                n2 = p->trk.b[p->trk.idx];
                func_800567DC(&n1.x, &n1.y, &n1.z);
                func_800567DC(&n2.x, &n2.y, &n2.z);
                func_80057B74(&n1, &n2, &x);
                func_800567DC(&x.x, &x.y, &x.z);
                q[0].x = d.x;
                q[0].y = d.y;
                q[0].z = d.z;
                q[0].s = 0;
                q[0].t = 0;
                q[1].x = u.x;
                q[1].y = u.y;
                q[1].z = u.z;
                q[1].s = 0x2000;
                q[1].t = 0;
                q[2].x = u.x + x.x * b * 0.5f;
                q[2].y = u.y + x.y * b * 0.5f;
                q[2].z = u.z + x.z * b * 0.5f;
                q[2].s = 0x2000;
                q[2].t = 0x200;
                q[3].x = u.x - x.x * b * 0.5f;
                q[3].y = u.y - x.y * b * 0.5f;
                q[3].z = u.z - x.z * b * 0.5f;
                q[3].t = 0x200;
                q[3].s = 0x2000;
#ifdef TARGET_PC
                xg2_trail_tag(q, 4, (u8 *)t + 1);
#endif
                { Gfx *g = D_80178690++; g->w0 = 0xFD900000; g->w1 = D_8016BE40; }
                { Gfx *g = D_80178690++; g->w0 = 0xF5900000; g->w1 = 0x0708C270; }
                { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
                { Gfx *g = D_80178690++; g->w0 = 0xF3000000; g->w1 = 0x071FF080; }
                { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
                { Gfx *g = D_80178690++; g->w0 = 0xF5882000; g->w1 = 0x0008C270; }
                { Gfx *g = D_80178690++; g->w0 = 0xF2000000; g->w1 = 0x001FC01C; }
                { Gfx *g = D_80178690++; g->w0 = 0xE200001C; g->w1 = 0x00504A50; }
                { Gfx *g = D_80178690++; g->w0 = 0xFC2197FF; g->w1 = 0xFFFFFE38; }
                { Gfx *g = D_80178690++; g->w0 = 0xFA000000; g->w1 = ((b * 3 / 4) & 0xFF) | 0xFF000000; }
                { Gfx *g = D_80178690++; g->w0 = 0x01004008; g->w1 = (u32)q; }
                { Gfx *g = D_80178690++; g->w0 = 0x06000204; g->w1 = 0x00000206; }
                { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
            }
        }
    }
    { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
}
