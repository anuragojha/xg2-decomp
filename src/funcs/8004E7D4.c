typedef struct { u8 col[3]; u8 pad1; u8 colc[3]; u8 pad2; } AmbL;
typedef struct { u8 col[3]; u8 pad1; u8 colc[3]; u8 pad2; s8 dir[3]; u8 pad3; u8 pad4[4]; } DirL;
typedef struct { AmbL a; DirL l[7]; } Lights7X;

void func_8004E7D4(Lights7X * P32 p) {
    s32 i;

    p->a.col[0] = 0;
    p->a.col[1] = 0;
    p->a.col[2] = 0;
    p->a.colc[0] = 0;
    p->a.colc[1] = 0;
    p->a.colc[2] = 0;
    for (i = 0; i < 7; i++) {
        p->l[i].col[0] = 0;
        p->l[i].col[1] = 0;
        p->l[i].col[2] = 0;
        p->l[i].colc[0] = 0;
        p->l[i].colc[1] = 0;
        p->l[i].colc[2] = 0;
        p->l[i].dir[0] = 73;
        p->l[i].dir[1] = 73;
        p->l[i].dir[2] = 73;
    }
}
