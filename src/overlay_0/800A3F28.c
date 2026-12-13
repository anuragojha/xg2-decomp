/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z; } V3;
typedef struct { u8 pad0[4]; s16 type; u8 pad6[4]; u8 r, g, b, a; u8 padE[6]; f32 f14; V3 p0; V3 p1; V3 p2; } OB;
typedef struct { u8 pad0[0x20]; u8 *P32 dl; } DLS;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C114, D_8017C118, D_80091E70, D_80091E74, D_8018D630;
extern u8 *P32 D_8017C7F0;
extern u8 D_8017C1B0[];
extern u8 *P32 D_8018D6B4, *P32 D_8018D6B8, *P32 D_8018D6BC, *P32 D_8018D6C0, *P32 D_8018D6C4, *P32 D_8018D6CC, *P32 D_8018D6D0, *P32 D_8018D6D4;
extern u8 *P32 D_8018D6E0, *P32 D_8018D6E4, *P32 D_8018D6E8, *P32 D_8018D6EC, *P32 D_8018D6F0, *P32 D_8018D6F4, *P32 D_8018D6F8, *P32 D_8018D700, *P32 D_8018D708;
extern DLS *P32 D_8018D6C8;
extern f32 D_8018D718, D_8018D71C, D_8018D720, D_8018D724, D_8018D728, D_8018D72C;
extern V3 D_8018D648;
extern OB *P32 D_8018D644;
s16 func_80058940(s16);
s32 func_800A194C(OB *);
void func_800A2764(OB *, f32, f32, f32, f32, s32, s32, s32, s32);
void func_8007A6D8(MT *, void *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_80073368(Gfx *P32 *);
void func_800733A8(Gfx *P32 *);
void func_80074E6C(Gfx *P32 *, void *, s32, s32, s32, s32);
void func_800A3BE8(void);
void func_8007B4B4(void *, f32, f32, f32);
void func_80060DD8(Gfx *P32 *, s16, s16, s16, s16, s16, s32, s32, s32, s32, u32, u32, u32, u32, s32);
void func_8006114C(Gfx *P32 *);
void func_800A3658(OB *);
void func_800A38D8(OB *);
f32 fabsf(f32);

void func_800A3F28(OB * P32 o) {
    MT m;
    V3 s0;
    V3 s1;
    V3 s2;
    f32 t;
    f32 k;
    u8 *mtx;
    u32 c;

    if (o->type == 36 || o->type == 37) {
        s0.x = o->p0.x;
        s0.y = o->p0.y;
        s0.z = o->p0.z;
        s1.x = o->p1.x;
        s1.y = o->p1.y;
        s1.z = o->p1.z;
        s2.x = o->p2.x;
        s2.y = o->p2.y;
        s2.z = o->p2.z;
        t = o->f14;
        k = fabsf(t - 1.0f) * 0.01f;
        if (o->type == 36) {
            o->p0.x += (func_80058940(256) - 128) * k;
            o->p0.y += (func_80058940(256) - 128) * k;
            o->p0.z += (func_80058940(256) - 128) * k;
        } else {
            o->p1.x += (func_80058940(256) - 128) * k;
            o->p1.y += (func_80058940(256) - 128) * k;
            o->p1.z += (func_80058940(256) - 128) * k;
            o->p2.x += (func_80058940(256) - 128) * k;
            o->p2.y += (func_80058940(256) - 128) * k;
            o->p2.z += (func_80058940(256) - 128) * k;
        }
        o->f14 = 1.0f;
        if (func_800A194C(o) == 0) {
            return;
        }
        o->p0.x = s0.x;
        o->p0.y = s0.y;
        o->p0.z = s0.z;
        o->p1.x = s1.x;
        o->p1.y = s1.y;
        o->p1.z = s1.z;
        o->p2.x = s2.x;
        o->p2.y = s2.y;
        o->p2.z = s2.z;
        o->f14 = t;
    } else if ((o->type >= 43 && o->type <= 50) || o->type == 54) {
        t = o->f14;
        o->f14 = 1.0f;
        if (func_800A194C(o) == 0) {
            return;
        }
        o->f14 = t;
    } else if (o->type == 59) {
        t = o->f14;
        o->f14 = 1.0f;
        if (func_800A194C(o) == 0) {
            return;
        }
        o->f14 = t;
    } else if (o->type == 62) {
        t = o->f14;
        o->f14 = 0.035f;
        if (func_800A194C(o) == 0) {
            return;
        }
        o->f14 = t;
    } else if (func_800A194C(o) == 0) {
        return;
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD9FFFFFF; g->w1 = 0x20000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0xC8103078; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFC127FFF; g->w1 = 0xFFFFF238; }
    switch (o->type) {
    case 35:
        if (D_8018D6B4 != 0) {
            { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0xC8112058; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_8018D6B4; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0xC8103078; }
        }
        break;
    case 36:
        if (D_8018D6B8 != 0) {
            Gfx *g = D_80173CC0++;
            g->w0 = 0xDE000000;
            g->w1 = (u32)D_8018D6B8;
        }
        D_8018D648.x = o->p0.x;
        D_8018D648.y = o->p0.y;
        D_8018D644 = o;
        D_8018D648.z = o->p0.z;
        break;
    case 38:
        mtx = D_8017C1B0 + D_8017C114++ * 64 + D_80091E70 * 32;
        func_8007A6D8(&m, mtx, D_8018D718, D_8018D71C, D_8018D720, o->p0.x, o->p0.y, o->p0.z, D_8018D724, D_8018D728, D_8018D72C);
        { Gfx *g = D_80173CC0++; g->w0 = 0xDC08000A; g->w1 = (u32)mtx; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xDC08030A; g->w1 = (u32)(mtx + 16); }
        if (D_8018D6C0 != 0) {
            Gfx *g = D_80173CC0++;
            g->w0 = 0xDE000000;
            g->w1 = (u32)D_8018D6C0;
        }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0xC81049D8; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFC527FFF; g->w1 = 0xFFFFFA38; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = (o->r << 24) | (o->g << 16) | (o->b << 8) | o->a; }
        if (D_8018D6C4 != 0) {
            Gfx *g = D_80173CC0++;
            g->w0 = 0xDE000000;
            g->w1 = (u32)D_8018D6C4;
        }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0xC8103078; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFC127FFF; g->w1 = 0xFFFFF238; }
        break;
    case 37:
        if (D_8018D6BC != 0) {
            Gfx *g = D_80173CC0++;
            g->w0 = 0xDE000000;
            g->w1 = (u32)D_8018D6BC;
        }
        break;
    case 40:
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_8018D6E8; }
        func_800A2764(o, 221.67474f, -520.6772f, -299.2017f, 7.0f, 0, 64, 255, 192);
        func_800A2764(o, -240.95352f, -525.10376f, -297.02484f, 7.0f, 0, 64, 255, 192);
        func_800A2764(o, 210.4997f, -542.7765f, 752.12775f, 7.0f, 0, 64, 255, 192);
        func_800A2764(o, -214.46085f, -538.35016f, 743.2467f, 7.0f, 0, 64, 255, 192);
        break;
    case 41:
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x0C192078; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_8018D6EC; }
        func_800A2764(o, 5.018323f, 3.601078f, 1650.21f, 16.0f, 255, 128, 0, 224);
        break;
    case 52:
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFC127FFF; g->w1 = 0xFFFFF238; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_8018D6F0; }
        func_800A2764(o, 232.15376f, -101.85913f, 947.7556f, 10.0f, 0, 100, 200, 192);
        func_800A2764(o, -238.86884f, -101.85895f, 942.162f, 10.0f, 0, 100, 200, 192);
        break;
    case 53:
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_8018D6F4; }
        func_800A2764(o, 8.865246f, -61.235947f, 1757.8309f, 32.0f, 0, 0, 255, 192);
        break;
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
    case 48:
    case 49:
    case 50:
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFC127E0C; g->w1 = 0xFFFFF3F8; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = ((((o->f14 - 1.0f) * 255.0f) <= 255.0f ? ((o->f14 - 1.0f) * 255.0f) : 255.0f) <= 0.0f) ? 0 : (s32)(((o->f14 - 1.0f) * 255.0f) <= 255.0f ? ((o->f14 - 1.0f) * 255.0f) : 255.0f) & 0xFF; }
        if (D_8018D6C8 != 0 && 1.01f < o->f14) {
            if (o->type == 43) {
                mtx = D_8017C1B0 + D_8017C114++ * 64 + D_80091E70 * 32;
                func_8007A6D8(&m, mtx, D_8018D718, D_8018D71C, D_8018D720, o->p0.x, o->p0.y, o->p0.z, D_8018D724, D_8018D728, D_8018D72C);
                { Gfx *g = D_80173CC0++; g->w0 = 0xDC08000A; g->w1 = (u32)mtx; }
                { Gfx *g = D_80173CC0++; g->w0 = 0xDC08030A; g->w1 = (u32)(mtx + 16); }
                if (D_8018D630 < 120) {
                    { Gfx *g = D_80173CC0++; g->w0 = 0xE2001D00; g->w1 = 4; }
                    { Gfx *g = D_80173CC0++; g->w0 = 0xEE000000; g->w1 = 0x300000; }
                }
                { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_8018D6C8->dl; }
                { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
                { Gfx *g = D_80173CC0++; g->w0 = 0xEE000000; g->w1 = 0x200000; }
            }
            { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)((u8 *P32 *)D_8018D6C8)[o->type - 43]; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE2001D00; g->w1 = 0; }
        }
        break;
    case 51:
        if (D_8018D700 != 0) {
            { Gfx *g = D_80173CC0++; g->w0 = 0xD9FCF9FF; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xD7000002; g->w1 = 0xFFFFFFFF; }
            func_80073368(&D_80173CC0);
            { Gfx *g = D_80173CC0++; g->w0 = 0xE2001D00; g->w1 = 4; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xEE000000; g->w1 = 0x70000000; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x00553078; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xFC119623; g->w1 = 0xFF2FFFFF; }
            c = (s32)((o->f14 - 1.0f) * 208.0f) & 0xFF;
            { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = (c << 24) | (c << 16) | (c << 8) | 0xFF; }
            func_80074E6C(&D_80173CC0, D_8018D700, 0, 560, 400, 0x10000);
            func_800733A8(&D_80173CC0);
            { Gfx *g = D_80173CC0++; g->w0 = 0xE3000A01; g->w1 = 0x100000; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE2001D00; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xD9FFFFFF; g->w1 = 0x30400; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xD7000002; g->w1 = 0x80008000; }
        }
        break;
    case 55:
        if (D_8018D6CC != 0) {
            { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_8018D6CC; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xD9FCFFFF; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xD7000002; g->w1 = 0xFFFFFFFF; }
            func_800A3BE8();
            { Gfx *g = D_80173CC0++; g->w0 = 0xE3000A01; g->w1 = 0x100000; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE2001D00; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xD9FFFFFF; g->w1 = 0x30400; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xD7000002; g->w1 = 0x80008000; }
        }
        break;
    case 56:
    case 57:
    case 58:
    case 63:
    case 64:
        if (D_8018D708 != 0) {
            { Gfx *g = D_80173CC0++; g->w0 = 0xD9FCF9FF; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xD7000002; g->w1 = 0xFFFFFFFF; }
            func_80073368(&D_80173CC0);
            { Gfx *g = D_80173CC0++; g->w0 = 0xE2001D00; g->w1 = 4; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xEE000000; g->w1 = 0xFE000000; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x00553078; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xFC157E2A; g->w1 = 0xFFFFF3F9; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = (u32)((o->f14 - 1.0f) * 255.0f) | ~0xFF; }
            switch (o->type) {
            case 64:
                func_80074E6C(&D_80173CC0, D_8018D708, 0, 72, 336, 0x10000);
                break;
            case 63:
                func_80074E6C(&D_80173CC0, D_8018D708, 1, 424, 336, 0x10000);
                break;
            case 58:
                func_80074E6C(&D_80173CC0, D_8018D708, 2, 544, 336, 0x10000);
                break;
            case 57:
                func_80074E6C(&D_80173CC0, D_8018D708, 3, 676, 336, 0x10000);
                break;
            case 56:
                func_80074E6C(&D_80173CC0, D_8018D708, 4, 792, 336, 0x10000);
                break;
            }
            func_800733A8(&D_80173CC0);
            { Gfx *g = D_80173CC0++; g->w0 = 0xE3000A01; g->w1 = 0x100000; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE2001D00; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xD9FFFFFF; g->w1 = 0x30400; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xD7000002; g->w1 = 0x80008000; }
        }
        break;
    case 59:
        if (D_8018D6D0 != 0) {
            { Gfx *g = D_80173CC0++; g->w0 = 0xFC127FFF; g->w1 = 0xFFFFF438; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE3001001; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xFD100000; g->w1 = (u32)D_8018D6E0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xF5100000; g->w1 = 0x07080200; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE6000000; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xF3000000; g->w1 = 0x071FF080; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xF5102000; g->w1 = 0x00080200; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xF2000000; g->w1 = 0x000FC01C; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xFD900000; g->w1 = (u32)D_8018D6E4; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xF5900100; g->w1 = 0x07080200; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE6000000; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xF3000000; g->w1 = 0x070FF100; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xF5881100; g->w1 = 0x01080200; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xF2000000; g->w1 = 0x010FC01C; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xF2000000 | (((u32)((o->f14 - 1.0f) * 256.0f) & 0xFFF) << 12); g->w1 = 0x010FC01C; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_8018D6D0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE3001001; g->w1 = 0x8000; }
        }
        break;
    case 60:
        if (D_8018D6D4 != 0) {
            mtx = D_8017C1B0 + D_8017C114++ * 64 + D_80091E70 * 32;
            func_8007A6D8(&m, mtx, D_8018D718, D_8018D71C, D_8018D720, o->p0.x, o->p0.y, o->p0.z, D_8018D724, D_8018D728, D_8018D72C);
            { Gfx *g = D_80173CC0++; g->w0 = 0xDC08000A; g->w1 = (u32)mtx; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xDC08030A; g->w1 = (u32)(mtx + 16); }
            func_8007B4B4(D_8017C7F0 + D_8017C118 * 128 + D_80091E70 * 64, 0.0f, 0.0f, -D_80091E74 * 5);
            { Gfx *g = D_80173CC0++; g->w0 = 0xDA380001; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64); }
            { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_8018D6D4; }
        }
        break;
    case 54:
        if (0.01f < o->f14) {
            { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xD9FFF9FF; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x0C1849D8; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xFC11FFFF; g->w1 = 0xFFFFF638; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = ((u32)(o->f14 * 255.0f) & 0xFF) | 0x80808000; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE2001D00; g->w1 = 4; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xEE000000; g->w1 = 0x100000; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xFD100000; g->w1 = (u32)(D_8018D6F8 + 0x800); }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE8000000; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xF5000100; g->w1 = 0x07000000; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE6000000; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xF0000000; g->w1 = 0x073FC000; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xFD500000; g->w1 = (u32)D_8018D6F8; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xF5500000; g->w1 = 0x07054060; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE6000000; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xF3000000; g->w1 = 0x073FF100; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xF5481000; g->w1 = 0x00054060; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xF2000000; g->w1 = 0x000FC07C; }
            func_80060DD8(&D_80173CC0, -4096, -36, 8192, 72, 0, 0, 0, 0x7FFF, 0x1000, 0, 0, 0, 0, 0);
            func_8006114C(&D_80173CC0);
            { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xD9FFFFFF; g->w1 = 0x400; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0xC8103078; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE2001D00; g->w1 = 0; }
        }
        break;
    case 61:
        func_800A3658(o);
        break;
    case 62:
        func_800A38D8(o);
        break;
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
}
