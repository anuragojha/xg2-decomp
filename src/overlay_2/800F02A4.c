typedef struct { u8 pad0[22]; s16 flags; u16 link; u8 pad1A[30]; } TN;
extern s32 D_80091FD0;
#ifdef TARGET_PC
const void *xg2_stray_view(const void *p, int what);  /* port/src/assets.cpp: i can be no node of the table (func_800F8088) */
#define NV(n) ((TN *)xg2_stray_view(n, 0))
#else
#define NV(n) (n)
#endif

s32 func_800F02A4(TN * P32 t, s32 i) {
    TN *n = (TN *)((i * sizeof(TN)) + (u32)t);
    s32 j;
    u16 v;

    if (NV(&n[1])->link == 0x8000) {
        j = NV(n)->link;
        if (j != i) {
            if (!(NV(&t[j])->flags & (D_80091FD0 << 2))) {
                return j + 1;
            }
        }
        return -1;
    }
    if (!(NV(&n[1])->flags & (D_80091FD0 << 2))) {
        if (NV(&n[1])->link != i + 1) {
            return NV(&n[1])->link;
        }
    }
    v = NV(&t[i + 1])->link;
    if (v & 0x8000) {
        return v & 0x7FFF;
    }
    return i + 1;
}