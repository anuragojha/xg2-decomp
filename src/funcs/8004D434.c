extern s32 D_80090CF8;
extern s32 D_80090D08;
extern s32 D_80090D0C;
extern u8 D_803DA400[];
s32 func_8004D434(s32 size) { s32 p; size = (size + 15) & -16; if (D_80090D08 != 0) { if (D_80090D0C >= size) { p = D_80090D08; D_80090D08 = p + size; D_80090D0C -= size; PC_HOOK(xg2_heap_alloc(p, size)); return p; } } p = D_80090CF8; if ((s32)D_803DA400 < p + size) { return 0; } D_80090CF8 = p + size; PC_HOOK(xg2_heap_alloc(p, size)); return p; }
