/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[4][4]; } MT;
typedef struct { s16 x, y, z; u16 flag; s16 s, t; u8 c[4]; } Vtx;
typedef struct { MT m; V3 f40; V3 f4C; V3 pos; u8 pad64[0xC]; V3 f70; f32 f7C, f80, f84; u8 pad88[0xC]; s16 slot[5]; s16 n; s16 kind; s16 state; s16 type; u8 padA6[0xC]; s16 group; } EN;
typedef struct { EN e[50]; u8 pad2328[0x26AE - 0x2328]; s16 active; } POOL;
typedef struct { V3 eye; V3 at; V3 up; u8 pad24[0xB0 - 0x24]; s32 fB0; } CAM;
extern POOL D_80168FC0;
extern Gfx *P32 D_80173CC0;
extern Vtx *P32 D_80178690;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
extern u8 D_80093A98[], D_8015AF30[], D_8015AF60[];
extern u8 *P32 D_80093B08;
extern u8 *P32 D_8015B8E0[], *P32 D_8015B8F8[], *P32 D_8015B8C8[], *P32 D_8015B840[], *P32 D_8015B880[];
extern u8 D_8015B858[], D_8015B86C[];
u8 *P32 func_80061A9C(u8 *d, s32 c, u32 n);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80056C2C(f32 *mf, s32 *m, f32 x, f32 y, f32 z);
void func_80056B80(u32 *m, f32 x, f32 y, f32 z);
void func_80056788(f32 *x, f32 *y, f32 *z);
void func_80057B74(f32 *a, f32 *b, f32 *o);
s16 func_8007B768(s32);
s16 func_80079F28(s32);
s16 func_80058940(s16);
void func_80056980(f32 *m, f32 a);
#ifdef TARGET_PC
extern s32 xg2_shot_lead; /* 8010B944 */
#endif

void func_8010C1EC(CAM * P32 cam, s32 buf) {
    u8 *P32 *gp569;
    s32 k168_44;
    s32 *gp551;
    s32 k164_44;
    s32 k117_12;
    MT a;
    MT b;
    MT c;
    V3 d;
    V3 fwd;
    V3 p;
    V3 side;
    V3 up;
    V3 off;
    s16 cnt[18];
    s16 used[6];
    s16 groups[6];
    s32 range;
    s32 range_c64;
    s32 step;
    s32 i;
    s32 g;
    s32 j;
    s32 ang;
    s32 out;
    EN *e;
    Vtx *v;
    f32 spread;
    f32 hw;
    f32 hh;
    s16 s;
    s16 co;

    s32 k;
#ifdef TARGET_PC
    /* 60 fps: shots move in pairs of ticks (8010B944); on the frame in between, draw the flying ones a tick
       further along (their velocity is at +0x64), and put the real positions back at the end */
    V3 xg2_real[50];
    for (i = 0; i < 50; i++) {
        e = &D_80168FC0.e[i];
        xg2_real[i] = e->pos;
        if (xg2_shot_lead != 0 && e->state == 1) {
            V3 *vel = (V3 *)((u8 *)e + 0x64);
            e->pos.x += vel->x * xg2_shot_lead;
            e->pos.y += vel->y * xg2_shot_lead;
            e->pos.z += vel->z * xg2_shot_lead;
        }
    }
#endif
    func_80061A9C(cnt, 0, 36);
    func_80061A9C(used, 0, 12);
    func_80061A9C(groups, 0, 12);
    range = cam->fB0 + 500;
    fwd.x = cam->at.x - cam->eye.x;
    fwd.y = cam->at.y - cam->eye.y;
    fwd.z = cam->at.z - cam->eye.z;
    if (D_80168FC0.active != 0) {
        func_80058294(&b, cam->at.x - cam->eye.x, cam->at.y - cam->eye.y, cam->at.z - cam->eye.z, cam->up.x, cam->up.y, cam->up.z);
        { Gfx *gg = D_80173CC0++; gg->w0 = 0xDE000000; gg->w1 = (u32)D_80093A98; }
        { Gfx *gg = D_80173CC0++; gg->w0 = 0xDE000000; gg->w1 = (u32)D_8015AF30; }
        for (i = 0; i < 50; i++) {
            if ((&D_80168FC0.e[i])->state == 1) {
                d.x = cam->eye.x - (&D_80168FC0.e[i])->pos.x;
                d.y = cam->eye.y - (&D_80168FC0.e[i])->pos.y;
                d.z = cam->eye.z - (&D_80168FC0.e[i])->pos.z;
                out = 0;
                if (range < d.x || d.x < -range || range < d.y || d.y < -range || range < d.z || d.z < -range) {
                    out = 1;
                }
                if (out != 0) {
                    (&D_80168FC0.e[i])->group = -1;
                } else if (!(!(d.x * fwd.x + d.y * fwd.y + d.z * fwd.z < 0.0f))) {
                    switch ((&D_80168FC0.e[i])->type) {
                    case 0:
                    case 6:
                        (&D_80168FC0.e[i])->group = 0;
                        groups[0]++;
                        break;
                    case 1:
                    case 7:
                        (&D_80168FC0.e[i])->group = 1;
                        groups[1]++;
                        break;
                    case 2:
                    case 8:
                    case 16:
                        (&D_80168FC0.e[i])->group = 2;
                        groups[2]++;
                        break;
                    case 3:
                        (&D_80168FC0.e[i])->group = 3;
                        groups[3]++;
                        break;
                    case 4:
                        (&D_80168FC0.e[i])->group = 4;
                        groups[4]++;
                        break;
                    case 5:
                    case 9:
                        (&D_80168FC0.e[i])->group = 5;
                        groups[5]++;
                        break;
                    }
                } else {
                    (&D_80168FC0.e[i])->group = -1;
                }
            }
        }
        k117_12 = 64;
        for (g = 0; g < 6; g++) {
            if (groups[g] != 0) {
                { Gfx *gg = D_80173CC0++; gg->w0 = 0xDE000000; gg->w1 = (u32)D_8015B8E0[g]; }
                for (i = 0; i < 50; i++) {
                    e = &D_80168FC0.e[i];
                    if (e->state == 1 && e->group == g) {
                        if (e->type != 3 && e->type != 4) {
                            func_80056EA8(&e->m, &b, &a);
                            func_80056C2C(&a, D_8017C7F0 + D_8017C118 * 128 + buf * k117_12, e->pos.x - cam->eye.x, e->pos.y - cam->eye.y, e->pos.z - cam->eye.z);
                        } else {
                            func_80056C2C(&e->m, D_8017C7F0 + D_8017C118 * 128 + buf * k117_12, e->pos.x - cam->eye.x, e->pos.y - cam->eye.y, e->pos.z - cam->eye.z);
                        }
                        { Gfx *gg = D_80173CC0++; gg->w0 = 0xDA380003; gg->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + buf * k117_12); }
                        { Gfx *gg = D_80173CC0++; gg->w0 = 0xDE000000; gg->w1 = (u32)D_8015B8F8[g]; }
                    }
                }
            }
        }
        for (g = 0; g < 6; g++) {
            if (groups[g] != 0) {
                { Gfx *gg = D_80173CC0++; gg->w0 = 0xDE000000; gg->w1 = (u32)D_8015B8C8[g]; }
                switch (g) {
                case 3:
                    spread = 25.0f;
                    step = 21845;
                    break;
                case 4:
                    spread = 30.0f;
                    step = 13107;
                    break;
                default:
                    step = 0;
                    spread = 0.0f;
                    off.x = 0.0f;
                    off.y = 0.0f;
                    off.z = 0.0f;
                    break;
                }
                for (i = 0; i < 50; i++) {
                    e = &D_80168FC0.e[i];
                    if (e->state == 1 && e->group == g) {
                        func_80056B80(D_8017C7F0 + D_8017C118 * 128 + buf * 64, e->pos.x - cam->eye.x, e->pos.y - cam->eye.y, e->pos.z - cam->eye.z);
                        { Gfx *gg = D_80173CC0++; gg->w0 = 0xDA380003; gg->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + buf * 64); }
                        up = e->f70;
                        func_80056788(&up.x, &up.y, &up.z);
                        k164_44 = 3968;
                        k168_44 = 1920;
                        for (j = 0, ang = 0; j < e->n; j++, ang += step) {
                            if (e->slot[j] != -1) {
                                hh = e->f80;
                                hw = e->f84;
                                v = D_80178690;
                                D_80178690 += 4;
                                if (spread != 0.0f) {
                                    k = (u16)(ang + e->kind * 182);
                                    s = func_8007B768(k);
                                    co = func_80079F28(k);
                                    off.x = (e->f4C.x * co + e->f40.x * s) * 3.0517578e-05f;
                                    off.y = (e->f4C.y * co + e->f40.y * s) * 3.0517578e-05f;
                                    off.z = (e->f4C.z * co + e->f40.z * s) * 3.0517578e-05f;
                                    func_80056788(&off.x, &off.y, &off.z);
                                    off.x *= spread;
                                    off.y *= spread;
                                    off.z *= spread;
                                }
                                p.x = e->pos.x + off.x - cam->eye.x;
                                p.y = e->pos.y + off.y - cam->eye.y;
                                p.z = e->pos.z + off.z - cam->eye.z;
                                func_80057B74(&e->f70, &p, &side);
                                func_80056788(&side.x, &side.y, &side.z);
                                v[0].x = off.x + side.x * hw;
                                v[0].y = off.y + side.y * hw;
                                v[0].z = off.z + side.z * hw;
                                v[0].t = 128;
                                v[2].z = v[0].z - up.z * hh;
                                v[0].s = 128;
                                v[1].y = off.y + side.y * -hw;
                                v[1].x = off.x + side.x * -hw;
                                v[1].t = 128;
                                v[1].z = off.z + side.z * -hw;
                                v[2].y = v[0].y - up.y * hh;
                                v[2].x = v[0].x - up.x * hh;
                                v[2].t = k164_44;
                                v[2].s = 128;
                                v[3].x = v[1].x - up.x * hh;
                                v[3].s = k168_44;
                                v[3].y = v[1].y - up.y * hh;
                                v[3].z = v[1].z - up.z * hh;
                                v[1].s = k168_44;
                                v[3].t = k164_44;
                                { Gfx *gg = D_80173CC0++; gg->w0 = 0x01004008; gg->w1 = (u32)v; }
                                { Gfx *gg = D_80173CC0++; gg->w0 = 0x06000204; gg->w1 = 0x00020406; }
                            }
                        }
                    }
                }
            }
        }
    }
    out = 0;
    for (i = 0; i < 50; i++) {
        e = &D_80168FC0.e[i];
        if (e->state == 2) {
            cnt[e->kind]++;
            used[D_8015B858[e->kind]] = 1;
            out = 1;
        }
    }
    range_c64 = range;
    if (out != 0) {
        func_80058294(&a, cam->eye.x - cam->at.x, cam->eye.y - cam->at.y, cam->eye.z - cam->at.z, cam->up.x, cam->up.y, cam->up.z);
        { Gfx *gg = D_80173CC0++; gg->w0 = 0xDE000000; gg->w1 = (u32)D_80093B08; }
        { Gfx *gg = D_80173CC0++; gg->w0 = 0xDE000000; gg->w1 = (u32)D_8015AF60; }
        { Gfx *gg = D_80173CC0++; gg->w0 = 0xD7000002; gg->w1 = 0x40004000; }
        for (g = 17; g >= 0; g--) {
            if (cnt[g] != 0) {
                if (used[D_8015B858[g]] != 0) {
                    { Gfx *gg = D_80173CC0++; gg->w0 = 0xDE000000; gg->w1 = (u32)D_8015B840[D_8015B858[g]]; }
                    used[D_8015B858[g]] = 0;
                }
                { Gfx *gg = D_80173CC0++; gg->w0 = 0xFA000000; gg->w1 = D_8015B86C[g] | 0xFF000000; }
                func_80056980(&b, func_80058940(360));
                func_80056EA8(&b, &a, &c);
                for (i = 0; i < 50; i++) {
                    if ((&D_80168FC0.e[i])->state == 2 && (&D_80168FC0.e[i])->kind == g) {
                        d.x = cam->eye.x - (&D_80168FC0.e[i])->pos.x;
                        d.y = cam->eye.y - (&D_80168FC0.e[i])->pos.y;
                        d.z = cam->eye.z - (&D_80168FC0.e[i])->pos.z;
                        out = 0;
                        if (range_c64 < d.x || d.x < -range_c64) {
                            out = 1;
                        }
                        if (range_c64 < d.y || d.y < -range_c64) {
                            out = 1;
                        }
                        if (range_c64 < d.z || d.z < -range_c64) {
                            out = 1;
                        }
                        gp569 = &D_8017C7F0;
                        gp551 = &D_8017C118;
                        if (out == 0 && d.x * fwd.x + d.y * fwd.y + d.z * fwd.z < 0.0f) {
                            func_80056C2C(&c, (*gp569) + (*gp551) * 128 + buf * 64, (&D_80168FC0.e[i])->pos.x - cam->eye.x, (&D_80168FC0.e[i])->pos.y - cam->eye.y, (&D_80168FC0.e[i])->pos.z - cam->eye.z);
                            { Gfx *gg = D_80173CC0++; gg->w0 = 0xDA380003; gg->w1 = (u32)((*gp569) + (*gp551)++ * 128 + buf * 64); }
                            { Gfx *gg = D_80173CC0++; gg->w0 = 0xDE000000; gg->w1 = (u32)D_8015B880[g]; }
                        }
                    }
                }
            }
        }
    }
#ifdef TARGET_PC
    for (i = 0; i < 50; i++) {
        D_80168FC0.e[i].pos = xg2_real[i];
    }
#endif
}
