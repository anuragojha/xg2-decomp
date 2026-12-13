typedef struct { u8 pad[5852]; s32 a; u32 b; } GG; extern GG D_80182EA8; 
#ifdef TARGET_PC /* the track-progress word (lap << 16 | progress) is an s32: on PC its low half comes first */
typedef struct { u8 pad[1072]; u16 h; } O;
#else
typedef struct { u8 pad[1074]; u16 h; } O;
#endif
 s32 func_800F246C(O * P32 o, s32 r) { s32 lo, hi; if (D_80182EA8.a != 10) return r; switch (D_80182EA8.b) { case 0: case 3: lo = 1000; hi = 13300; break; case 1: case 4: lo = 1100; hi = 13300; break; case 2: case 5: lo = 1050; hi = 13150; break; default: return r; } if (o->h >= lo && o->h <= hi) return 774; return r; }
