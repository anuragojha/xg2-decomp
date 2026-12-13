s32 func_8004D4A8(); extern s32 D_8017C8A0, D_8017C7F0;
#ifdef TARGET_PC
/* the per-frame matrix buffer: 500 slots of 128 bytes on the N64, and nothing checks the count. At a high draw
   distance (Graphics > Draw distance) far more objects are drawn and the matrices ran over the heap objects
   after it (crashes at the start of a race). 8192 slots on PC, at a fixed address (see 8006CF98). */
void *xg2_big_buffer(s32 which, u32 size);
#endif
void func_8004EC54(void) { register s32 *p = &D_8017C8A0;
#ifdef TARGET_PC
    /* the N64's 0xFA00 bytes are still taken from the game's heap, unused, so that everything after them is at
       the address the N64 has it at (compared with an emulator's RAM, 2026-12-10: tools/emu_ram.py). The AI reads
       past a track's node table and what it finds there includes pointers (xg2_node_view, romdata.cpp). */
    func_8004D4A8(0xFA00);
    *p = (s32)xg2_big_buffer(2, 8192 * 128);
#else
    *p = func_8004D4A8(0xFA00);
#endif
    D_8017C7F0 = *p; }
