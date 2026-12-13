/* CC_FLAGS: -fforce-addr */
typedef struct { u8 type, flags; s16 h2, h4, h6; s32 x8, xC, x10; s16 h14, h16, h18; u8 b1A, b1B; s16 h1C, h1E, h20, h22, h24; } SR;
typedef struct { void *P32 fn0, *P32 fn4; u8 pad8[4]; f32 x, y, z; u8 pad18[4]; u16 f1C; u8 pad1E[0xA]; u8 *P32 x28; u8 *P32 x2C; u8 pad30[0xC]; s32 x3C; s32 x40; u8 pad44[4]; s16 h48, h4A; s16 *P32 p4C; s16 h50, h52, h54, h56, h58, h5A; s16 h5C[8]; u8 pad6C[2]; u8 b6E, b6F; } OB;
typedef struct { u8 pad[0xB70]; s32 xB70; } GS;
extern s32 D_80091FD0, D_80091FCC, D_8017C958, D_80184580, D_80092B88, D_801605B8, D_801605D0, D_801605D4;
extern GS D_80182EA8; extern s16 D_8014D634[]; extern s16 *P32 D_8014D138[]; extern struct { s16 v; s16 pad; } D_8014D5B8[]; extern u8 *P32 D_801747D0[];
OB *P32 func_800978BC(s32); s32 func_800EAFE8(PC_DECL_AS(s16, s32));
void func_800EB410(); void func_800EB768();
#ifdef TARGET_PC
s16 *xg2_pickup_mix(s16 *list, u8 *start);
#endif
s32 func_800EB0E8(SR * P32 a, s32 a1, s32 a2) {
    SR *r;
    OB *o;
    s32 count;
    s16 h2, h4, h6, h14, h16, h18, h1C, h1E, h20, h22, h24;
    s32 x8, xC, x10;
    s32 i;
    s32 done;
    s16 *p;
    s16 *q;

    r = a;
    count = 0;
    if (!(r->flags & D_80091FD0)) {
        return 40;
    }
    if (a2 == -1) {
        GS *g = &D_80182EA8;
        if (g->xB70 == 0 && D_8017C958 == 0) {
            if (g || D_8017C958) return 40; else return 40;
        }
        h4 = 2;
        if (D_80184580 == h4 || D_80184580 == 1) {
            return 40;
        }
    }
    o = func_800978BC(116);
    if (o == 0) {
        return 40;
    }
    h2 = r->h2; h4 = r->h4; h6 = r->h6; x8 = r->x8; xC = r->xC; x10 = r->x10; h14 = r->h14; h16 = r->h16; h18 = r->h18;
    h1C = r->h1C; h1E = r->h1E; h20 = r->h20; h22 = r->h22; h24 = r->h24;
    r->h2 = h2; r->h4 = h4; r->h6 = h6; r->x8 = x8; r->xC = xC; r->x10 = x10; r->h14 = h14; r->h16 = h16; r->h18 = h18;
    r->h1C = h1C; r->h1E = h1E; r->h20 = h20; r->h22 = h22; r->h24 = h24;
    if (D_80091FCC != 0) {
        r->x8 = -r->x8;
        r->h2 = -r->h2;
    }
    o->f1C = 17;
    o->fn0 = func_800EB410;
    o->fn4 = func_800EB768;
    o->b6E = r->b1B;
    o->b6F = r->b1A;
    o->x = r->x8;
    o->y = r->xC;
    o->z = r->x10;
    if (D_80092B88 & 0x40) {
        o->p4C = D_8014D634;
    } else {
        o->p4C = D_8014D138[o->b6E];
    }
    o->b6F = 255;
#ifdef TARGET_PC
    /* Cheats > Pickup mix (port/src/menu.cpp): the list this pickup gives from, and where in it it starts. Before
       the loop below, which loads what the list's weapons need */
    o->p4C = (s16 *P32)xg2_pickup_mix(o->p4C, &o->b6F);
#endif
    if (r->h1C != 0) {
        o->h52 = r->h1C + 1;
        o->h48 = 0;
    } else {
        o->h48 = 1;
    }
    o->h4A = 1;
    if (D_8017C958 != 0) {
        o->h54 = r->h1E;
        o->h56 = r->h20;
        o->h58 = r->h22;
        o->h5A = r->h24;
        o->x3C = 0;
        if (o->h54 != 0) {
            o->h48 = 0;
            o->x40 = o->h54;
        } else {
            o->h48 = 1;
            o->x40 = o->h56;
        }
    } else {
        *(f32 *)&o->x3C = 1.0f;
    }
    for (i = 7; i >= 0; i--) {
        o->h5C[i] = 0;
    }
    i = 0;
    p = o->p4C;
    do {
        q = (s16 *)PC_ADDR((i * 2 + (s32)p));
        done = func_800EAFE8(PC_NUM_AS(s16, *q));
        if (done != 0) {
            if (*q == -3) {
                count++;
                if (count < 9) {
                    done = 0;
                    p = D_8014D138[q[1]];
                    i = 0;
                }
            }
        } else {
            i++;
        }
    } while (done == 0);
    D_801605B8 = 0;
    D_801605D0 = 0;
    D_801605D4 = 0;
    o->h50 = 0;
    o->x28 = D_801747D0[D_8014D5B8[*o->p4C].v];
    o->x2C = o->x28 + 32;
    return 40;
}