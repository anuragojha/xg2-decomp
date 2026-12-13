/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct {
    u32 type, flags;
    u64 *P32 ucode_boot;
    u32 ucode_boot_size;
    u64 *P32 ucode;
    u32 ucode_size;
    u64 *P32 ucode_data;
    u32 ucode_data_size;
    u64 *P32 dram_stack;
    u32 dram_stack_size;
    u64 *P32 output_buff;
    u64 *P32 output_buff_size;
    u64 *P32 data_ptr;
    u32 data_size;
    u64 *P32 yield_data_ptr;
    u32 yield_data_size;
} OSTask_t;
typedef struct { u8 pad0[0x10]; OSTask_t t; u8 pad50[8]; Gfx dl[1]; } TK;
extern Gfx *P32 D_80173CC0;
extern s32 D_80092B88;
extern u64 D_800777C8[], D_80077898[], D_80077898_end[], D_80078A28[], D_80094250[], D_80094640[];
extern u64 D_80190810[], D_801928A0[], D_801A28A0[], D_8016C5D0[];
void func_80086A44(OSTask_t *);
void func_80086BD4(OSTask_t *);

OSTask_t *P32 func_8006CD8C(TK * P32 k) {
    Gfx *dl = k->dl;

    k->t.type = 1;
    k->t.flags = 0;
    k->t.ucode_boot = D_800777C8;
    k->t.ucode_boot_size = (u8 *)D_80077898_end - (u8 *)D_800777C8;
    if (D_80092B88 & 4) {
        k->t.ucode = D_80077898;
        k->t.ucode_data = D_80094250;
    } else {
        k->t.ucode = D_80078A28;
        k->t.ucode_data = D_80094640;
    }
    k->t.ucode_size = 4096;
    k->t.ucode_data_size = 2048;
    k->t.dram_stack = D_80190810;
    k->t.dram_stack_size = 1024;
    k->t.output_buff = D_801928A0;
    k->t.output_buff_size = D_801A28A0;
    k->t.data_ptr = (u64 *)dl;
    k->t.data_size = (D_80173CC0 - dl) * sizeof(Gfx);
    k->t.yield_data_ptr = D_8016C5D0;
    k->t.yield_data_size = 3072;
    func_80086A44(&k->t);
    func_80086BD4(&k->t);
    return &k->t;
}
