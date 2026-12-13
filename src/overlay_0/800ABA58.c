extern s32 D_8004B690, D_8004B698, D_8004B6C0, D_8004B6C8, D_8004B6D0, D_8004B6D8, D_8004B6A0, D_8004B6A8, D_8004B6B0, D_8004B6B8, D_8004B6E0, D_8004B6E8, D_8004B768, D_8004B770, D_8004B778, D_8004B780, D_8004B788, D_8004B790, D_8004B798, D_8004B6F0; extern s32 D_8018D828[20]; extern u8 D_803DA400[]; extern s32 D_8018D878, D_800B39B0; extern u32 D_80091E68; s32 func_800AB970(s32); 
#ifdef TARGET_PC
void xg2_cheat_pool_reset(void);
#endif
void func_800ABA58(s32 a) { s32 i; for (i = 19; i >= 0; i--) D_8018D828[i] = 0; D_8018D878 = (s32)D_803DA400; D_8018D828[0] = func_800AB970(D_8004B6F0); if (a == 0) { switch (D_80091E68) { case 0: D_8018D828[1] = func_800AB970(D_8004B690); break; case 1: D_8018D828[2] = func_800AB970(D_8004B698); break; case 2: D_8018D828[3] = func_800AB970(D_8004B6C0); break; case 3: D_8018D828[4] = func_800AB970(D_8004B6C8); break; case 4: D_8018D828[5] = func_800AB970(D_8004B6D0); break; case 5: D_8018D828[6] = func_800AB970(D_8004B6D8); break; case 6: D_8018D828[7] = func_800AB970(D_8004B6A0); break; case 7: D_8018D828[8] = func_800AB970(D_8004B6A8); break; case 8: D_8018D828[9] = func_800AB970(D_8004B6B0); break; case 9: D_8018D828[10] = func_800AB970(D_8004B6B8); break; case 10: D_8018D828[11] = func_800AB970(D_8004B6E0); break; case 11: D_8018D828[12] = func_800AB970(D_8004B6E8); break; case 12: D_8018D828[13] = func_800AB970(D_8004B768); break; case 13: D_8018D828[14] = func_800AB970(D_8004B770); break; case 14: D_8018D828[15] = func_800AB970(D_8004B778); break; case 15: D_8018D828[16] = func_800AB970(D_8004B780); break; case 16: D_8018D828[17] = func_800AB970(D_8004B788); break; case 17: D_8018D828[18] = func_800AB970(D_8004B790); break; case 18: D_8018D828[19] = func_800AB970(D_8004B798); break; } }
#ifdef TARGET_PC
/* the cheats' weapon models (port/src/menu.cpp) went with the old banks */
xg2_cheat_pool_reset();
#endif
D_800B39B0 = 1; }
