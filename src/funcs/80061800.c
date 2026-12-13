extern s32 D_80092B74; extern u16 D_80092B78;
void func_80063878(u16); u16 func_80063B0C(s32);
s32 func_80061800(s32 a0) {
    if (a0 != 0x656E554B) {
        a0 = 0x656E554B;
    }
    D_80092B74 = 0;
    if (D_80092B78 != 0) {
        func_80063878(D_80092B78);
    }
    D_80092B78 = func_80063B0C(78);
    if (D_80092B78 == 0) {
        return 0;
    }
    D_80092B74 = a0;
    return 1;
}
