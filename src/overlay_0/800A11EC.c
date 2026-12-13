typedef struct { u8 pad0[4]; u16 f4; u8 pad6[0x5A]; s32 f60; s32 f64; } SO;
extern s32 D_800B3320, D_800B332C, D_800B3330, D_800B3334, D_800B3338, D_800B333C, D_800B3344;
extern f32 D_800B3340;
extern s32 D_80091E74, D_80173D08;
extern u8 D_80092B38[];
s32 func_8005CCE0(s32, f32, s32, s32, s32);
void func_8005CE14(s32);
s32 func_800A1030(s32);
s32 func_800AE614(s32);

void func_800A11EC(s32 arg0, SO * P32 o, s32 arg2, s32 ev) {
    s32 v;
    s32 id;

    switch (ev) {
    case 1:
        func_8005CCE0(15, 0.8f, 40000, 64, 0);
        break;
    case 16:
        func_8005CCE0(14, 1.5f, 40000, 64, 0);
        break;
    case 2:
        func_8005CCE0(8, 0.75f, 55000, 64, 0);
        break;
    case 3:
        func_8005CCE0(30, 1.0f, 60000, 64, 0);
        break;
    case 4:
        func_8005CCE0(11, 1.0f, 0x10000, 64, 0);
        func_8005CCE0(11, 1.0f, 0x10000, 64, 0);
        break;
    case 5:
        func_8005CCE0(22, 1.0f, 0x10000, 64, 0);
        break;
    case 6:
        if (D_800B3330 == 0) {
            func_8005CCE0(27, 0.8f, 30000, 64, 0);
            D_800B3330 = func_8005CCE0(26, 0.75f, 20000, 64, 0);
        }
        break;
    case 7:
        if (D_800B3330 != 0) {
            func_8005CCE0(28, 1.0f, 40000, 64, 0);
            func_8005CE14(D_800B3330);
            D_800B3330 = 0;
        }
        break;
    case 8:
        if (D_800B3334 == 0) {
            D_800B333C = 40000;
            D_800B3338 = D_80091E74 + 40;
            D_800B3340 = 1.0f;
            D_800B3334 = func_8005CCE0(23, D_800B3340, D_800B333C, 64, 0);
        }
        break;
    case 9:
        if (D_800B3334 == 0) {
            D_800B333C = 35000;
            D_800B3338 = D_80091E74 + 25;
            D_800B3340 = 1.0f;
            D_800B3334 = func_8005CCE0(23, D_800B3340, D_800B333C, 64, 0);
        }
        break;
    case 10:
        id = 44;
        if (D_80092B38[D_800B3320 % 13] == 0) id = 45;
        func_8005CCE0(id, 1.0f, 0x10000, 64, 0);
        break;
    case 11:
        func_8005CCE0(30, 1.0f, 0x10000, 64, 0);
        id = 42;
        if (D_80092B38[D_800B3320 % 13] == 0) id = 43;
        func_8005CCE0(id, 1.0f, 0x10000, 64, 0);
        break;
    case 12:
        func_8005CCE0(39, 1.0f, 0x10000, 64, 0);
        break;
    case 13:
        id = 40;
        if (D_80092B38[D_800B3320 % 13] == 0) id = 41;
        func_8005CCE0(id, 1.0f, 0x10000, 64, 0);
        break;
    case 14:
        func_8005CCE0(50, 1.0f, 0x10000, 64, 0);
        break;
    case 15:
        func_8005CCE0(61, 1.0f, 0x10000, 64, 0);
        break;
    case 17:
        D_800B3344 = D_80173D08;
        break;
    }
    if (o->f4 - 24U < 11) {
        if (o->f60 != arg2) {
            o->f60 = arg2;
            o->f64 = 0;
        } else if (arg2 != 0) {
            s32 *p = &o->f64;
            *p += D_800B332C ? 256 : 128;
            v = func_800A1030(o->f60);
            if (v != 0 && o->f64 >= func_800AE614(v) << 8) {
                o->f64 = 0;
            }
        }
    } else {
        o->f60 = arg2;
    }
}