typedef struct { u8 pad0[12]; s32 alpha; s8 vis, dis; u8 pad12[22]; } IT;
typedef struct { u8 pad0[40]; IT it[4]; u8 padC8[12]; s32 f212; } MN;
extern s32 D_8017C950;

void func_800A6ECC(MN * P32 m) {
    s32 i;

    for (i = 0; i < D_8017C950; i++) {
        if (m->it[i].vis != 0 && m->it[i].dis == 0 && m->f212 == 0) {
            m->it[i].alpha = (255 - m->it[i].alpha < 16) ? 255 : m->it[i].alpha + 16;
        } else {
            m->it[i].alpha = (m->it[i].alpha < 16) ? 0 : m->it[i].alpha - 16;
        }
    }
}