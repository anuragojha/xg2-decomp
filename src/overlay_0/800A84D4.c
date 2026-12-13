/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gwords;
typedef union { Gwords words; long long force_structure_alignment; } Gfx;
extern s32 D_8018D748;
extern s32 D_8018D750[];
void func_800A8030(s32, s32, s32 *);
extern Gfx *P32 D_80173CC0;
#define _SHIFTL(v, s, w) ((unsigned int)(((unsigned int)(v) & ((0x01 << (w)) - 1)) << (s)))
#define gDPNoParam(pkt, cmd) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = _SHIFTL(cmd, 24, 8); _g->words.w1 = 0; }
#define gSPSetOtherMode(pkt, cmd, sft, len, data) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(cmd, 24, 8) | _SHIFTL(32 - (sft) - (len), 8, 8) | _SHIFTL((len) - 1, 0, 8)); _g->words.w1 = (unsigned int)(data); }
void func_800A84D4(s32 a) {
    s32 flag = 0;
    s32 i;
    if (a < 4) {
        for (i = 0; i < D_8018D748; i++) {
            func_800A8030(D_8018D750[i], a, &flag);
        }
        if (flag) {
            gDPNoParam(D_80173CC0++, 0xE7);
            gSPSetOtherMode(D_80173CC0++, 0xE3, 20, 2, 0x100000);
            gSPSetOtherMode(D_80173CC0++, 0xE3, 19, 1, 0x80000);
        }
    }
}