typedef struct { u8 pad[80]; s32 x50; u8 pad2[268]; s32 x160; s32 x164; s32 x168; } S;
typedef struct { s16 a; s16 b; s32 c; } B8;
extern s32 D_8017CCB4;
void func_8004F31C(s32, B8 *, s32, s32);
void func_8004F3B8(s32, B8 *, s32);
void func_8004F440(S * P32 s) {
    B8 buf;
    B8 *b = &buf;
    s32 x;
    s32 c = s->x160;
    b->a = 0;
    x = s->x50;
    D_8017CCB4 = 0;
    func_8004F31C(x, b, c, s->x164);
    if (s->x168 != 0) {
        func_8004F3B8(x, b, s->x168);
    }
}
