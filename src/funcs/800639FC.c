extern s32 D_8004B658;
typedef struct { s32 a; s32 b; s32 c; s32 d; } TAB16;
extern TAB16 *P32 D_80092D38;
s32 func_800639FC(s32 i) { return D_8004B658 + D_80092D38[i].a; }
