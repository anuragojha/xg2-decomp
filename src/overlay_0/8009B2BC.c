typedef struct { s16 f0; u16 idx, n0, n1; s32 pad8[32]; } TP;
typedef struct {
#ifdef TARGET_PC /* type 12 (the laser mine, func_80139840) keeps its track place as s32s at 0x188, 0x18C, 0x190 and
    the N64 reads their low halves: at +2 there, +0 on PC (issue #7: read as 0, the weapon camera's track search,
    func_800F1604, never ended) */
    u8 pad0[0x188];
    u16 f18A;
    u8 pad18A[2];
    u16 f18E;
    u8 pad18E[2];
    u16 f192;
    u8 pad192[2];
#else
    u8 pad0[0x18A];
    u16 f18A;
    u8 pad18C[2];
    u16 f18E;
    u8 pad190[2];
    u16 f192;
#endif
    u8 pad194[0xB8];
    u16 f24C, f24E, f250;
    u8 pad252[0x26];
    u16 f278, f27A, f27C;
    u8 pad27E[2];
    u16 f280, f282, f284;
} OB;
typedef struct { OB *P32 obj; s32 f4; TP *P32 tp; s32 type; s32 timer; s32 prio; } CT;
typedef struct {
    u8 pad0[0x1DC];
    s32 mode;
    u8 pad1E0[0x18];
    f32 f1F8;
    u8 pad1FC[0x178];
    TP tp;
    u8 pad3FC[8];
    s32 f404;
    s32 f408;
    u8 pad40C[0x14];
    f32 f420;
} CM;
typedef struct { u8 pad[0x58]; s32 f58; } PX;
extern s32 D_80173C28, D_8018D3D0, D_80092B88, D_80174C14;
#ifdef TARGET_PC
s32 xg2_look_bits(void); /* port/src/menu.cpp: the look cheats that are Graphics options on PC, as their bits */
#define D_80092B88 (D_80092B88 | xg2_look_bits()) /* (this file only reads it) */
#endif
extern f32 D_8018D3D4;
extern CT D_8018D340[6];
extern CM D_80090EA0;
extern PX *P32 D_801845A0;
extern OB *P32 D_8018D330;
extern u8 D_800910C8[];
s32 func_8009B27C(s32);
void func_80097F10(u8 *, s32);

void func_8009B2BC(void) {
    s32 on = 0;
    s32 best = 0;
    s32 sel = -1;
    s32 bestp = 0;
    s32 i;
    s32 a, b;
    OB *o, *p;

    if (D_80173C28 != 1) {
        return;
    }
    for (i = 0; i < 6; i++) {
        if (D_8018D340[i].timer > 0) {
            D_8018D340[i].timer--;
        }
        if (D_8018D340[i].timer != 0 && (D_8018D340[i].obj != 0 || D_8018D340[i].f4 != 0 || i == D_8018D3D0)) {
            a = func_8009B27C(D_8018D340[i].type);
            b = func_8009B27C(best);
            if (b < a || (a == b && bestp < D_8018D340[i].prio)) {
                sel = i;
                bestp = D_8018D340[i].prio;
                best = D_8018D340[i].type;
            }
        }
    }
    if (D_80090EA0.mode == 7) {
        on = 1;
        if (D_80092B88 & 8) {
            best = 5;
        } else if (D_80090EA0.f1F8 >= 0.0f) {
            best = 0;
        } else {
            best = 1;
        }
        sel = -2;
        D_80090EA0.f420 = D_80090EA0.f1F8;
        D_8018D3D4 = 1.0f;
    } else if (D_801845A0->f58 != 0) {
        on = 1;
        best = 7;
        sel = -3;
    } else if (sel >= 0) {
        on = 1;
    }
    if (on) {
        D_8018D3D4 += 0.1f;
        if (D_8018D3D4 > 1.0f) {
            D_8018D3D4 = 1.0f;
        }
        if (sel >= 0) {
            D_8018D330 = D_8018D340[sel].obj;
        } else {
            D_8018D330 = 0;
        }
        D_80174C14 = 2;
        D_80090EA0.f408 = 1;
        if (D_80090EA0.f404 != best || D_8018D3D0 != sel) {
            D_80090EA0.f404 = best;
            if (sel >= 0) {
                if (D_8018D340[sel].tp != 0) {
                    D_80090EA0.tp = *D_8018D340[sel].tp;
                } else if (D_8018D340[sel].type == 10 && (p = D_8018D340[sel].obj) != 0) {
                    D_80090EA0.tp.idx = p->f280;
                    D_80090EA0.tp.n0 = p->f282;
                    D_80090EA0.tp.n1 = p->f284;
                } else if (D_8018D340[sel].type == 13 && (o = D_8018D340[sel].obj) != 0) {
                    D_80090EA0.tp.idx = o->f278;
                    D_80090EA0.tp.n0 = o->f27A;
                    D_80090EA0.tp.n1 = o->f27C;
                } else if (D_8018D340[sel].type == 9 && (o = D_8018D340[sel].obj) != 0) {
                    D_80090EA0.tp.idx = o->f24C;
                    D_80090EA0.tp.n0 = o->f24E;
                    D_80090EA0.tp.n1 = o->f250;
                } else if (D_8018D340[sel].type == 12 && (o = D_8018D340[sel].obj) != 0) {
                    D_80090EA0.tp.idx = o->f18A;
                    D_80090EA0.tp.n0 = o->f18E;
                    D_80090EA0.tp.n1 = o->f192;
                }
            }
            func_80097F10(D_800910C8, 1);
            D_8018D3D0 = sel;
        }
    } else {
        D_8018D3D4 -= 0.05f;
        if (D_8018D3D4 <= 0.0f) {
            D_8018D3D4 = 0.0f;
            D_80174C14 = 1;
        }
        D_8018D330 = 0;
        D_8018D3D0 = -1;
    }
}
