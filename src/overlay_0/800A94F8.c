/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z; } CAM;
typedef struct { u8 pad0[0xC]; f32 x, y, z; Gfx *P32 f18; u8 pad1C[8]; MT m; s16 f64, f66, f68; u8 pad6A[2]; f32 f6C, f70; u8 pad74[4]; u16 f78, f7A; s16 f7C; u8 f7E, f7F, f80, f81, f82, f83; } OB;
extern Gfx *P32 D_80178690;
extern s32 D_8017C118, D_800B3228, D_8017C8A4;
extern u8 *P32 D_8017C7F0;
extern u32 D_8018D7D8, D_8018D7DC;
extern u8 D_80093A98[], D_800B3980[], D_800B4040[];
f32 sqrtf(f32);
void func_80056788(f32 *, f32 *, f32 *);
void func_80056E5C(MT *, f32, f32, f32);
void func_80056980(MT *, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056C2C(MT *, void *, f32, f32, f32);

typedef struct { u8 pad0[0x18]; Gfx *P32 f18; } HD;

void func_800A94F8(CAM * P32 cam, HD * P32 h, s32 idx) {
    OB *o = (OB *)h;
    MT m1;
    MT m2;
    f32 d[3];
    f32 n[3];
    f32 r, dist, dt;
    s32 a, b;

    d[0] = o->x - cam->x;
    d[1] = o->y - cam->y;
    d[2] = o->z - cam->z;
    r = o->f6C * 50.0f;
    n[0] = o->f64;
    n[1] = o->f66;
    n[2] = o->f68;
    dist = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    func_80056788(&n[0], &n[1], &n[2]);
    dt = n[0] * d[0] + n[1] * d[1] + n[2] * d[2];
    if (dt < 0.0f) {
        dt = -dt;
    }
    if (dt < 512.0f) {
        a = 0;
    } else if (dt < 1024.0f) {
        a = (dt - 512.0f) * 0.5f;
    } else {
        a = 255;
    }
    dist -= r;
    if (dist < 0.0f) {
        b = 0;
    } else if (dist < 512.0f) {
        b = dist * 0.5f;
    } else {
        b = 255;
    }
    if (a < b) {
        a = b;
    }
    h->f18 = D_80178690;
    if (o->f7C != D_8017C8A4) {
        o->f7C = D_8017C8A4;
        func_80056E5C(&m1, o->f6C, o->f6C, o->f6C);
        func_80056980(&m2, o->f70);
        func_80056EA8(&m1, &m2, &m2);
        func_80058294(&m1, o->f64, o->f66, o->f68, o->f64, o->f68, -o->f66);
        func_80056EA8(&m2, &m1, &o->m);
    }
    func_80056C2C(&o->m, D_8017C7F0 + D_8017C118 * 128 + idx * 64, o->x - cam->x, o->y - cam->y, o->z - cam->z);
    { Gfx *g = D_80178690++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + idx * 64); }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093A98; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_800B3980; }
    if (D_800B3228 != 0) {
        Gfx *g = D_80178690++; g->w0 = 0xE200001C; g->w1 = 0xC81049D8;
    } else {
        Gfx *g = D_80178690++; g->w0 = 0xE200001C; g->w1 = 0xC8104340;
    }
    { Gfx *g = D_80178690++; g->w0 = 0xFD900000; g->w1 = D_8018D7D8; }
    { Gfx *g = D_80178690++; g->w0 = 0xF5900000; g->w1 = 0x07018060; }
    { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF3000000; g->w1 = 0x073FF200; }
    { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF5800800; g->w1 = 0x00018060; }
    { Gfx *g = D_80178690++; g->w0 = 0xF2000000; g->w1 = 0x000FC0FC; }
    { Gfx *g = D_80178690++; g->w0 = 0xFD900000; g->w1 = D_8018D7DC; }
    { Gfx *g = D_80178690++; g->w0 = 0xF5900100; g->w1 = 0x07018060; }
    { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF3000000; g->w1 = 0x073FF200; }
    { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF5800900; g->w1 = 0x01018060; }
    { Gfx *g = D_80178690++; g->w0 = 0xF2000000; g->w1 = 0x010FC0FC; }
    { Gfx *g = D_80178690++; g->w0 = 0xF2000000 | ((o->f78 & 0xFFF) << 12) | (o->f7A & 0xFFF); g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xFB000000; g->w1 = (o->f7E << 24) | (o->f7F << 16) | (o->f80 << 8) | 0xFF; }
    { Gfx *g = D_80178690++; g->w0 = 0xFA000000; g->w1 = (o->f81 << 24) | (o->f82 << 16) | (o->f83 << 8) | (a & 0xFF); }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_800B4040; }
    { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
}
