typedef struct { u8 pad[8]; s32 f8; } T8;
typedef struct { u8 pad[2944]; s32 sel; u8 pad2[2932]; T8 *P32 ptrs[4]; } GS;
typedef struct { u8 pad[8]; s32 f8; u8 padC[9]; u8 name[32]; } NM;
extern GS D_80182EA8;
extern u8 D_8009330C[];
extern NM D_801845E0;
extern NM *P32 D_801845A4;
u16 *P32 func_80061894(s32);

void func_800DED54(void) {
    T8 *t;
    u16 *str;
    s32 i;

    D_801845E0.f8 = D_8009330C[D_80182EA8.sel];
    t = D_80182EA8.ptrs[0];
    if (D_801845E0.f8 == t->f8 % 13) {
        D_801845E0.f8 = 9;
    }
    if (t->f8 >= 13) {
        D_801845E0.f8 += 13;
    }
    str = func_80061894(D_801845E0.f8 % 13 + 8);
    for (i = 0; str[i] != 0; i++) {
        D_801845E0.name[i] = str[i];
    }
    D_801845E0.name[i] = 0;
    D_801845A4 = &D_801845E0;
}