extern s32 D_8018F708, D_8018F70C; s32 func_800B0E88(s32 size) { s32 p = D_8018F708; size = (size + 15) & ~15; D_8018F708 = p + size; D_8018F70C -= size; return p; }
