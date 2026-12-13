typedef struct { u8 pad[352]; s32 x160; u8 pad2[8]; s32 x16C; } S;
extern s32 D_80188770; extern u8 D_801887A0[]; extern u8 D_80188780[]; extern u8 D_801887B8[]; extern u8 D_80188774[]; extern u8 D_801875C0[]; extern u8 D_80187770[]; extern S D_801887D0;
void func_80070B0C(void *);
void func_8007BCD8(void *, void *, s32); void func_8007BD08(void *, s32, void (*)(void *), void *, void *, s32); void func_8007D0E8(void *);
void func_80070B24(s32 a0) {
    D_80188770 = a0;
    func_8007BCD8(D_801887A0, D_80188780, 8);
    func_8007BCD8(D_801887B8, D_80188774, 1);
    func_8007BD08(D_801875C0, 5, func_80070B0C, 0, D_80187770 + 0x1000, 5);
    D_801887D0.x16C = 1;
    D_801887D0.x160 = -1;
    func_8007D0E8(D_801875C0);
}
