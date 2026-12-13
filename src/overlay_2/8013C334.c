/* CC_FLAGS: -fforce-addr */
typedef struct { s16 f0, idx, f4, f6; Vec3f a[2], b[2], c[2], d[2]; u8 pad68[0x20]; } TP;
typedef struct {
    s32 f[7];
    TP trk;
    u8 padA4[0x64];
} PK;
typedef struct { u8 pad0[944]; TP trk; u8 pad438[296]; s32 f560; u8 pad564[40]; f32 f58C; u8 pad590[216]; } PL;
extern PK *P32 volatile D_8016BE48;
extern volatile s32 D_8016BE4C, D_8016BE50, D_8016BE54;
extern Vec3f D_801602F0, D_801602FC;
extern PL D_80170880[];
extern s32 D_80091968;
void func_8005252C(PL *, Vec3f *, Vec3f *, s32);
void func_8013C178(s32);

void func_8013C334(void) {
    s32 i;
    s32 *q;

    D_80091968 = 8;
    for (i = 0; i < 7; i++) {
        func_8005252C(&D_80170880[i + 1], &D_801602FC, &D_801602F0, 1);
        D_80170880[i + 1].f560 = i + 1;
        D_80170880[i + 1].f58C = 1.0f;
        { PK *b = D_8016BE48; PK *pk = b + i; pk->trk = D_80170880[i + 1].trk; }
        func_8013C178(i);
    }
    D_8016BE54 = 0;
    D_8016BE4C = 0;
    q = (s32 *)&D_8016BE48[7];
    q[0] = 0;
    q[1] = 0;
    q[2] = 0;
    q[3] = 0;
    q[4] = 0;
    q[5] = 0;
    q[6] = 0;
    q[7] = 0;
    D_8016BE50 = 0;
    q[8] = 0;
}