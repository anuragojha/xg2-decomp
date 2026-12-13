typedef struct { u8 pad0[0x18]; s32 f18; u8 pad1C[0x1C]; } HR;
typedef struct { f32 x, y, z; u8 padC[0x58C]; s32 f598; u8 pad59C[0xCC]; } PR;
typedef struct { f32 m[16]; Vec3f pos; Vec3f rot; f32 f58, f5C, f60, f64; s32 f68, f6C, f70; f32 f74; s32 f78, f7C; u8 pad80[0x10]; u8 r, g, b; u8 pad93; Vec3f f94; f32 fA0; Vec3f fA4; f32 fB0; s32 fB4; u8 padB8[0x1E0]; Vec3f t; u8 pad2A4[4]; s16 f2A8; u8 pad2AC[4]; void *P32 fn2B0, *P32 fn2B4; } SW;
extern PR D_80170880[];
extern s32 D_80091968;
SW *P32 func_800FF954(s32);
void func_80102000();
void func_80102220();
void func_8012A290(PR *, f32, f32, s32);
void func_800FDD50(Vec3f *, PR *, s32, HR *);
void func_80102668(PR *, f32, s32);
void func_800FE714(PR *, f32 *, f32);
void func_8005DF20(f32, f32, f32, f32, f32, f32, s32, s32, f32, s32);
float sqrtf(float);

void func_80101CC0(PR * P32 self, Vec3f * P32 at, Vec3f * P32 pos, Vec3f * P32 rot) {
    SW *s = func_800FF954(57);
    HR h;
    f32 d[3];
    f32 dist, k, lo, hi, r;
    s32 i, j;

    if (s == 0) {
        return;
    }
    s->fn2B0 = func_80102000;
    s->fn2B4 = func_80102220;
    s->f2A8 = 1;
    s->t = *at;
    s->pos = *pos;
    s->rot = *rot;
    s->f68 = 128;
    s->f6C = 255;
    s->f70 = 255;
    s->r = 255;
    s->g = 128;
    s->b = 0;
    s->f78 = 0;
    s->f7C = 0;
    s->f74 = 0.0f;
    s->f58 = 0.1f;
    s->f5C = 8.0f;
    s->f60 = 0.1f;
    s->f64 = 0.1f;
    s->f94 = s->t;
    s->fA0 = 100.0f;
    s->fA4 = s->pos;
    s->fB0 = 0.5f;
    s->fB4 = 0;
    dist = 0.0f;
    lo = 5.0f;
    hi = 30.0f;
    r = 1024.0f;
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
                func_80102668(&D_80170880[i], 1.0f - k * 0.8f, 1);
                func_800FE714(&D_80170880[i], d, k * (hi - lo) + lo);
            }
        } else if (dist < r + r) {
            dist -= r;
            dist /= r;
            dist = 1.0f - dist;
            func_8012A290(&D_80170880[i], dist, 1.0f, 5);
        }
    }
    func_8005DF20(at->x, at->y, at->z, 0.0f, 0.0f, 0.0f, 63, 0, 0.8f, 85000);
}