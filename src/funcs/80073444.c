typedef struct { u16 a, b, c, d; u8 pad[16]; } T; void func_80073444(T * P32 t, s32 i, u16 * P32 a, u16 * P32 b, u16 * P32 c, u16 * P32 d) { t += i; *a = t->a; *b = t->b; *c = t->c; *d = t->d; }
