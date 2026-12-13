typedef struct { u8 pad0[0x14]; s32 f14[4]; } MN;
typedef struct { f32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30; } FP;
extern s32 D_800E6988, D_800E698C, D_800E655C, D_800E4A9C, D_800E64BC, D_800E650C;
extern s32 D_800E64FC, D_800E6500, D_800E6504, D_80184580, D_800E4C78;
extern u32 D_800E6984;
extern u8 D_800E4220[], D_800E3F10[], D_80173CC0[], D_800B6C40[], D_800B69B8[];
s32 func_8006216C();
s32 func_800CCB0C(s32);
void func_800D8100(s32, MN *);
s32 func_800CC98C(s32);
void func_800D2E34(void);
void func_800C9138(u8 *, s32);
s32 func_8005CCE0(s32, f32, s32, s32, s32);
s32 func_80061894(s32);
s32 func_80066574();
void func_80065274(u8 *);
void func_800C9388(f32);
void func_800D2518(void);
void func_800C549C(f32 *, f32 *, f32, s32);
void func_800C5834(FP *);

s32 func_800D39E0(s32 arg0, void * P32 m_, s32 ev, void * P32 p_, s32 idx) {
    MN *m = m_;
    FP *p = p_;
    s32 v, w, x;

    switch (ev) {
    case 0:
        D_800E6988 = 0;
        m->f14[0] = 0;
        D_800E698C = 0;
        break;
    case 15:
        p->f8 = 0;
        p->fC = 0;
        p->f0 *= 1.6f;
        p->f4 *= 1.2f;
        break;
    case 16:
        func_800C549C(&p->fC, &p->f0, 0.0f, 1);
        func_800C549C(&p->f10, &p->f4, 0.0f, 1);
        func_800C5834(p);
        func_800C549C(&p->f28, &p->f1C, 0.0f, 0);
        func_800C549C(&p->f2C, &p->f20, 0.0f, 0);
        func_800C549C(&p->f30, &p->f24, 0.0f, 0);
        return 1;
    case 25:
        return D_800E6984 != 1 && D_800E6984 != 10 && D_800E6984 != 5;
    case 2:
        if (D_800E6984 >= 2 && D_800E6984 != 5 && D_800E6984 != 10 && func_8006216C(D_800E4220) == 0) {
            x = D_800E655C + 16;
            if (x >= 256) {
                x = 255;
            }
            D_800E655C = x;
        } else {
            w = D_800E655C - 16;
            if (w < 0) {
                w = 0;
            }
            D_800E655C = w;
        }
        v = 136;
        if (D_800E6984 >= 2 && D_800E6984 != 5 && D_800E6984 != 10 && D_800E6984 != 9) {
            v = func_800CCB0C(136);
        }
        func_800D8100(v, m);
        if (D_800E6988 != 0) {
            if (D_800E4A9C == 2) {
                return 0;
            }
            if (func_800CC98C(arg0) == 0) {
                return 0;
            }
            if (p != 0) {
                if (D_800E64BC == 1) {
                    func_800D2E34();
                    return 0;
                }
                func_800C9138(D_800E3F10, D_800E698C);
                return 0;
            }
        }
        break;
    case 13:
        if (D_800E6988 != 0) {
            return 0;
        }
        func_8005CCE0(25, 1.0f, 0x10000, 64, 32);
        if (m->f14[idx] == 0) {
            D_800E650C = 0;
            D_800E6988 = 1;
            D_800E698C = 0;
            D_800E6984++;
            break;
        }
        func_800D39E0(arg0, m, 14, p, idx);
        return 0;
    case 14:
        if (D_800E6988 != 0) {
            return 0;
        }
        D_800E650C = 0;
        D_800E64FC = 0;
        D_800E6500 = 0;
        D_800E6504 = 0;
        D_800E6988 = 1;
        D_800E698C = 1;
        D_800E6984++;
        break;
    case 8:
        v = 51;
        if (D_80184580 == 1) {
            v = 52;
        }
        func_80066574(D_80173CC0, D_800B6C40, 0, 11, -1, 14, 0xFFFFFF, 0, -20, 1, 240, func_80061894(v));
        return 0;
    case 3:
        func_800C9388(2.0f);
        v = 238;
        if (D_800E4C78 != 0) {
            v = 49;
        }
        func_80066574(D_80173CC0, D_800B69B8, func_80061894(v));
        func_80065274(D_80173CC0);
        return 0;
    case 10:
        func_800D2518();
        break;
    }
    return 0;
}
