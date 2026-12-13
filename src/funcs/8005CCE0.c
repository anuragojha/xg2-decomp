extern s32 D_80092828;
extern s32 D_8009282C;
extern s32 D_80092840;
typedef struct { s32 a; s16 b; s16 pad; f32 c; s32 d; u8 e; u8 g; u8 pad2[2]; } R;
extern R D_80180B38[];
s32 func_8005CCE0(s32 a0, f32 a1, s32 a2, s32 a3, s32 a4) { s32 id; s32 i = D_8009282C; s32 n = i + 1; if (n >= 128) { n = 0; } if (n == D_80092828) { return 0; } id = D_80092840++; if (D_80092840 <= 0) { D_80092840 = 1; } D_80180B38[i].e = a3; D_80180B38[i].a = id; D_80180B38[i].b = 1; D_80180B38[i].pad = a0; D_80180B38[i].c = a1; D_80180B38[i].d = a2; D_80180B38[D_8009282C].g = a4; D_8009282C = n; return id; }
