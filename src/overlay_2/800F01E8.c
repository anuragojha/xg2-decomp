typedef struct { u8 pad0[22]; s16 flags; u16 link; u8 pad1A[30]; } TN;
extern s32 D_80091FD0;

s32 func_800F01E8(TN * P32 t, s32 i) {
    TN *n = (TN *)((i * sizeof(TN)) + (u32)t);
    s32 j;
    u16 v;

    if (n[-1].link == 0x8000) {
        j = n->link;
        if (j != i) {
            if (!(t[j].flags & (D_80091FD0 << 2))) {
                return j - 1;
            }
        }
        return -1;
    }
    if (!(n[-1].flags & (D_80091FD0 << 2))) {
        if (n[-1].link != i - 1) {
            return n[-1].link;
        }
    }
    v = t[i - 1].link;
    i--;
    if (v & 0x8000) {
        i = v & 0x7FFF;
    }
    return i;
}