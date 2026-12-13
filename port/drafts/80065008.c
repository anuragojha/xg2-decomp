#ifdef TARGET_PC /* MSVC packs bitfields from the low bit: same 16-bit layout as GCC on the N64 (read by 8006541C) */
typedef struct { u16 col : 4; u16 idx : 12; s16 f2; s16 f4; } G6;
#else
typedef struct { u16 idx : 12; u16 col : 4; s16 f2; s16 f4; } G6;
#endif
typedef struct { s32 a, b, c; } T12; extern u16 D_8018240C, D_80182458, D_80182414, D_80182402; extern s32 D_80182400, D_801823FC; extern s32 D_80182418[]; extern T12 *P32 D_80182410; extern G6 *P32 D_80182408; 
#ifdef TARGET_PC
#define D_80182402 (*(u16 *)&D_80182400) /* the word's low half: N64 +2, PC +0 */
#endif
s32 func_80065008(s32 a0_A, s32 a1, s16 x, s16 y_A, s32 col) { s32 a0 = a0_A; s16 y = y_A; u32 i; G6 *g; T12 *t; s32 n; if ((u16)(x + 320) > 960 || y < -240 || y > 480) { return 1; } if (D_8018240C >= 1024) { return 0; } if (D_80182400 < 0 || col != D_801823FC) { for (i = 0; i < D_80182458; i++) { if (D_80182418[i] == col) { break; } } if (i >= D_80182458) { if (i >= 16) { return 0; } D_80182418[i] = col; D_80182458++; } D_80182400 = i; D_801823FC = col; } for (i = 0; i < D_80182414; i++) { if (D_80182410[i].c == a0 && D_80182410[i].b == a1) { break; } } if (i >= D_80182414) { if (i >= 64) { return 0; } D_80182410[i].a = 0; D_80182410[i].b = a1; D_80182410[i].c = a0; D_80182414++; } t = &D_80182410[i]; n = D_8018240C; g = &D_80182408[D_8018240C++]; g->idx = t->a; g->f2 = x; g->f4 = y; g->col = D_80182402; t->a = n; return 1; }
