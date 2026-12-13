/* CC_FLAGS: -fforce-addr */
extern G *P32 D_80173CC0; extern s32 D_80173C18, D_8017CA44; extern u8 D_80093578[];
#define CMD(a, b) { G *_g = D_80173CC0++; _g->w0 = (a); _g->w1 = (b); }
void func_80052D84(f32 a) { f32 h; f32 g; s32 y; s32 y1; u32 c; h = a * D_80173C18 * 0.5f; if (!(h <= D_80173C18 / 2)) { h = D_80173C18 / 2; } g = 255.0f - a * 255.0f; y = h; if (!(0.0f <= g)) { g = 0.0f; } c = (u32)g; y1 = y + 1; c = ((c << 8) & 0xF800) | 1; CMD(0xE7000000, 0); CMD(0xDE000000, (u32)D_80093578); CMD(0xE3000A01, 0x300000); CMD(0xE200001C, 0); CMD(0xF7000000, (c << 16) | c); CMD(0xF6000000 | (((D_8017CA44 - 1) & 0x3FF) << 14) | ((y & 0x3FF) << 2), 0); CMD(0xF6000000 | (((D_8017CA44 - 1) & 0x3FF) << 14) | (((D_80173C18 - 1) & 0x3FF) << 2), ((D_80173C18 - y1) & 0x3FF) << 2); CMD(0xE7000000, 0); CMD(0xE3000A01, 0); }

