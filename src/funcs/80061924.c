extern u64 D_80092CB0; u32 func_80061924(void) { u64 *p = &D_80092CB0; *p = *p * 0x41C64E6D + 12345; *p = (*p << 15) ^ (*p >> 27); return *p >> 4; }
