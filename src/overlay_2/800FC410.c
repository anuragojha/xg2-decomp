typedef struct {
    u8 pad0[4];
    u16 f4;
}
HT;
typedef struct {
    f32 v[3];
}
V3;
typedef struct {
    s32 f0;
    s32 max[3];
    s32 min[3];
    u8 pad1C[0x28];
    s32 f44;
    u8 pad48[4];
    s32 f4C, f50;
    u8 pad54[0x10C];
    s32 f160, f164;
}
BX;
typedef struct {
    V3 *P32 p1, *P32 p0;
    s32 r, fC;
    u8 pad10[0x20];
    s32 f30, f34, f38;
    BX *P32 b;
    s32 f40, f44, f48;
    HT *P32 *P32 cur, *P32 *P32 end;
}
CX;
extern CX D_801636B8;
extern s32 D_80163B1C, D_801636A0, D_80164714;
extern HT *P32 D_80164718[], *P32 D_80164918[];
void func_800FBACC(CX *, s16 *, s32);
void func_800FC410(BX * P32 b, V3 * P32 p0, V3 * P32 p1, s32 r, s32 a4, s32 a5) {
    s16 k = 0;
    HT *P32 *h;
    D_80163B1C = b->f44;
    D_801636A0 = b->f50;
    D_80164714 = b->f4C;
    if (!(p0->v[0] > b->max[0] + r || p0->v[0] < b->min[0] - r) || !(p0->v[1] > b->max[1] + r || p0->v[1] < b->min[1] - r) || !(p0->v[2] > b->max[2] + r || p0->v[2] < b->min[2] - r) || !(p1->v[0] > b->max[0] + r || p1->v[0] < b->min[0] - r) || !(p1->v[1] > b->max[1] + r || p1->v[1] < b->min[1] - r) || !(p1->v[2] > b->max[2] + r || p1->v[2] < b->min[2] - r)) {
        D_801636B8.b = b;
        D_801636B8.f40 = a5;
        D_801636B8.p1 = p1;
        D_801636B8.p0 = p0;
        D_801636B8.r = r;
        D_801636B8.fC = a4;
        D_801636B8.f30 = D_801636A0;
        D_801636B8.f34 = D_80163B1C;
        D_801636B8.f38 = D_80164714;
        D_801636B8.f44 = b->f160;
        D_801636B8.f48 = b->f164;
        D_801636B8.cur = D_80164718;
        D_801636B8.end = D_80164718 + 128;
        func_800FBACC(&D_801636B8, &k, D_801636A0);
        for (h = D_80164718; h != D_801636B8.cur; h++) (*h)->f4 &= 0x7FFF;
    }
}
