typedef struct { s32 a; void *P32 q; } Arg;
extern u8 D_80174BD0[]; extern u8 D_8017C8B0[]; extern u8 D_8017BF58[]; extern u8 D_8017AF58[]; extern Arg D_8017CCC0;
void func_800541C0(void *);
void func_8007BCD8(void *, void *, s32); void func_8007BD08(void *, s32, void (*)(void *), void *, void *, s32); void func_8007D0E8(void *);
void func_800555D8(s32 a0) {
    func_8007BCD8(D_80174BD0, D_8017C8B0, 32);
    D_8017CCC0.a = a0;
    D_8017CCC0.q = D_80174BD0;
    func_8007BD08(D_8017BF58, 4, func_800541C0, &D_8017CCC0, D_8017AF58 + 0x1000, 7);
    func_8007D0E8(D_8017BF58);
}
