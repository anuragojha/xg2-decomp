typedef struct {
    s32 f0;
    u8 pad4[8];
    f32 fC;
    u8 pad10[8];
    s32 f18;
    u8 trk[0x88];
    Vec3f p;
    Vec3f c;
    Vec3f nb;
    Vec3f v;
    u8 padD4[0x34];
} PK;
typedef struct { u8 pad0[1368]; s32 f558; u8 pad55C[44]; s32 f588; u8 pad58C[220]; } PL;
extern PK *P32 D_8016BE48;
extern Vec3f D_801602F0, D_801602FC, D_80160308, D_80160314;
extern PL D_80170880[];
void func_8013BEC0(s32);

void func_8013C178(s32 n) {
    { PK *k = &D_8016BE48[n]; k->f0 = 0; k->fC = -1.0f; k->f18 = 0; }
    { Vec3f *q = &D_8016BE48[n].p; *q = D_801602F0; }
    { Vec3f *q = &D_8016BE48[n].c; *q = D_801602FC; }
    { Vec3f *q = &D_8016BE48[n].nb; *q = D_80160308; }
    { Vec3f *q = &D_8016BE48[n].v; *q = D_80160314; }
    func_8013BEC0(n);
    D_80170880[n + 1].f588 = 3;
    D_80170880[n + 1].f558 = 255;
}