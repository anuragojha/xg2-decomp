typedef struct { u8 pad0[4]; u16 f4; } HT;
typedef struct { f32 x, y, z; } V3;
typedef struct { s32 f0; s32 max[3]; s32 min[3]; u8 pad1C[0x28]; s32 f44; u8 pad48[4]; s32 f4C, f50; u8 pad54[0x10C]; s32 f160, f164; u8 pad168[0xC]; s32 f174; } BX;
typedef struct { f32 *P32 p1, *P32 p0; s32 r; f32 *P32 out; u8 pad10[0x20]; s32 f30, f34, f38; BX *P32 b; s32 f40, f44, f48; HT *P32 *P32 cur, *P32 *P32 end; s32 f54; V3 *P32 a; V3 *P32 c; s32 f60, f64; } CX;
extern CX D_801636B8;
extern s32 D_8016371C, D_80163B1C, D_801636A0, D_80164714, D_80091FD0, D_8017C958, D_80173C28;
extern HT *P32 D_80164718[], *P32 D_80164918[];
void func_800FABA4(CX *, s16 *);
void func_800576FC(s32, V3 *, V3 *);

void func_800FB74C(BX * P32 b, f32 * P32 p0, f32 * P32 p1, s32 r, f32 * P32 out, s32 a5) {
    V3 a;
    V3 c;
    V3 t;
    s16 k = 0;
    HT *P32 *h;

    if (!(p0[0] > b->max[0] + r || p0[0] < b->min[0] - r) || !(p0[1] > b->max[1] + r || p0[1] < b->min[1] - r) || !(p0[2] > b->max[2] + r || p0[2] < b->min[2] - r) || !(p1[0] > b->max[0] + r || p1[0] < b->min[0] - r) || !(p1[1] > b->max[1] + r || p1[1] < b->min[1] - r) || !(p1[2] > b->max[2] + r || p1[2] < b->min[2] - r)) {
        D_801636B8.f30 = b->f50;
        D_801636B8.f34 = b->f44;
        D_801636B8.f38 = b->f4C;
        D_80163B1C = 0;
        D_801636B8.b = b;
        D_801636B8.f40 = a5;
        D_801636B8.p1 = p1;
        D_801636B8.p0 = p0;
        D_801636B8.r = r;
        D_801636B8.out = out;
        D_801636A0 = 0;
        D_801636B8.f44 = b->f160;
        D_801636B8.f48 = b->f164;
        D_801636B8.cur = D_80164718;
        D_801636B8.end = D_80164718 + 128;
        D_80164714 = 0;
        D_801636B8.f60 = b->f174;
        a.x = a.y = a.z = 0.0f;
        c.x = c.y = c.z = 0.0f;
        D_801636B8.a = &a;
        D_801636B8.c = &c;
        D_801636B8.f54 = D_80091FD0;
        if (D_8017C958 == 0) {
            switch (D_80173C28) {
            case 1:
                D_801636B8.f64 = 3;
                break;
            case 2:
                D_801636B8.f64 = 2;
                break;
            case 3:
            default:
                D_8016371C = 1;
                break;
            }
        } else {
            D_801636B8.f64 = 3;
        }
        func_800FABA4(&D_801636B8, &k);
        func_800576FC(a5, &a, &t);
        out[0] += t.x;
        out[1] += t.y;
        out[2] += t.z;
        func_800576FC(a5, &c, &t);
        out[3] += t.x;
        out[4] += t.y;
        out[5] += t.z;
        for (h = D_80164718; h != D_801636B8.cur; h++) {
            (*h)->f4 &= 0x7FFF;
        }
    }
}
