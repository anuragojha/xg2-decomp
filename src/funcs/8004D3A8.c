extern u8 *P32 D_80090D00;
extern s32 D_80090D04;
void func_8004D3A8(u8 * P32 buf, s32 size) { s32 i; D_80090D00 = buf; D_80090D04 = size; for (i = 0; i < size; i++) { D_80090D00[i] = 0; } while (((s32)D_80090D00 & 15) != 0) { D_80090D00++; D_80090D04--; } }
