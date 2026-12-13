typedef struct { s32 val; u8 pad4[3]; u8 num; u8 pad8[13]; u8 name[11]; s32 done; u8 pad24[56]; } EN;
typedef struct { s32 f0; u8 pad[4368]; EN e[16]; } GS;
extern GS D_80182EA8;
extern u8 *P32 D_800E6E38;
extern s32 D_800E6E34, D_80092CC4, D_800E1F48;
void func_800CCB8C(void);

void func_800DFDB0(s32 ok, EN * P32 m) {
    s32 i;
    s32 n;

    if (ok != 0) {
        for (i = 0; m->name[i] != 0; i++) {
            if (m->name[i] != ' ') {
                break;
            }
        }
        if (m->name[i] == 0) {
            m->name[0] = 'P';
            m->name[1] = 'l';
            m->name[2] = 'a';
            m->name[3] = 'y';
            m->name[4] = 'e';
            m->name[5] = 'r';
            if (m >= D_80182EA8.e && m < D_80182EA8.e + 16) {
                n = (u32)((u8 *)m - (u8 *)D_80182EA8.e) / sizeof(EN);
            } else {
                n = m->num;
            }
            m->name[6] = n + '1';
            m->name[7] = 0;
        }
        m->done = 1;
        if (D_800E6E38 != 0) {
            for (i = 0; m->name[i] != 0; i++) {
                D_800E6E38[i] = m->name[i];
            }
            D_800E6E38[i] = 0;
        }
        D_80182EA8.f0 = 1;
    }
    D_80092CC4 = D_800E6E34;
    if (D_800E1F48 == 0) {
        func_800CCB8C();
    }
}