typedef struct { s8 a, b, c; u8 d, e, f; } VR;
typedef struct { u8 pad0[4]; s16 idx; u8 pad6[4]; u8 r, g, b; u8 padD[7]; f32 f14; u8 pad18[0xC]; f32 x, y, z; u8 pad30[0xC]; f32 f3C; } VS;
extern VR D_8018D646[];
extern s32 D_8018D630;
f32 func_8007B5A8(f32);

#define MIN127(v) ((v) <= 127.0f ? (v) : 127.0f)
#define CL(d, v) { s8 *p = &(d); *p = MIN127(v) <= -127.0f ? -127 : (s8)MIN127(v); }

void func_800A21F8(VS * P32 s) {
    s8 *p = (s8 *)&D_8018D646[s->idx];
    VR *r = &D_8018D646[s->idx];
    f32 k, v;

    r->a = MIN127(s->x * 128.0f) <= -127.0f ? -127 : (s8)MIN127(s->x * 128.0f);
    CL(r->b, s->y * 128.0f);
    CL(r->c, s->z * 128.0f);
    k = s->f14;
    if (k > 1.001f) {
        if (func_8007B5A8(D_8018D630 * k * 0.0625f + s->f3C * 0.06981318f) > 0.0f) v = 1.0f;
        else v = 0.0f;
    } else if (k < 0.999f) {
        v = (func_8007B5A8(D_8018D630 / k * 0.0625f + s->f3C * 0.06981318f) + 1.0f) * 0.5f;
    } else {
        v = 1.0f;
    }
    { u8 *q = &r->d; *q = s->r * v; }
    { u8 *q = &r->e; *q = s->g * v; }
    { u8 *q = &r->f; *q = s->b * v; }
}
