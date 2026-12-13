extern s32 D_80184580, D_800E64C0, D_800E6510, D_800E6544, D_800E64B8, D_800E64BC;
extern u8 D_800E40B8[], D_800E3FA8[], D_800E3848[];
void func_8005C8EC(s32, s32);
void func_8005C88C(s32);
void func_800C9138(u8 *, s32);
void func_800C0810(s32);

void func_800D2E34(void) {
    if (D_80184580 == 11 && D_800E64C0 == 0) {
        func_8005C8EC(30, 0);
        func_8005C88C(22);
        func_800C9138(D_800E40B8, 0);
    } else if (D_800E64C0 != 0 && D_80184580 != 0 && D_80184580 != 1 && D_80184580 != 2) {
        func_800C9138(D_800E3FA8, 0);
        goto end;
    } else if (D_800E6510 == 3) {
        if (D_800E6544 != 0) {
            func_8005C8EC(30, 0);
            func_8005C88C(21);
        }
        func_800C9138(D_800E3848, 0);
    } else {
        func_800C0810(D_800E6510);
    }
    D_800E64B8 = 1;
end:
    D_800E64BC = 0;
}