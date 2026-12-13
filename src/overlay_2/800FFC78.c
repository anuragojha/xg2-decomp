typedef struct { u8 pad[696]; s32 h; } O; extern s32 D_80168EAC; void func_8005CE14(); void func_800FFC78(O * P32 o) { D_80168EAC = 1; if (o->h != 0) { func_8005CE14(o->h); o->h = 0; } }
