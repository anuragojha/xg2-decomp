extern s32 D_8018D7E0[4], D_8018D7F0[4], D_8018D800[4], D_8018D810[4];
extern u32 D_80091E68;
s32 func_800ABD7C(s32);

void func_800A9AE8(s32 arg0) {
    s32 i;
    s32 v;

    for (i = 0; i < 4; i++) {
        D_8018D7E0[i] = 0;
        D_8018D7F0[i] = 0;
        D_8018D800[i] = 2;
        D_8018D810[i] = 0;
    }
    if (arg0 == 0) {
        switch (D_80091E68) {
        case 0:
            D_8018D7E0[0] = func_800ABD7C(0x20001);
            D_8018D7E0[1] = func_800ABD7C(0x20002);
            D_8018D7E0[2] = func_800ABD7C(0x20003);
            D_8018D7F0[0] = func_800ABD7C(0x20005);
            return;
        case 1:
            D_8018D7E0[0] = func_800ABD7C(0x30001);
            D_8018D7F0[0] = func_800ABD7C(0x30005);
            return;
        case 2:
            D_8018D7E0[0] = func_800ABD7C(0x40001);
            D_8018D7F0[1] = D_8018D7F0[0] = func_800ABD7C(0x40005);
            D_8018D7E0[1] = D_8018D7E0[0];
            return;
        case 3:
            D_8018D7E0[0] = func_800ABD7C(0x50001);
            D_8018D7E0[1] = func_800ABD7C(0x50002);
            D_8018D7F0[0] = func_800ABD7C(0x50005);
            return;
        case 4:
            D_8018D7E0[0] = func_800ABD7C(0x60001);
            D_8018D7F0[0] = func_800ABD7C(0x60005);
            return;
        case 5:
            D_8018D7E0[0] = func_800ABD7C(0x70001);
            D_8018D7F0[0] = func_800ABD7C(0x70005);
            return;
        case 6:
            D_8018D7E0[0] = func_800ABD7C(0x80001);
            D_8018D7E0[2] = func_800ABD7C(0x80003);
            D_8018D7F0[0] = func_800ABD7C(0x80005);
            return;
        case 7:
            D_8018D7E0[0] = func_800ABD7C(0x90001);
            D_8018D7F0[1] = D_8018D7F0[0] = func_800ABD7C(0x90005);
            return;
        case 8:
            D_8018D7E0[1] = func_800ABD7C(0xA0002);
            D_8018D7F0[0] = func_800ABD7C(0xA0005);
            D_8018D7F0[1] = func_800ABD7C(0xA0006);
            return;
        case 9:
            D_8018D7E0[0] = func_800ABD7C(0xB0001);
            D_8018D7E0[1] = func_800ABD7C(0xB0002);
            D_8018D7E0[2] = func_800ABD7C(0xB0003);
            D_8018D7F0[0] = func_800ABD7C(0xB0005);
            return;
        case 10:
            D_8018D7E0[0] = func_800ABD7C(0xC0001);
            D_8018D7F0[1] = D_8018D7F0[0] = func_800ABD7C(0xC0005);
            D_8018D7E0[1] = D_8018D7E0[0];
            return;
        case 11:
            D_8018D7E0[0] = func_800ABD7C(0xD0001);
            D_8018D7F0[0] = func_800ABD7C(0xD0005);
            return;
        case 12:
            D_8018D7E0[0] = func_800ABD7C(0xE0001);
            D_8018D7E0[1] = func_800ABD7C(0xE0002);
            D_8018D7E0[2] = func_800ABD7C(0xE0003);
            D_8018D7E0[3] = func_800ABD7C(0xE0004);
            D_8018D7F0[0] = func_800ABD7C(0xE0005);
            D_8018D7F0[1] = func_800ABD7C(0xE0006);
            return;
        case 13:
            v = 0xF0000;
            break;
        case 14:
            v = 0x100000;
            break;
        case 15:
            v = 0x110000;
            break;
        case 16:
            v = 0x120000;
            break;
        case 17:
            v = 0x130000;
            break;
        case 18:
            v = 0x140000;
            break;
        default:
            goto def;
        }
        D_8018D7F0[0] = func_800ABD7C(v | 5);
        return;
    }
def:
    D_8018D7E0[0] = func_800ABD7C(0x10009);
    D_8018D7E0[1] = func_800ABD7C(0x1000A);
    D_8018D7E0[2] = func_800ABD7C(0x1000B);
    D_8018D7E0[3] = func_800ABD7C(0x1000C);
    D_8018D7F0[0] = func_800ABD7C(0x1000D);
    D_8018D7F0[1] = func_800ABD7C(0x1000E);
}
