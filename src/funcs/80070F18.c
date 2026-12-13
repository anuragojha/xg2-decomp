typedef struct { u8 pad[796]; s32 v[4]; } GG; extern GG D_801887D0;
#ifdef TARGET_PC
s32 xg2_rumble_on(void);
#endif
s32 func_80070F18(void) { s32 i;
#ifdef TARGET_PC
    if (xg2_rumble_on()) return 0; /* rumble goes to the PC pads (port/src/ultra.cpp), the Controller Pak stays in */
#endif
    for (i = 0; i < 4; i++) { if (D_801887D0.v[i] == 5) { return i; } } return -1; }
