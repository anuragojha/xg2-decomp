typedef struct { u8 pad[0x588]; s32 f588; } PL;
typedef struct { s32 f0; s32 f4; PL *P32 f8; s32 fC; s32 f10; u8 pad[0x14]; } RR;
extern RR *P32 D_800E6484;
extern u8 D_80173CC0[], D_800B6A00[], D_800B6A08[], D_800B69A4[], D_800B69E4[], D_800B69B8[], D_800B69B0[], D_800B69B4[];
extern u8 D_800B6A0C[], D_800B6A10[], D_800B6A18[];
s32 func_800CF628(s32, s32, s32);
s32 func_80066574();
s32 func_80061894(s32);

void func_800D05A0(s32 row, s32 y, s32 col) {
    RR *r;
    s32 t;

    func_80066574(D_80173CC0, D_800B6A00, 2, -100, y, 1, 1, func_800CF628(0x808080, -100, y), row + 1, ':');
    func_80066574(D_80173CC0, D_800B6A08, -80, func_800CF628(col, -80, y), D_800E6484[row].f4 + 21);
    func_80066574(D_80173CC0, D_800B69A4, 4, 40, y, 1, 1, func_800CF628(col, 40, y));
    if (D_800E6484[row].fC >= 0) {
        t = D_800E6484[row].fC / 3600;
        func_80066574(D_80173CC0, D_800B69E4, t, ':', D_800E6484[row].fC / 60 - t * 60, '.', D_800E6484[row].fC % 60 * 100 / 60);
    } else if (D_800E6484[row].f8->f588 == 5) {
        func_80066574(D_80173CC0, D_800B69B8, func_80061894(229));
    } else {
        func_80066574(D_80173CC0, D_800B69B0, D_800B69B4);
    }
    func_80066574(D_80173CC0, D_800B6A0C, 100, y, 1, 1, func_800CF628(col, 100, y));
    if (row != 0) {
            if (D_800E6484[row].fC >= 0) {
            if (D_800E6484[row].f10 >= 3600) {
                func_80066574(D_80173CC0, D_800B6A10, '+', D_800E6484[row].f10 / 3600, ':', D_800E6484[row].f10 / 60 % 60, '.', D_800E6484[row].f10 % 60 * 100 / 60);
            } else {
                func_80066574(D_80173CC0, D_800B6A18, '+', D_800E6484[row].f10 / 60 % 60, '.', D_800E6484[row].f10 % 60 * 100 / 60);
            }
            return;
        }
    }
    func_80066574(D_80173CC0, D_800B69B0, D_800B69B4);
}