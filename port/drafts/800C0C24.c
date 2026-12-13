typedef struct { u32 w0, w1; } Gfx;
typedef struct { s32 id; s32 f4; } ME;
typedef struct { u8 pad0[0xC]; ME *P32 e; s32 f10; s32 f14[4]; } MN;
typedef struct { f32 f0, f4; s32 f8, fC; f32 f10, f14, f18, f1C, f20; s32 f24; f32 f28, f2C, f30; } FP;
typedef struct { u8 pad0[0x14]; s32 f14; u8 pad18[0x24 - 0x18]; } PAD;
typedef struct { PAD p[4]; } PADS;
extern u8 D_800E4708[];
extern void (*P32 D_800E4718)(s32, s32);
extern s32 D_800E471C, D_800E4720, D_800E4724, D_800E4728, D_800E472C;
extern s32 D_80092CC8, D_80092B5C, D_800E4C78;
extern f32 D_80092CDC;
extern u8 *P32 D_800E1BF0;
extern s32 D_800E1F48;
extern u8 D_800B5D88[], D_800B5D90[], D_800B5D98[], D_800B5D9C[];
extern Gfx *P32 D_80173CC0;
void func_800D8100(s32 a, s32 b);
void func_800C549C(f32 *spd, f32 *ang, f32 target, s32 dir);
void func_800C5834(FP *);
s32 func_8005CCE0(s32 a0, f32 a1, s32 a2, s32 a3, s32 a4);
void func_800C5860(s32);
u8 func_800C0A30(PC_DECL_AS(u8, u16), s32);
s32 func_800C0B34(void);
void func_800C9138(void *, s32);
void func_800C9388(f32 a);
s32 func_80066574(s32 arg0, u8 *fmt, ...);
void func_80065274(G *P32 *a0);
u16 func_80065560(u16 *s);
f32 func_8007B5A8(f32);

s32 func_800C0C24(PADS * P32 pads, MN * P32 m, s32 ev, FP * P32 p, s32 idx) {
    u16 buf[16];
    s32 i, b, c, w, d;

    switch (ev) {
    case 0:
        func_800D8100(154, m);
        D_80092CDC = 0.5f;
        break;
    case 1:
        D_80092CDC = 1.0f;
        break;
    case 15:
        p->f8 = 3;
        p->fC = 3;
        p->f0 *= 1.5f;
        p->f4 *= 1.5f;
        p->f24 = m->f10 * 2;
        break;
    case 18:
        *(f32 *)&p->f8 = 0.37f;
        break;
    case 16:
        func_800C549C((f32 *)&p->fC, &p->f0, 0.0f, 1);
        func_800C549C(&p->f10, &p->f4, 0.0f, 1);
        func_800C5834(p);
        func_800C549C(&p->f28, &p->f1C, 0.0f, 0);
        func_800C549C(&p->f2C, &p->f20, 0.0f, 0);
        func_800C549C(&p->f30, (f32 *)&p->f24, 0.0f, 0);
    case 23:
        return 1;
    case 12:
        b = pads->p[D_80092CC8].f14;
        if (b & 0x8000) {
            if (D_800E4728 < D_800E4724) {
                for (i = D_800E4728; i >= D_800E472C; i--) {
                    D_800E4708[i + 1] = D_800E4708[i];
                }
                D_800E4708[D_800E472C] = m->e[m->f14[idx]].id;
                D_800E4728++;
                D_800E472C++;
                func_8005CCE0(25, 1.0f, 0x10000, 64, 32);
                func_800C5860(1);
            }
            return 1;
        }
        if (b & 2) {
            if (D_800E472C > 0) {
                D_800E472C--;
                func_8005CCE0(24, 1.0f, 0x10000, 64, 0);
            }
            return 1;
        }
        if (b & 1) {
            if (D_800E472C < D_800E4728) {
                D_800E472C++;
                func_8005CCE0(24, 1.0f, 0x10000, 64, 0);
            }
            return 1;
        }
        if (b & 0xC) {
            if (D_800E471C != 0) {
                return 0;
            }
            i = D_800E472C;
            if (i >= D_800E4728) {
                i--;
            }
            if (i >= 0) {
                func_8005CCE0(25, 1.0f, 0x10000, 64, 32);
                D_800E4708[i] = func_800C0A30(PC_NUM_AS(u8, D_800E4708[i]), pads->p[D_80092CC8].f14 & 8);
                return 1;
            }
            return 1;
        }
        if (b & 0x4000) {
            if (D_800E472C > 0) {
                for (i = D_800E472C - 1; i < D_800E4728; i++) {
                    D_800E4708[i] = D_800E4708[i + 1];
                }
                d = -1;
                D_800E4728 += d;
                D_800E472C += d;
                func_800C5860(d);
                func_8005CCE0(25, 1.0f, 0x10000, 64, 32);
            }
            return 1;
        }
        if (b & 0x10) {
            if (D_800E4728 < D_800E4724) {
                if (D_800E471C != 0) {
                    return 0;
                }
                for (i = D_800E4728; i >= D_800E472C; i--) {
                    D_800E4708[i + 1] = D_800E4708[i];
                }
                d = 1;
                D_800E4708[D_800E472C] = ' ';
                D_800E4728 += d;
                D_800E472C += d;
                func_800C5860(d);
                func_8005CCE0(25, 1.0f, 0x10000, 64, 32);
                return 0;
            }
        }
        break;
    case 13:
        if (D_800E471C != 0 || func_800C0B34() == 0) {
            func_8005CCE0(25, 1.0f, 0x10000, 64, 32);
            for (i = 0; D_800E4708[i] != 0; i++) {
                D_800E1BF0[i] = D_800E4708[i];
            }
            D_800E1BF0[i] = 0;
            if (D_800E4718 != 0) {
                PC_FN(D_800E4718)(1, D_800E4720);
            }
            if (D_800E1F48 != 0) {
                func_800C9138((void *)PC_ADDR(D_800E1F48), 1);
            }
            return 0;
        }
    case 14:
        if (D_800E4718 != 0) {
            PC_FN(D_800E4718)(0, D_800E4720);
        }
        if (D_800E1F48 != 0) {
            func_800C9138((void *)PC_ADDR(D_800E1F48), 1);
        }
        return 0;
    case 8:
        w = 0;
        func_80066574(&D_80173CC0, D_800B5D88, 2, 13, 0xFFFFFF);
        for (i = 0; i < D_800E4728; i++) {
            buf[0] = D_800E4708[i];
            buf[1] = 0;
            c = (func_80065560(buf) & 0xFFFF) - 1;
            if (c >= 8) {
                c = 7;
            }
            w += c;
        }
        w = -w / 2;
        for (i = 0; i <= D_800E4728; i++) {
            if (i == D_800E472C) {
                func_80066574(&D_80173CC0, D_800B5D90, 0, (s32)(func_8007B5A8(D_80092B5C * 0.16666667f) * 127.0f) + 127, w, 8, 1, 1, 95, 0xFFFFFF);
            }
            if (i < D_800E4728) {
                func_80066574(&D_80173CC0, D_800B5D98, w, 4, 1, 1, D_800E4708[i]);
                buf[0] = D_800E4708[i];
                buf[1] = 0;
                c = (func_80065560(buf) & 0xFFFF) - 1;
                if (c >= 8) {
                    c = 7;
                }
                w += c;
            }
        }
        return 0;
    case 3:
        func_800C9388(3.0f);
        func_80066574(&D_80173CC0, D_800B5D9C, m->e[D_800E4C78].id);
        func_80065274(&D_80173CC0);
        break;
    }
    return 0;
}
