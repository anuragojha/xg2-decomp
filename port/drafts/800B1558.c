/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { s32 f0; u8 pad4; u8 name[11]; } REC;
typedef struct { s32 f0; u8 pad4[4]; s32 f8; u8 padC[9]; u8 name[1]; } PR;
typedef struct { REC e[13]; u8 padD0[8]; } ROW;
typedef struct {
    u8 pad0[0x7C];
    ROW rows[13];
    u8 padB64[0xB80 - (0x7C + 13 * 0xD8)];
    s32 fB80;
    u8 padB84[0x16D8 - 0xB84];
    s32 f16D8;
    s32 f16DC;
    s32 f16E0;
    u8 pad16E4[4];
    s32 f16E8;
    u8 pad16EC[0x16F8 - 0x16EC];
    PR *P32 f16F8[4];
} GS;
typedef struct {
    u8 pad0[0x4C];
    s32 f4C;
    u16 *P32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    u8 pad64[4];
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74[8];
    s32 f94;
    s32 f98;
    s32 f9C;
} TX;
typedef struct { s8 f0; s8 f1; u8 pad[10]; } ENT;
extern Gfx *P32 D_80173CC0;
extern GS D_80182EA8;
extern TX *P32 D_8018F710;
extern REC *P32 D_80093350;
extern s32 D_80183A28, D_80184580, D_80184590, D_80173D08;
extern PR *P32 D_801845A0;
extern u8 D_80092BB8[], D_80182078[], D_80181EB0[];
extern u8 D_800B40EC[], D_80093300[];
extern char D_80096F58[], D_80096F60[], D_80096F68[], D_80096F6C[], D_80096F70[], D_80096F74[], D_80096F80[];
extern char D_80096F88[], D_80096F90[], D_80096F94[], D_80096F98[], D_80096FA4[], D_80096FA8[], D_80096FB0[];
extern char D_80096FB4[], D_80096FBC[];
f32 func_8007B5A8(f32);
void func_80073368(Gfx *P32 *);
void func_800733A8(G *P32 *gfx);
void func_80073480(Gfx *P32 *gp, u8 *font, s32 idx, s16 x, s16 y, u32 sx, u32 sy, s32 flag);
void func_80074E6C(Gfx *P32 *, s32, s32, s16, s16, s32);
ENT *P32 func_800669F8(s32);
void func_80065224(G *P32 *a0);
void func_80063F18(s32 a0);
s32 func_80066574(s32 arg0, u8 *fmt, ...);
void func_80065274(G *P32 *a0);
void func_80060960(Gfx *P32 *gp, s16 x, s16 y, s16 w, s16 h, s16 z, s16 s, s16 t, u32 c0, u32 c1, u32 c2, u32 c3);
void func_8006114C(Gfx *P32 *gp);
s32 func_80061EA4(s32 a0, s32 a1, s32 a2);
s32 func_80061EC8(s32 a0, s32 a1, s32 a2, s32 a3);

s32 func_800B1558(s32 t) {
    u16 nm[16];
    u16 buf[256];
    s32 diff[2];
    s32 rank[2];
    s32 icons[12];
    s32 tw;
    s32 a;
    s32 c1;
    s32 c2;
    s32 c3;
    s32 c4;
    s32 i, n, k, cur, x, y, q, w, s, tot, h, v;
    ENT *e;
    REC *rec;
    TX *tx;

    if (t < 15) {
        a = 0;
    } else if (t < 75) {
        a = (t - 15) * 255 / 60;
    } else if (t < 300) {
        a = 255;
    } else if (t >= 360) {
        return 0;
    } else {
        a = (360 - t) * 255 / 60;
    }
    if (a <= 0) {
        return 1;
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_80092BB8; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380007; g->w1 = (u32)D_80182078; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)D_80181EB0; }
    if (D_8018F710->f54 != 0) {
        func_80073368(&D_80173CC0);
        { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x0F0A4000; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFC157E2A; g->w1 = 0xFFFFF3F9; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = (a / 3) & 0xFF; }
        func_80073480(&D_80173CC0, PC_ADDR(D_8018F710->f54), 0, 0, 0, 0x343EB, 0x272F0, 0);
        func_800733A8(&D_80173CC0);
    }
    k = D_80182EA8.f16D8;
    if ((u32)(k - 6) < 5) {
        n = 12;
        if (k == 10) {
            cur = D_80182EA8.fB80;
            for (x = 0; x < n; x++) {
                icons[x] = D_800B40EC[D_80093300[x]];
            }
        } else {
            n = 0;
            e = func_800669F8(k);
            for (; e[n].f0 >= 0; n++) {
                icons[n] = D_800B40EC[e[n].f0];
            }
            cur = D_80183A28;
        }
        func_80073368(&D_80173CC0);
        { Gfx *g = D_80173CC0++; g->w0 = 0xFC119623; g->w1 = 0xFF2FFFFF; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x5041C8; }
        for (i = 0; i < n; i++) {
            c1 = (a & 0xFF) | 0xC0C0C000;
            c2 = ((a / 2) & 0xFF) | 0xFFFFFF00;
            if (n == 12) {
                x = (i % 6) * 38 + 48;
                y = (i / 6) * 36 + 156;
            } else if (n == 8) {
                x = (i << 5) + 32;
                y = 180;
            } else if (n == 4) {
                x = i * 40 + 84;
                y = 180;
            } else {
                y = x = 0;
            }
            if (i < cur) {
                Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = c1;
            } else if (i == cur) {
                tot = func_8007B5A8(D_80173D08 * 0.14285715f) * 80.0f + 175.0f;
                { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = ((a * tot / 255) & 0xFF) | 0xFFFFFF00; }
            } else {
                Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = c2;
                icons[i]++;
            }
            func_80074E6C(&D_80173CC0, D_8018F710->f58, icons[i], x * 4, y * 4, 0xC000);
            { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        }
        func_800733A8(&D_80173CC0);
    }
    func_80065224(&D_80173CC0);
    func_80063F18(0);
    func_80066574(&D_80173CC0, D_80096F58, 2, 16, 28, 0xFFFFFF);
    { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = a & 0xFF; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFC119A23; g->w1 = 0xFF37FFFF; }
    if (t < 300) {
        q = (255 - a) * (255 - a) / 256;
    } else {
        q = 0;
    }
    tx = D_8018F710;
    if (*tx->f50 != 0) {
        tw = func_80066574(&D_80173CC0, D_80096F60, 32 - q, 30, 1, 1, tx->f4C, D_80096F68, tx->f50);
    } else {
        tw = func_80066574(&D_80173CC0, D_80096F6C, 32 - q, 30, 1, 1, tx->f4C);
    }
    func_80066574(&D_80173CC0, D_80096F70, 0);
    switch (D_80184580) {
    case 1:
        rec = D_80093350;
        for (i = 0; rec->name[i] != 0; i++) {
            nm[i] = rec->name[i];
        }
        nm[i] = 0;
        func_80066574(&D_80173CC0, D_80096F74, 160, 104, 1, 1, D_8018F710->f5C, 32, rec->f0 / 3600, 58, (rec->f0 / 60) % 60, 46, rec->f0 % 60 * 100 / 60);
        s = func_80061EA4(buf, D_8018F710->f60, nm);
        func_80066574(&D_80173CC0, D_80096F6C, 160, 160, 1, 1, s);
        break;
    case 2:
        rec = &D_80182EA8.rows[D_80182EA8.f16DC].e[D_80182EA8.f16E0];
        for (i = 0; rec->name[i] != 0; i++) {
            nm[i] = rec->name[i];
        }
        nm[i] = 0;
        func_80066574(&D_80173CC0, D_80096F80, 160, 104, 1, 1, D_8018F710->f5C, 32, rec->f0);
        s = func_80061EA4(buf, D_8018F710->f60, nm);
        func_80066574(&D_80173CC0, D_80096F6C, 160, 160, 1, 1, s);
        break;
    case 3:
    case 4:
    case 5:
        for (i = 0; i < D_80182EA8.f16E8; i++) {
            func_80066574(&D_80173CC0, D_80096F88, 14, -1, (s32)(((f32)i / (D_80182EA8.f16E8 - 1) - 0.5f) * D_80182EA8.f16E8 * 50.0f + 160.0f), 180, 1, 240, D_80182EA8.f16F8[i]->name);
        }
        break;
    case 6:
    case 7:
    case 8:
    case 9:
        e = func_800669F8(D_80182EA8.f16D8) + D_80182EA8.fB80;
        for (h = 0; h < D_80182EA8.f16E8; h++) {
            diff[h] = e->f1 - D_80182EA8.f16F8[h]->f0;
            if (diff[h] >= 9) {
                rank[h] = 0;
            } else if (diff[h] >= 7) {
                rank[h] = 1;
            } else if (diff[h] >= 6) {
                rank[h] = 2;
            } else if (diff[h] >= 5) {
                rank[h] = 3;
            } else if (diff[h] >= 4) {
                rank[h] = 4;
            } else if (diff[h] >= 3) {
                rank[h] = 5;
            } else if (diff[h] >= 2) {
                rank[h] = 6;
            } else if (diff[h] > 0) {
                rank[h] = 7;
            } else {
                rank[h] = 8;
            }
        }
        if (D_80182EA8.f16E8 == 2) {
            for (n = 0; n < 2; n++) {
                for (tot = 0; D_80182EA8.f16F8[n]->name[tot] != 0; tot++) {
                    nm[tot] = D_80182EA8.f16F8[n]->name[tot];
                }
                nm[tot] = 0;
                func_80066574(&D_80173CC0, D_80096F90, 160, n * 32 + 96, 1, 1);
                if (rank[n] > 0) {
                    s = func_80061EC8(buf, D_8018F710->f6C, nm, D_8018F710->f74[rank[n] - 1]);
                    func_80066574(&D_80173CC0, D_80096F94, s);
                } else {
                    s = func_80061EA4(buf, D_8018F710->f70, nm);
                    func_80066574(&D_80173CC0, D_80096F94, s);
                }
            }
        } else {
            s = func_80061EA4(buf, D_8018F710->f68, (u16 *)PC_ADDR(D_8018F710->f74[rank[0] - 1]));
            func_80066574(&D_80173CC0, D_80096F6C, 160, 110, 1, 1, s);
        }
        break;
    case 10:
        do {
            tx = D_8018F710;
            func_80066574(&D_80173CC0, D_80096F98, 160, 74, 1, 240, 26, D_801845A0->name, D_80096FA4, tx->f94, D_80096FA8, tx->f9C, D_80096FA4, tx->f98, D_80096FB0);
        } while (0);
        break;
    case 11:
        func_80066574(&D_80173CC0, D_80096FB4, 160, 120, 1, 1, D_80182EA8.f16F8[0]->name, D_80096FBC, D_80182EA8.f16F8[1]->name);
        break;
    }
    func_80065274(&D_80173CC0);
    { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x404240; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFCFFFFFF; g->w1 = 0xFFFE793C; }
    w = tw - q;
    if (w < 0) {
        w = 0;
    }
    func_80060960(&D_80173CC0, 1, 36, w, 3, 0, 0, 0, ((a / 2) << 24) | 0xFFFFFF, 0, 0, ((a / 2) << 24) | 0xFFFFFF);
    switch (D_80184580) {
    case 1:
    case 2:
        do {
            c3 = ((a / 2) << 24) | 0xFFFFFF;
            func_80060960(&D_80173CC0, 64, 113, 96, 2, 0, 0, 0, 0, c3, c3, 0);
        } while (0);
        do {
            func_80060960(&D_80173CC0, 160, 113, 96, 2, 0, 0, 0, c3, 0, 0, c3);
            func_80060960(&D_80173CC0, 104, 169, 56, 3, 0, 0, 0, 0, c3, c3, 0);
        } while (0);
        func_80060960(&D_80173CC0, 160, 169, 56, 3, 0, 0, 0, c3, 0, 0, c3);
        break;
    case 6:
    case 7:
    case 8:
    case 9:
        if (rank[0] < 0 || D_80184590 < 2) {
            c3 = ((a / 2) << 24) | 0xFFFFFF;
            func_80060960(&D_80173CC0, 64, 119, 96, 3, 0, 0, 0, 0, c3, c3, 0);
            func_80060960(&D_80173CC0, 160, 119, 96, 3, 0, 0, 0, c3, 0, 0, c3);
        }
        break;
    case 11:
        c3 = ((a / 2) << 24) | 0xFFFFFF;
        func_80060960(&D_80173CC0, 64, 129, 96, 3, 0, 0, 0, 0, c3, c3, 0);
        func_80060960(&D_80173CC0, 160, 129, 96, 3, 0, 0, 0, c3, 0, 0, c3);
        break;
    case 3:
    case 4:
    case 5:
        tot = 0;
        for (i = 0; i < D_80182EA8.f16E8; i++) {
            tot += D_80182EA8.f16F8[i]->f0;
        }
        for (i = 0; i < D_80182EA8.f16E8; i++) {
            c4 = ((a / 2) << 24) | 0xFFFFFF;
            x = ((f32)i / (D_80182EA8.f16E8 - 1) - 0.5f) * D_80182EA8.f16E8 * 50.0f + 160.0f;
            func_80060960(&D_80173CC0, x - 32, 191, 32, 3, 0, 0, 0, 0, c4, c4, 0);
            func_80060960(&D_80173CC0, x, 191, 32, 3, 0, 0, 0, c4, 0, 0, c4);
            if (tot != 0) {
                h = D_80182EA8.f16F8[i]->f0 * 100 / tot;
            } else {
                h = 100 / D_80182EA8.f16E8;
            }
            func_80060960(&D_80173CC0, x - 8, 160 - h, 16, h, 0, 0, 0, (a << 24) | 0xFFA080, (a << 24) | 0xFFA080, 0x800000, 0x800000);
            func_80060960(&D_80173CC0, x - 9, 160 - h, 1, h, 0, 0, 0, (a << 24) | 0xFFFFFF, (a << 24) | 0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
            func_80060960(&D_80173CC0, x + 8, 160 - h, 1, h, 0, 0, 0, (a << 24) | 0xFFFFFF, (a << 24) | 0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
            func_80060960(&D_80173CC0, x - 9, 159 - h, 18, 1, 0, 0, 0, (a << 24) | 0xFFFFFF, (a << 24) | 0xFFFFFF, (a << 24) | 0xFFFFFF, (a << 24) | 0xFFFFFF);
        }
        break;
    }
    func_8006114C(&D_80173CC0);
    return 1;
}
