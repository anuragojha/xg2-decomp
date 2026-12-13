extern s32 D_80092D04, D_801823A8, D_80092CF8, D_80092D00, D_801823B0; void func_80062F4C(s32, PC_DECL_AS(u8, s32), PC_DECL_AS(u8, s32), PC_DECL_AS(u8, s32)); void func_80062CE8(void) { u8 r, g, b; s32 a; g = D_80092D04 >> 8; b = D_80092D04 >> 16; 
#ifdef TARGET_PC
    r = (u8)D_80092D04; /* byte 3 is the low byte on the N64 */
#else
    r = ((u8 *)&D_80092D04)[3];
#endif
    if ((D_801823A8 == 0 && D_80092CF8 != 0) || (D_801823A8 == 2 && D_80092D00 != 0)) { a = D_801823B0; if (a < 0) { a = 0; } else if (a > 255) { a = 255; } func_80062F4C(a, PC_NUM_AS(u8, r), PC_NUM_AS(u8, g), PC_NUM_AS(u8, b)); } else if (D_801823A8 == 1) { func_80062F4C(255, PC_NUM_AS(u8, r), PC_NUM_AS(u8, g), PC_NUM_AS(u8, b)); } }
