/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 f0; f32 rot; f32 scl; } HE;
typedef struct { s16 id; s16 pad; } HI;
typedef struct { u8 pad0[0x530]; s32 mode; s32 idx; s32 val; } WS;
typedef struct { u8 pad0[0x1DC]; s32 f1DC; } VW;
typedef struct { u8 pad0[0x390]; WS *P32 ws; u8 pad394[0x560 - 0x394]; s32 slot; u8 pad564[4]; VW *P32 vw; u8 pad56C[0x5BC - 0x56C]; s32 f5BC; } OB;
typedef struct { u8 pad0[0x88]; f32 f88; s32 f8C; s32 f90; } HD;
extern Gfx *P32 D_80173CC0;
extern s32 D_80091E74, D_80158A8C, D_8017C958, D_80158A20;
extern HI D_8014D5B8[];
extern u32 D_801747D0[];
extern HE D_80158A5C[];
extern HD D_80168F18;
void func_80103ED8(s32, s32, s32, s32, HE *, f32);
#define RAW(w0_, w1_) { Gfx *_g = D_80173CC0++; _g->w0 = (w0_); _g->w1 = (w1_); }

void func_80106C28(OB * P32 o) {
    WS *w;
    s32 dt, a, v;
    f32 s;
    s32 id;
    u32 tex;

    dt = D_80091E74 - D_80158A8C;
    D_80158A8C = D_80091E74;
    if (D_8017C958 == 0 && o->vw->f1DC != 1) {
        return;
    }
    w = o->ws;
    a = D_80158A20;
    if (w->mode != 0) {
        id = D_8014D5B8[w->idx].id;
        tex = D_801747D0[id];
        RAW(0xFD100000, tex);
        RAW(0xE8000000, 0);
        RAW(0xF5000100, 0x07000000);
        RAW(0xE6000000, 0);
        RAW(0xF0000000, 0x0703C000);
        RAW(0xE7000000, 0);
        RAW(0xFD500000, tex + 32);
        RAW(0xF5500000, 0x07080200);
        RAW(0xE6000000, 0);
        RAW(0xF3000000, 0x073FF200);
        RAW(0xE7000000, 0);
        RAW(0xF5400800, 0x00080200);
        RAW(0xF2000000, 0x000FC0FC);
        switch (w->mode) {
        case 1:
            a = (w->val / 128) * D_80158A20 >> 8;
            D_80158A5C[o->slot].scl = w->val * 0.010986354f;
            D_80158A5C[o->slot].rot = 0.0f;
            break;
        case 2:
            D_80158A5C[o->slot].rot = D_80158A5C[o->slot].scl = 0.0f;
            break;
        case 3:
            if (id == 45 && o->f5BC > 0) {
                D_80158A5C[o->slot].rot += dt * 6;
            } else if ((s32)D_80158A5C[o->slot].rot % 360 != 0) {
                D_80158A5C[o->slot].rot += dt * 6;
            } else {
                D_80158A5C[o->slot].rot = 0.0f;
            }
            D_80158A5C[o->slot].scl = 0.0f;
            break;
        case 4:
            D_80158A5C[o->slot].rot += dt * 6;
            break;
        case 5:
            if ((s32)D_80158A5C[o->slot].rot % 360 != 0) {
                D_80158A5C[o->slot].rot += dt * 6;
            } else {
                D_80158A5C[o->slot].rot = 0.0f;
            }
            break;
        case 6:
        case 7:
            a = (w->val / 128) * D_80158A20 >> 8;
            D_80158A5C[o->slot].scl = w->val * 0.010986354f;
            if ((s32)D_80158A5C[o->slot].rot % 360 != 0) {
                D_80158A5C[o->slot].rot += dt * 6;
            } else {
                D_80158A5C[o->slot].rot = 0.0f;
            }
            break;
        }
        RAW(0xFB000000, a | 0xFFFFFF00);
        s = D_80168F18.f88 * 0.5f;
        func_80103ED8(D_80168F18.f8C, D_80168F18.f90, 64, 64, &D_80158A5C[o->slot], s);
    } else {
        D_80158A5C[o->slot].rot = D_80158A5C[o->slot].scl = 0.0f;
    }
    RAW(0xE7000000, 0);
    RAW(0xFB000000, (u8)D_80158A20 | 0xFFFFFF00);
}
