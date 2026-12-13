/* CC_FLAGS: -fforce-addr */
typedef struct { s32 id; s16 active; s16 pad6; f32 f8; s32 fC; u8 f10; u8 pad11[3]; } SE;
extern SE D_80180908[28];
extern SE D_80180B38[128];
extern s32 D_80092828;
extern volatile s32 D_8009282C;

s32 func_8005CE68(s32 id, f32 * P32 a, s32 * P32 b, s32 * P32 c) {
    SE *e;
    s32 i;
    s32 one1, one2, one3;

    for (i = 0, one1 = 1, e = D_80180908; i < 28; i++, e++) {
        if (e->id == id && e->active == one1) {
        found:
            if (a != 0) {
                *a = e->f8;
            }
            if (b != 0) {
                *b = e->fC;
            }
            if (c != 0) {
                *c = e->f10;
            }
            return id;
        }
    }
    i = D_80092828;
    if (i != D_8009282C) {
        one2 = 1;
        do {
            if (D_80180B38[i].id == id && D_80180B38[i].active == one2) {
                e = &D_80180B38[i];
                goto found;
            }
            i++;
            if (i >= 128) {
                i = 0;
            }
        } while (i != D_8009282C);
    }
    for (i = 0, one3 = 1, e = D_80180908; i < 28; i++, e++) {
        if (e->id == id && e->active == one3) {
            goto found;
        }
    }
    return 0;
}
