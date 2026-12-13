typedef struct { u8 pad0[0x18]; s32 f18; u8 pad1C[0x1C]; } HR;
typedef struct { f32 x, y, z; u8 padC[0x58C]; s32 f598; u8 pad59C[0xCC]; } PR;
typedef struct { f32 m[16]; Vec3f pos; Vec3f rot; f32 f58, f5C, f60; s32 f64, f68; f32 f6C; s32 f70, f74; u8 pad78[0x10]; u8 r, g, b; u8 pad8B; Vec3f f8C; f32 f98; Vec3f f9C; f32 fA8; s32 fAC; u8 padB0[0x1E8]; Vec3f t; u8 pad2A4[4]; s16 f2A8; u8 pad2AC[4]; void *P32 fn2B0, *P32 fn2B4; } SW;
extern PR D_80170880[];
extern s32 D_80091968;
SW *P32 func_800FF954(s32);
void func_801017AC();
void func_801019A0();
void func_8012A290(PR *, f32, f32, s32);
void func_800FDD50(Vec3f *, PR *, s32, HR *);
void func_80102668(PR *, f32, s32);
void func_800FE714(PR *, f32 *, f32);
void func_8005DF20(f32, f32, f32, f32, f32, f32, s32, s32, f32, s32);
float sqrtf(float);

void func_80101474(PR * P32 self, Vec3f * P32 at, Vec3f * P32 pos, Vec3f * P32 rot) {
    SW *s = func_800FF954(56);
    HR h;
    f32 d[3];
    f32 dist, k, lo, hi, r;
    s32 i, j;

    if (s == 0) {
        return;
    }
    s->fn2B0 = func_801017AC;
    s->fn2B4 = func_801019A0;
    s->f2A8 = 1;
    s->t = *at;
    s->pos = *pos;
    s->rot = *rot;
    s->f64 = 128;
    s->f68 = 255;
    s->r = 255;
    s->g = 128;
    s->b = 0;
    s->f70 = 0;
    s->f74 = 0;
    s->f6C = 0.0f;
    s->f58 = 0.1f;
    s->f5C = 4.0f;
    s->f60 = 0.1f;
    s->f8C = s->t;
    s->f98 = 100.0f;
    s->f9C = s->pos;
    s->fA8 = 0.5f;
    s->fAC = 0;
    dist = 0.0f;
    lo = 5.0f;
    hi = 20.0f;
    r = 768.0f;
    for (i = 0; i < D_80091968; i++) {
        if (&D_80170880[i] == self) {
            continue;
        }
        if (D_80170880[i].f598 == 1) {
            continue;
        }
        d[1] = s->t.x - D_80170880[i].x;
        d[0] = s->t.y - D_80170880[i].y;
        d[2] = s->t.z - D_80170880[i].z;
        dist = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
        if (dist < r) {
            func_8012A290(&D_80170880[i], 1.0f, 1.0f, 5);
            func_800FDD50(&s->t, &D_80170880[i], 1, &h);
            if (h.f18 <= 0) {
                k = (r - dist) / r;
                func_80102668(&D_80170880[i], 1.0f - k * 0.6f, 1);
                func_800FE714(&D_80170880[i], d, k * (hi - lo) + lo);
            }
        } else if (dist < r + r) {
            dist -= r;
            dist /= r;
            dist = 1.0f - dist;
            func_8012A290(&D_80170880[i], dist, 1.0f, 5);
        }
    }
    func_8005DF20(at->x, at->y, at->z, 0.0f, 0.0f, 0.0f, 63, 0, 1.0f, 80000);
}