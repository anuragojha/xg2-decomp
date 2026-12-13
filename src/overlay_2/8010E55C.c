typedef struct { s16 f0, idx, n[2]; Vec3f a[2], b[2], c[2], d[2]; f32 len[2], t[2], f78, f7C; s32 f80; u8 pad84[4]; } TP;
typedef struct {
    u8 pad0[0x40];
    Vec3f f40;
    u8 pad4C[0x2D8];
    s32 f324;
    u8 pad328[0xC];
    Vec3f dir;
    u8 pad340[0x70];
    TP trk;
    u8 pad438[0x230];
} PR;
typedef struct { u8 pad[0x10]; s32 f10; u8 pad14[4]; s32 f18; } RS;
typedef struct {
    Vec3f f0;
    Vec3f fC;
    u8 pad18[8];
    u8 f20, f21, f22;
    u8 pad23;
    Vec3f f24;
    f32 f30;
    Vec3f f34;
    f32 f40;
    s32 f44;
    u8 pad48[4];
    Vec3f f4C[16];
    s16 f10C[3][16][3];
    s32 f22C;
    s32 f230;
    PR *P32 f234;
    s32 f238;
    f32 f23C, f240, f244;
    u8 pad248[4];
    s16 f24C, f24E, f250, f252, f254, f256, f258, f25A, f25C, f25E;
    u8 pad260[2];
    u16 f262; s16 f264, f266, f268, f26A, f26C, f26E, f270;
    u8 pad272[0x26];
    Vec3f f298;
    u8 pad2A4[4];
    u16 f2A8;
    u8 pad2AA[6];
    void *P32 f2B0;
    void *P32 f2B4;
    s32 f2B8;
} OB;
extern s32 D_80091968;
extern PR D_80170880[];
extern RS *P32 D_8017CA94[], *P32 D_8017CA98[], *P32 D_8017CAA0[];
OB *P32 func_800FF954(s32);
s16 func_80058940(s32);
void func_8005E04C(PR *, s32, f32, s32);
void func_8009B718(PR *, OB *, s32);
void func_8010E9EC();
void func_8010F9BC();

OB *P32 func_8010E55C(PR * P32 a, Vec3f * P32 pos, s32 arg2, s16 arg3, s32 arg4) {
    OB *o;
    OB *q;
    s32 i, j;
    s16 v, r;
    f32 *d, *c;

    o = func_800FF954(a->f324);
    if (o == 0) {
        return 0;
    }
    o->f2B0 = func_8010E9EC;
    o->f2B4 = func_8010F9BC;
    o->f2A8 |= 3;
    o->f298.x = pos->x;
    o->f298.y = pos->y;
    o->f298.z = pos->z;
    q = o;
    q->f266 = 0;
    for (i = 0; i < D_80091968; i++) {
        if (&D_80170880[i] == a) {
            q->f266 = 1 << i;
            break;
        }
    }
    q->f234 = a;
    q->f262 = a->f324;
    q->f25E = 0;
    q->f25C = 16;
    q->f25A = 0;
    q->f256 = func_80058940(-0x8000);
    if (func_80058940(2) != 0) {
        q->f258 = 4096;
    } else {
        q->f258 = -4096;
    }
    q->f264 = 600;
    q->f26A = 4;
    q->f23C = 50.0f;
    q->f240 = 12.5f;
    q->f244 = -(q->f23C * 0.07692308f);
    switch ((s16)q->f262) {
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        q->f252 = 2;
        q->f254 = 3;
        q->f22C = D_8017CA94[0]->f10;
        q->f238 = 0;
        q->f268 = 120;
        break;
    case 4:
    case 5:
    case 6:
        q->f252 = 5;
        q->f254 = 1;
        q->f22C = D_8017CAA0[0]->f10;
        q->f23C = 40.0f;
        q->f25A = 1;
        q->f240 = 13.333334f;
        q->f244 = -(q->f23C * 0.14285715f);
        break;
    case 12:
    case 13:
        q->f252 = 6;
        q->f254 = 1;
        q->f25A = 1;
        q->f22C = D_8017CA98[0]->f18;
        q->f26A = 2;
        d = &a->dir.x;
        c = (f32 *)PC_ADDR((a->trk.idx * 12 + (s32)a + 1000));
        if (d[0] * c[0] + d[1] * c[1] + d[2] * c[2] < 0.0f) {
            q->f270 = -70;
        } else {
            q->f270 = 70;
        }
        break;
    }
    q->f0.x = a->dir.x * 150.0f;
    q->f0.y = a->dir.y * 150.0f;
    q->f0.z = a->dir.z * 150.0f;
    q->fC = a->f40;
    q->f230 = 0;
    for (i = 0; i < 16; i++) {
        q->f4C[i].x = pos->x;
        q->f4C[i].y = pos->y;
        q->f4C[i].z = pos->z;
        for (j = 0; j < 3; j++) {
            q->f10C[j][i][0] = 0;
            q->f10C[j][i][1] = 0;
            q->f10C[j][i][2] = 0;
        }
    }
    q->f26C = arg3;
    if (arg4 != 0) {
        o->f2B8 = 0;
        if ((u16)(q->f262 - 7) < 5) {
            func_8005E04C(a, 61, 1.0f, 0x10000);
        } else if ((u16)(q->f262 - 4) < 3) {
            func_8005E04C(a, 61, 1.3f, 0x10000);
        } else if ((u16)(q->f262 - 12) < 2) {
            func_8005E04C(a, 61, 0.9f, 0x10000);
        }
    } else {
        o->f2B8 = -1;
    }
    q->f24C = a->trk.idx;
    q->f24E = a->trk.n[0];
    q->f250 = a->trk.n[1];
    q->f26E = -1;
    q->f20 = 255;
    q->f21 = 255;
    q->f22 = 255;
    q->f24 = o->f298;
    q->f30 = 1000000.0f;
    q->f34 = q->f0;
    q->f40 = 0.5f;
    q->f44 = 1;
    if (q->f262 == 12 || q->f262 == 13) {
        func_8009B718(a, o, 0);
    }
    return o;
}
