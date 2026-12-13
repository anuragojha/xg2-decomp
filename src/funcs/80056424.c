/* CC_FLAGS: -fforce-addr */
typedef struct { u8 pad0[0x2B0]; s32 lt[96]; s32 f430; u8 pad434[0x1C]; s32 f450; u8 pad454[0x134]; s32 f588; u8 pad58C[0xDC]; } PL;
typedef struct { s32 id; u32 t; } RE;
typedef struct { u8 pad0[0x16D8]; s32 mode; u8 pad16DC[0xC]; s32 nhum; } GS;
extern PL D_80170880[];
extern RE D_80173D10[];
extern GS D_80182EA8;
extern s32 D_80091968, D_80091E74, D_80091E58, D_801786C8, D_8017C958, D_80184580;

void func_80056424(void) {
    s32 i, j, k, r, t;
    s32 a, b;
    PL *p;
    RE *e;
    f32 d, f, g, tt;
    s32 n;

    tt = D_80091E74;
    for (i = 0; i < D_80091968; i++) {
        p = &D_80170880[i];
        if (p->f450 == 0) {
            d = p->f430 - 0x10000;
            f = tt / d * D_80091E58 * 65536.0f;
            g = tt / d * 65536.0f;
            if (d < 0.0f || p->f588 == 5 || i < D_80182EA8.nhum) {
                f = g = -1.0f;
            }
            D_80173D10[D_801786C8].id = i;
            D_80173D10[D_801786C8].t = f;
            D_801786C8++;
            if (D_80182EA8.mode != 1) {
                j = (p->f430 >> 16) - 1;
#ifdef TARGET_PC
                /* an empty slot's progress is 0x80000000 (lap -32768): the N64 writes some 128 KB below the
                   table (RAM that is reloaded after the race); on PC that memory is protected code. Keep the one
                   below the table that a bike on lap 0 writes (j = -1, still inside its own struct), drop the rest. */
                if (j < -1) j = -1;
#endif
                for (; j < D_80091E58; j++) {
                    p->lt[j] = g;
                }
            }
        }
    }
    for (i = 0; i < D_801786C8; i++) {
        for (j = 0; j < D_801786C8 - 1; j++) {
            a = D_80170880[D_80173D10[j].id].f588 == 5;
            b = D_80170880[D_80173D10[j + 1].id].f588 == 5;
            if (a && !b) {
                r = -1;
            } else if (b && !a) {
                r = 1;
            } else if (a && b) {
                r = D_80173D10[j].t - D_80173D10[j + 1].t;
            } else if ((s32)D_80173D10[j].t < 0) {
                r = -1;
            } else if ((s32)D_80173D10[j + 1].t < 0) {
                r = 1;
            } else {
                r = D_80173D10[j + 1].t - D_80173D10[j].t;
            }
            if (r < 0) {
                t = D_80173D10[j].t;
                D_80173D10[j].t = D_80173D10[j + 1].t;
                D_80173D10[j + 1].t = t;
                t = D_80173D10[j].id;
                D_80173D10[j].id = D_80173D10[j + 1].id;
                D_80173D10[j + 1].id = t;
            }
        }
    }
    if (D_8017C958 == 0 && D_80184580 != 4) {
        for (i = 0; i < D_801786C8; i++) {
            if (D_80170880[D_80173D10[i].id].f588 == 5) {
                D_80173D10[i].t = -1;
            }
        }
    }
}
