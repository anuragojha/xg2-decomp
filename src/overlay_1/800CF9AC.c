typedef struct { u8 pad[0x2B0]; s32 f2B0; u8 pad2B4[0x18]; s32 f2CC; } PL;
typedef struct { s32 f0; s32 f4; PL *P32 f8; } RR;
typedef struct { s32 t; s8 f4; char name[11]; } RT;
extern RR *P32 D_800E6484;
extern RT D_800E6530;
extern s32 D_80184580, D_800E6540;
extern u8 D_80173CC0[], D_800B69A4[], D_800B69A8[], D_800B69B0[], D_800B69B4[], D_800B69B8[], D_800B69BC[];
extern u8 D_800B69C4[], D_800B69D0[], D_800B69D4[], D_800B69DC[], D_800B69E4[], D_800B69EC[];
s32 func_80066574();
u16 *P32 func_80061894(s32);
u16 *P32 func_80061EA4(u16 *, u16 *, u16 *);
void func_80065694(u16 *, s32);
s32 func_800CF778(s32, s32);

void func_800CF9AC(s32 sel, s32 y) {
    u16 buf[256];
    u16 num[8];
    s32 t;

    switch (sel) {
    case 0:
        func_80066574(D_80173CC0, D_800B69A4, 4, 64, y, 1, 1, 0xFFFFFF);
        if (D_80184580 == 1) {
            t = D_800E6484->f8->f2B0;
            if (t > 0) {
                func_80066574(D_80173CC0, D_800B69A8, func_80061894(232), 32, t / 3600, ':', t / 60 - t / 3600 * 60, '.', t % 60 * 100 / 60);
            } else {
                func_80066574(D_80173CC0, D_800B69B0, D_800B69B4);
            }
        } else {
            func_80065694(num, D_800E6484->f8->f2CC);
            func_80066574(D_80173CC0, D_800B69B8, func_80061EA4(buf, func_80061894(D_800E6484->f8->f2CC == 1 ? 221 : 222), num));
        }
        break;
    case 1:
        if (D_800E6540 != 0) {
            func_80066574(D_80173CC0, D_800B69BC, 0, 0, y, 1, 1, func_800CF778(0xFFFF, 0xC0C0C0), func_80061894(224));
        } else {
            func_80066574(D_80173CC0, D_800B69BC, 2, -64, y, 1, 1, 0xC0C0C0, func_80061894(233));
        }
        break;
    case 2:
        if (D_800E6540 != 0) {
            func_80066574(D_80173CC0, D_800B69A4, 0, 0, y, 1, 1, 0xC0C0C0);
            t = D_800E6530.t;
            if (D_80184580 == 1) {
                func_80066574(D_80173CC0, D_800B69C4, 40, func_80061894(227), 32, D_800E6530.name, D_800B69D0, t / 3600, ':', t / 60 - t / 3600 * 60, '.', t % 60 * 100 / 60, ')');
            } else {
                func_80066574(D_80173CC0, D_800B69D4, 40, func_80061894(227), 32, D_800E6530.name, D_800B69D0, t, ')');
            }
        } else {
            func_80066574(D_80173CC0, D_800B69DC, 2, -64, y, 1, 1, 0xC0C0C0, D_800E6530.name);
            func_80066574(D_80173CC0, D_800B69A4, 4, 64, y, 1, 1, 0xC0C0C0);
            t = D_800E6530.t;
            if (D_80184580 == 1) {
                func_80066574(D_80173CC0, D_800B69E4, t / 3600, ':', t / 60 - t / 3600 * 60, '.', t % 60 * 100 / 60);
            } else {
                func_80066574(D_80173CC0, D_800B69EC, t);
            }
        }
        break;
    }
}
