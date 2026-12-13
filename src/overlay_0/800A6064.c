/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { u8 pad0[4]; s16 f4; } OB;
typedef struct { u8 pad0[4]; void *P32 f4; } SC;
extern Gfx *P32 D_80173CC0;
extern void *P32 D_8018D630;
extern u8 *P32 D_8018D654;
extern u8 D_8018D658[8][6];
extern s32 D_8018D688;
extern OB *P32 D_8018D644;
void func_800A1C30(OB *);
void func_800A21F8(OB *);
void func_800A252C(OB *);
void func_800A275C(OB *);
void func_800A2E78(OB *);
void func_800A343C(OB *);
void func_800A3F28(OB *);
void func_800A5888(OB *);
void func_8009FFEC(OB *);
void func_800A01CC(OB *);
void func_800A0B50(OB *);
void func_800A0E2C(OB *);
void func_800A08C8(OB *);
void func_800A05BC(OB *);
#define RAW(w0_, w1_) { Gfx *_g = D_80173CC0++; _g->w0 = (w0_); _g->w1 = (w1_); }

void func_800A6064(SC * P32 sc, OB *P32 * P32 list, s32 n) {
    s32 i;
    s32 flag;

    D_8018D654 = (u8 *)sc + 2520;
    D_8018D630 = sc->f4;
    flag = 0;
    RAW(0xE7000000, 0);
    RAW(0xD7000002, 0x80008000);
    RAW(0xE3001001, 0x8000);
    RAW(0xE3000A01, 0x00100000);
    RAW(0xD9C0F9FA, 0);
    RAW(0xD9FFFFFF, 0x00210405);
    for (i = 0; i < 8; i++) {
        D_8018D658[i][0] = 0;
        D_8018D658[i][1] = 0;
        D_8018D658[i][2] = 0;
        D_8018D658[i][3] = (i == 0) ? 255 : 0;
        D_8018D658[i][4] = (i == 0) ? 255 : 0;
        D_8018D658[i][5] = (i == 0) ? 255 : 0;
    }
    D_8018D688 = 0;
    D_8018D644 = 0;
    i = 0;
    while (i < n && list[i]->f4 == 0) i++;
    for (; i < n && list[i]->f4 == 1; i++) {
        func_800A1C30(list[i]);
        flag = 1;
    }
    for (; i < n && list[i]->f4 == 2; i++) {
    }
    for (; i < n && (u16)(list[i]->f4 - 3) < 8; i++) {
        func_800A21F8(list[i]);
    }
    while (i < n && list[i]->f4 == 11) {
        func_800A252C(list[i]);
        if (flag) {
            RAW(0xDB040004, 1);
            RAW(0xDB04000C, 1);
            RAW(0xDB040014, 0xFFFF);
            RAW(0xDB04001C, 0xFFFF);
        }
        i++;
    }
    for (; i < n && list[i]->f4 == 12; i++) {
        func_800A275C(list[i]);
    }
    for (; i < n && (u16)(list[i]->f4 - 13) < 11; i++) {
        func_800A2E78(list[i]);
    }
    for (; i < n && (u16)(list[i]->f4 - 24) < 11; i++) {
        func_800A343C(list[i]);
    }
    for (; i < n && (u16)(list[i]->f4 - 35) < 32; i++) {
        if (list[i]->f4 == 39) {
            func_800A2E78(list[i]);
        } else if (list[i]->f4 == 42) {
            func_800A5888(list[i]);
        } else {
            func_800A3F28(list[i]);
        }
    }
    for (; i < n && list[i]->f4 == 67; i++) {
        func_8009FFEC(list[i]);
    }
    for (; i < n && list[i]->f4 == 68; i++) {
        func_800A01CC(list[i]);
    }
    for (; i < n && list[i]->f4 == 69; i++) {
        func_800A0B50(list[i]);
    }
    for (; i < n && list[i]->f4 == 70; i++) {
        func_800A0E2C(list[i]);
    }
    for (; i < n && list[i]->f4 == 71; i++) {
        func_800A08C8(list[i]);
    }
    for (; i < n && list[i]->f4 == 72; i++) {
        func_800A01CC(list[i]);
    }
    for (; i < n && list[i]->f4 == 73; i++) {
        func_800A05BC(list[i]);
    }
}
