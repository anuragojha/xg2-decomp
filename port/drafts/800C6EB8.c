/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z; } V3;
typedef struct { s16 x, y, z; u16 flag; s16 s, t; u8 r, g, b, a; } VX;
typedef struct { f32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34; s32 f38; s32 f3C; f32 f40, f44, f48, f4C; s32 f50, f54; } MP;
typedef struct MN { s32 (*P32 fn)(s32, struct MN *, s32, void *, s32); u8 pad4[0x20]; u16 h24, h26, h28, h2A, h2C, h2E; s32 n30, n34; } MN;
typedef struct { f32 f0, f4, f8; u8 padC[0x10]; f32 f1C, f20, f24; u8 pad28[0xC]; } RT;
typedef struct { u8 pad0[4]; f32 f4; u8 pad8[0x30]; } SPR;
extern Gfx *P32 D_80173CC0;
extern MN *P32 D_800E1F68;
extern s32 D_8017C118, D_80091E70, D_800E4A9C, D_80173D08, D_800E4AC0, D_800E1F8C, D_8017CA44, D_80173C18;
extern u8 *P32 D_8017C7F0;
extern f32 D_800E1F78, D_800E1F7C, D_80178694, D_8017869C;
extern RT D_800E48A8[];
extern SPR D_800E36D8[];
extern SPR D_800E37F0;
extern u8 D_800E4A94, D_800E4A95, D_800E4A96, D_800E4A97;
extern u8 D_800E3688[];
s32 func_800639B0(u16 i);
void func_800C3A10(SPR *);
void func_80056980(f32 *m, f32 a);
void func_800568E8(f32 *m, f32 a);
void func_80056850(f32 *m, f32 a);
void func_80056EA8(MT *, MT *, MT *);
void func_80056E5C(MT *, f32, f32, f32);
void func_80056ADC(f32 *a, f32 *b, f32 x, f32 y, f32 z);
void func_80057884(f32 *mf, s32 *m);
void func_800C2DA8(void *, void *, s32, MT *, MT *, MP *);
void func_800576FC(f32 *m, f32 *v, f32 *o);
void func_800567DC(f32 *x, f32 *y, f32 *z);
void func_80073368(Gfx *P32 *);
void func_800733EC(Gfx *P32 *, s32);
void func_800733A8(G *P32 *gfx);
void func_80065224(G *P32 *a0);
void func_80065370(Gfx *P32 *, s32);
void func_80065274(G *P32 *a0);
void func_8007BA28(void *, f32, f32, f32, f32, f32, f32, f32);

void func_800C6EB8(s32 a0, s32 idx, s32 hi, f32 rx, f32 ry, f32 rz, f32 pz, f32 sc, f32 rx2, f32 ry2, f32 rz2, f32 pz2, f32 sc2, f32 px, f32 py, void * P32 mtx) {
    MT ma;
    MT mb;
    MT mc;
    MT md;
    MT me;
    MT mf;
    MT mg;
    MT mh;
    MT mi;
    MT mj;
    VX v;
    V3 n;
    V3 nr;
    V3 o;
    V3 or;
    MP p;
    u32 col;
    u8 *vtx1;
    u8 *vtx1b;
    u8 *dl1;
    u8 *dl2;
    u8 *vtx2;
    u8 *vtx2b;
    u8 *tex;
    u8 *m0;
    u8 *m1;
    u8 *m2;
    u8 *m3;
    u8 *base;
    s32 i;
    s32 i_c89;
    s32 i_c78;
    s32 i_c86;
    s32 fog;
    f32 f;
    f32 t;
    u32 dw;

    f32 q_300;
    u8 * ma0;
    u8 * ma1;
    u32 c;
    base = PC_ADDR(func_800639B0(D_800E1F68->h26));
    vtx1 = PC_ADDR(func_800639B0(D_800E1F68->h28));
    i = D_800E1F68->n30;
    i_c78 = i;
    if (hi != 0) {
        i_c78 <<= 7;
    } else {
        i_c78 <<= 5;
    }
    dl1 = PC_ADDR(func_800639B0(D_800E1F68->h2A));
    vtx1b = vtx1 + i_c78;
    dl2 = PC_ADDR(func_800639B0(D_800E1F68->h2C));
    i = D_800E1F68->n34;
    i_c89 = i;
    vtx2 = PC_ADDR(func_800639B0(D_800E1F68->h2E));
    if (hi != 0) {
        i_c89 <<= 7;
        vtx2b = vtx2 + i_c89;
    } else {
        i_c89 <<= 5;
        vtx2b = vtx2 + i_c89;
    }
    i = i_c89;
    tex = PC_ADDR(func_800639B0(D_800E1F68->h24));
    p.f50 = 1;
    p.f18 = sc;
    p.f54 = 1;
    p.f0 = 0;
    p.f4 = 0.0f;
    p.f8 = 0.0f;
    p.fC = 0.0f;
    p.f10 = 0.0f;
    p.f14 = 0.0f;
    p.f1C = 0.0f;
    p.f20 = 0.0f;
    p.f24 = 0.0f;
    p.f28 = 0.0f;
    p.f2C = 0.0f;
    p.f30 = 0.0f;
    p.f38 = 0;
    tex = tex + *(s32 *)(tex + 0xC);
    D_800E1F8C = 0;
    p.f3C = 1;
    p.f40 = 1.0f;
    p.f44 = 1.0f;
    p.f48 = 1.0f;
    p.f4C = 1.0f;
    p.f34 = sc2;
    m0 = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
    m1 = D_8017C7F0 + D_8017C118 * 128 + D_80091E70 * 64;
    m2 = D_8017C7F0 + (D_8017C118 + 1) * 128 + D_80091E70 * 64;
    m3 = D_8017C7F0 + (D_8017C118 + 2) * 128 + D_80091E70 * 64;
    D_8017C118 += 3;
    PC_FN(D_800E1F68->fn)(a0, D_800E1F68, 19, &p, idx);
    if (D_800E4A9C != 0 || D_800E1F7C != 0.0f || D_800E1F78 != 1.0f) {
        p.f50 = 1;
        p.f54 = 1;
    }
    if (p.f3C != 0) {
        for (i = 0; i < 5; i++) {
            func_800C3A10(&D_800E36D8[i]);
        }
        if (D_800E4A9C != 4 || -150.0f < D_800E37F0.f4) {
            if (PC_FN(D_800E1F68->fn)(a0, D_800E1F68, 21, 0, idx) == 0) {
                D_800E37F0.f4 = (D_80173D08 * 3) % 380 - 190;
                func_800C3A10(&D_800E37F0);
            }
        }
    }
    if (p.f34 > 0.0f) {
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xD9FFFFFF; g->w1 = 0x400; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE3001001; g->w1 = 0x8000; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE3000A01; g->w1 = 0x100000; }
        if (p.f54 != 0) {
            Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x0C192078;
        } else {
            Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x0C192048;
        }
        func_80056980(&mc, D_800E48A8[idx].f24 + rz2);
        func_800568E8(&mb, D_800E48A8[idx].f20 + ry2);
        func_80056850(&ma, D_800E48A8[idx].f1C + rx2);
        func_80056980(&mf, p.f30);
        func_800568E8(&me, p.f2C);
        func_80056850(&md, p.f28);
        func_80056EA8(&mc, &mb, &mg);
        func_80056EA8(&mg, &ma, &mh);
        func_80056EA8(&mh, &mf, &mg);
        func_80056EA8(&mg, &me, &mh);
        func_80056EA8(&mh, &md, &mi);
        f = p.f34 * 0.00390625f;
        func_80056E5C(&mg, f, f, f);
        func_80056EA8(&mi, &mg, &mh);
        func_80056ADC(&mh, &mj, px + p.f1C, py + p.f20, pz2 + p.f24);
        func_80057884(&mj, m1);
        func_80056E5C(&mg, 256.0f, 256.0f, 256.0f);
        func_80056ADC(&mg, &mh, 0.0f, 0.0f, -512.0f);
        func_80057884(&mh, m2);
        func_80056E5C(&mg, 256.0f, -256.0f, 256.0f);
        func_80056ADC(&mg, &mh, 0.0f, 0.0f, 512.0f);
        func_80057884(&mh, m3);
        col = 0xFFA08000;
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)m1; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFC327ECB; g->w1 = 0xF0FFFC3E; }
        PC_FN(D_800E1F68->fn)(a0, D_800E1F68, 17, &col, idx);
        { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = (col << 24) | (((col >> 8) & 0xFF) << 16) | ((col >> 8) & 0xFF00) | (col >> 24); }
        if (hi != 0) {
            vtx2 += (idx * D_800E1F68->n34) << 5;
        }
        if (D_80091E70 != 0) {
            vtx2 += D_800E1F68->n34 * 16;
        }
        func_800C2DA8(vtx2, vtx2b, D_800E1F68->n34, &mj, &mi, &p);
        col = 0xDB060024;
        { Gfx *g = D_80173CC0++; g->w0 = col; g->w1 = (u32)vtx2; }
        v.x = 0;
        v.y = 0;
        v.z = 0;
        n.x = 0.0f;
        n.y = 0.0f;
        n.z = -1.0f;
        func_800C2DA8(&v, &n, 1, &mj, &mi, &p);
        o.x = 0.0f;
        o.y = 0.0f;
        o.z = 0.0f;
        D_800E4A97 = v.r;
        D_800E4A96 = v.g;
        D_800E4A95 = v.b;
        D_800E4A94 = v.a;
        func_800576FC(&mi, &n, &nr);
        func_800576FC(&mj, &o, &or);
        or.x -= 160.0f;
        or.y -= 120.0f;
        or.z -= -406.0f;
        func_800567DC(&nr.x, &nr.y, &nr.z);
        func_800567DC(&or.x, &or.y, &or.z);
        fog = 1;
        if (!(nr.x * or.x + nr.y * or.y + nr.z * or.z > 0.0f)) {
            fog = 0;
        }
        D_800E4AC0 = fog;
        PC_FN(D_800E1F68->fn)(a0, D_800E1F68, 11, 0, idx);
        if (p.f38 != 0) {
            { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)dl2; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE2001D00; g->w1 = 4; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xEE000000; g->w1 = (u16)p.f38 << 16; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)dl1; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xDA380000; g->w1 = (u32)m2; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
            PC_FN(D_800E1F68->fn)(a0, D_800E1F68, 5, 0, idx);
            { Gfx *g = D_80173CC0++; g->w0 = 0xD8380002; g->w1 = 0x40; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xDA380007; g->w1 = (u32)mtx; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE2001D00; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xD9FFFFFF; g->w1 = 0x400; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xFCFFFFFF; g->w1 = 0xFFFFFDFE; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x5F5A3078; }
            { Gfx *g = D_80173CC0++; g->w0 = col; g->w1 = (u32)vtx2; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)dl1; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xDA380001; g->w1 = (u32)m2; }
        } else {
            { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)dl1; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)dl2; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xDA380001; g->w1 = (u32)m2; }
        }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE3000A01; g->w1 = 0x100000; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = (D_800E4A97 << 24) | (D_800E4A96 << 16) | (D_800E4A95 << 8) | D_800E4A94; }
        if (p.f54 != 0) {
            Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x0C184DD8;
        } else {
            Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x0C1841C8;
        }
        PC_FN(D_800E1F68->fn)(a0, D_800E1F68, 6, 0, idx);
        if (D_800E4AC0 == 0) {
            func_80073368(&D_80173CC0);
            func_800733EC(&D_80173CC0, 0);
            { Gfx *g = D_80173CC0++; g->w0 = 0xE3000A01; g->w1 = 0x100000; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xFC12FECC; g->w1 = 0xF0FFF238; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = (D_800E4A97 << 24) | (D_800E4A96 << 16) | (D_800E4A95 << 8) | D_800E4A94; }
            if (p.f54 != 0) {
                Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x0C184DD8;
            } else {
                Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x0C1841C8;
            }
            PC_FN(D_800E1F68->fn)(a0, D_800E1F68, 7, 0, idx);
            func_800733A8(&D_80173CC0);
            if (D_800E4AC0 == 0) {
                func_80065224(&D_80173CC0);
                func_80065370(&D_80173CC0, 0);
                { Gfx *g = D_80173CC0++; g->w0 = 0xE3000A01; g->w1 = 0x100000; }
                { Gfx *g = D_80173CC0++; g->w0 = 0xFC4298CC; g->w1 = 0xF0FFFE38; }
                if (p.f54 != 0) {
                    Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x0C184E50;
                } else {
                    Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x0C184240;
                }
                PC_FN(D_800E1F68->fn)(a0, D_800E1F68, 8, 0, idx);
                func_80065274(&D_80173CC0);
            }
        }
        if (D_800E4AC0 != 0) {
            v.x = 0;
            v.y = 0;
            v.z = 0;
            n.x = 0.0f;
            n.y = 0.0f;
            n.z = 1.0f;
            func_800C2DA8(&v, &n, 1, &mj, &mi, &p);
            { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)m1; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xDA380001; g->w1 = (u32)m3; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = (v.r << 24) | (v.g << 16) | (v.b << 8) | v.a; }
            PC_FN(D_800E1F68->fn)(a0, D_800E1F68, 9, 0, idx);
        }
    }
    if (p.f18 > 0.0f) {
        do {
            func_80056980(&mc, D_800E48A8[idx].f8 + rz);
            func_800568E8(&mb, D_800E48A8[idx].f4 + ry);
            func_80056850(&ma, D_800E48A8[idx].f0 + rx);
            func_80056980(&mf, p.f14);
            func_800568E8(&me, p.f10);
            func_80056850(&md, p.fC);
            func_80056EA8(&mc, &mb, &mg);
            func_80056EA8(&mg, &ma, &mh);
            func_80056EA8(&mh, &mf, &mg);
            func_80056EA8(&mg, &me, &mh);
            func_80056EA8(&mh, &md, &mi);
            {
                q_300 = p.f18 * 0.00390625f;
                func_80056E5C(&mg, q_300, q_300, q_300);
            }
            func_80056EA8(&mi, &mg, &mh);
            func_80056ADC(&mh, &mj, px + p.f0, py + p.f4, pz + p.f8);
            func_80057884(&mj, m0);
            { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)m0; }
            if (PC_FN(D_800E1F68->fn)(a0, D_800E1F68, 27, 0, idx) != 0) {
                { Gfx *g = D_80173CC0++; g->w0 = 0xDA380007; g->w1 = (u32)mtx; }
                { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)m0; }
            }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xD9FFFFFF; g->w1 = 0x400; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE3001001; g->w1 = 0x8000; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE3000A01; g->w1 = 0x100000; }
            if (p.f50 != 0) {
                Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x0C192078;
            } else {
                Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x0C192048;
            }
            { Gfx *g = D_80173CC0++; g->w0 = 0xFD100000; g->w1 = (u32)(tex + 8); }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE8000000; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xF5000100; g->w1 = 0x07000000; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE6000000; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xF0000000; g->w1 = 0x073FC000; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xFC127ECB; g->w1 = 0xF0FFFC3E; }
            if (hi != 0) {
                vtx1 += (idx * D_800E1F68->n30) << 5;
            }
            if (D_80091E70 != 0) {
                vtx1 += D_800E1F68->n30 * 16;
            }
            func_800C2DA8(vtx1, vtx1b, D_800E1F68->n30, &mj, &mi, &p);
            { Gfx *g = D_80173CC0++; g->w0 = 0xDB060024; g->w1 = (u32)vtx1; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)base; }
            if (PC_FN(D_800E1F68->fn)(a0, D_800E1F68, 23, 0, idx) != 0) {
                do {
                    do {
                        t = 1.0f - (1.0f - D_800E1F78) * (1.0f - D_800E1F78);
                        ma0 = D_8017C7F0 + D_8017C118 * 128 + D_80091E70 * 64;
                        do {
                            ma1 = D_8017C7F0 + (D_8017C118 + 1) * 128 + D_80091E70 * 64;
                            D_8017C118 += 2;
                            { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
                            { Gfx *g = D_80173CC0++; g->w0 = 0xED000000 | (((s32)((t * 28.0f + 140.0f) * D_80178694 * 4.0f) & 0xFFF) << 12) | ((s32)((120.0f - t * 80.0f) * D_8017869C * 4.0f) & 0xFFF); g->w1 = (((s32)((t * 108.0f + 140.0f) * D_80178694 * 4.0f) & 0xFFF) << 12) | ((s32)((120.0f - t * 16.0f) * D_8017869C * 4.0f) & 0xFFF); }
                            { Gfx *g = D_80173CC0++; g->w0 = 0xE2001D00; g->w1 = 4; }
                            { Gfx *g = D_80173CC0++; g->w0 = 0xEE000000; g->w1 = 0x10000; }
                            { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x0C1849E8; }
                            { Gfx *g = D_80173CC0++; g->w0 = 0xFC41B9FF; g->w1 = 0xFFFFFE38; }
                            c = D_800E1F78 * 255.0f;
                            { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = c | ~0xFF; }
                            func_8007BA28(ma1, 0.0f, 0.0f, 0.0f, t, 140.0f, 120.0f, 0.0f);
                            { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)ma1; }
                            { Gfx *g = D_80173CC0++; g->w0 = 0x0100500A; g->w1 = (u32)D_800E3688; }
                            { Gfx *g = D_80173CC0++; g->w0 = 0x06020604; g->w1 = 0x40608; }
                            { Gfx *g = D_80173CC0++; g->w0 = 0x05000204; g->w1 = 0; }
                            { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
                            { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x0C184DD8; }
                            { Gfx *g = D_80173CC0++; g->w0 = 0xFC1197FF; g->w1 = 0xFFFFFE38; }
                            c = D_800E1F78 * 255.0f;
                            { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = c | ~0xFF; }
                            func_80056E5C(&mg, 1.4f, 1.4f, 1.0f);
                            func_80056EA8(&mj, &mg, &mh);
                            func_80056ADC(&mh, &mj, -79.0f, -35.0f, 0.0f);
                            func_80057884(&mj, ma0);
                            { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)ma0; }
                            { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)base; }
                            { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
                            { Gfx *g = D_80173CC0++; g->w0 = 0xED000000; g->w1 = (((s32)(D_8017CA44 * 4.0f) & 0xFFF) << 12) | ((s32)(D_80173C18 * 4.0f) & 0xFFF); }
                            { Gfx *g = D_80173CC0++; g->w0 = 0xE2001D00; g->w1 = 0; }
                        } while (0);
                    } while (0);
                } while (0);
            }
        } while (0);
    } else if (PC_FN(D_800E1F68->fn)(a0, D_800E1F68, 28, 0, idx) != 0) {
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380007; g->w1 = (u32)mtx; }
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)m1; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380001; g->w1 = (u32)m2; }
    PC_FN(D_800E1F68->fn)(a0, D_800E1F68, 10, 0, idx);
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE3000A01; g->w1 = 0; }
}
