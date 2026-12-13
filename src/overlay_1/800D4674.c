typedef struct { s32 val; u8 pad4[17]; u8 name[71]; } EN;
typedef struct { u8 pad[4352]; s32 cur; u8 pad2[16]; EN e[8]; } GS;
extern GS D_80182EA8;

void func_800D4674(s32 a) {
    u8 *s;
    s32 i;

    if (a == 0) {
        return;
    }
    s = D_80182EA8.e[D_80182EA8.cur].name;
    for (i = 0; s[i] != 0; i++) {
        if (s[i] != ' ') {
            break;
        }
    }
    if (s[i] == 0) {
        s[0] = 'P';
        s[1] = 'l';
        s[2] = 'a';
        s[3] = 'y';
        s[4] = 'e';
        s[5] = 'r';
        if (D_80182EA8.cur >= 9) {
            s[6] = '1';
            s[7] = (D_80182EA8.cur + 1) % 10 + '0';
            s[8] = 0;
        } else {
            s[6] = D_80182EA8.cur + '1';
            s[7] = 0;
        }
    }
    D_80182EA8.cur++;
}