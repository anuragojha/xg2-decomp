typedef struct { u32 w0, w1; } Gfx;
typedef struct { s32 f0; u8 pad4[8]; s32 fC; s32 f10; s32 f14; s32 f18; } TX;
extern Gfx *P32 D_80173CC0;
extern u8 D_800B6F48[], D_800B6F4C[];
extern s32 D_80182E88;
extern u16 D_800E6DE0, D_800E6DE2;
void func_800D72A0(s32);
void func_800D7344(void);
u16 func_800D7300(void);
void func_80065224(Gfx *P32 *);
s32 func_80066574();
void func_80063E4C(s32);
void func_80063ED0(s32);
s32 func_80065560(u16 *);
void func_80065274(Gfx *P32 *);
void func_80073368(Gfx *P32 *);
void func_800733A8(Gfx *P32 *);
s32 func_800639B0(u16);
void func_80074E6C(Gfx *P32 *, s32, s32, s16, s32, s32);

#define FADE(a, k) { a = 255; if (t->f10 != 0) { a = k; if (a < 60) { a = 255 - (60 - (k)) * 12; } else if (a > 240) { a = 255 - ((k) - 240) * 6; } else { a = 255; } if (a < 0) { a = 0; } } }

s32 func_800D73C4(TX * P32 t, s32 draw, s32 alpha, s32 * P32 flag) {
    u16 buf[2];
    s32 type[8];
    s32 pos[8];
    s32 off;
    s32 n, x, i, a, y;
    u16 c;

    off = 40;
    n = 0;
    y = 222;
    if (flag != 0) {
        *flag = 0;
    }
    func_800D72A0(t->f0);
    for (i = 0; i < t->fC; i++) {
        func_800D7344();
    }
    x = 0;
    if (t->f10 != 0) {
        if (t->f14 < 0) {
            off = (t->f14 - 1) / 2;
        } else {
            off = t->f14 / 2;
        }
    }
    if (alpha < 24) {
        draw = 0;
    }
    alpha = alpha * t->f18 / 255;
    if (draw != 0) {
        func_80065224(&D_80173CC0);
        func_80066574(&D_80173CC0, D_800B6F48, 0xC0C0C0);
    }
    func_80063E4C(12);
    func_80063ED0(-1);
    c = func_800D7300();
    while (c != 0) {
        if (c == '%') {
            c = 0;
            switch (func_800D7300()) {
            case 'A':
            case 'a':
                if (n < 8) {
                    type[n] = 1;
                    pos[n] = x;
                    n++;
                    x += 18;
                }
                break;
            case 'B':
            case 'b':
                if (n < 8) {
                    type[n] = 0;
                    pos[n] = x;
                    n++;
                    x += 18;
                }
                break;
            case 'S':
            case 's':
                if (n < 8) {
                    type[n] = 6;
                    pos[n] = x;
                    n++;
                    x += 18;
                }
                break;
            case 'Z':
            case 'z':
                if (n < 8) {
                    type[n] = 7;
                    pos[n] = x;
                    n++;
                    x += 18;
                }
                break;
            case 'L':
            case 'l':
                if (n < 8) {
                    type[n] = 8;
                    pos[n] = x;
                    n++;
                    x += 18;
                }
                break;
            case 'R':
            case 'r':
                if (n < 8) {
                    type[n] = 9;
                    pos[n] = x;
                    n++;
                    x += 18;
                }
                break;
            case 'C':
            case 'c':
                switch (func_800D7300()) {
                case 'u':
                    if (n < 8) {
                        type[n] = 2;
                        pos[n] = x;
                        n++;
                        x += 18;
                    }
                    break;
                case 'd':
                    if (n < 8) {
                        type[n] = 3;
                        pos[n] = x;
                        n++;
                        x += 18;
                    }
                    break;
                case 'l':
                    if (n < 8) {
                        type[n] = 4;
                        pos[n] = x;
                        n++;
                        x += 18;
                    }
                    break;
                case 'r':
                    if (n < 8) {
                        type[n] = 5;
                        pos[n] = x;
                        n++;
                        x += 18;
                    }
                    break;
                }
                break;
            case 'D':
            case 'd':
                switch (func_800D7300()) {
                case 'u':
                    if (n < 8) {
                        type[n] = 10;
                        pos[n] = x;
                        n++;
                        x += 18;
                    }
                    break;
                case 'd':
                    if (n < 8) {
                        type[n] = 11;
                        pos[n] = x;
                        n++;
                        x += 18;
                    }
                    break;
                case 'l':
                    if (n < 8) {
                        type[n] = 12;
                        pos[n] = x;
                        n++;
                        x += 18;
                    }
                    break;
                case 'r':
                    if (n < 8) {
                        type[n] = 13;
                        pos[n] = x;
                        n++;
                        x += 18;
                    }
                    break;
                }
                break;
            case '%':
                c = '%';
                break;
            case '-':
                if (flag != 0) {
                    *flag = 1;
                }
                break;
            case '0':
                if (n < 8) {
                    type[n] = -1;
                    pos[n] = x;
                    n++;
                    x += 18;
                }
                break;
            case '1':
                if (n < 8) {
                    type[n] = -2;
                    pos[n] = x;
                    n++;
                    x += 18;
                }
                break;
            case '2':
                if (n < 8) {
                    type[n] = -3;
                    pos[n] = x;
                    n++;
                    x += 18;
                }
                break;
            case '3':
                if (n < 8) {
                    type[n] = -4;
                    pos[n] = x;
                    n++;
                    x += 18;
                }
                break;
            case '4':
                if (n < 8) {
                    type[n] = -5;
                    pos[n] = x;
                    n++;
                    x += 18;
                }
                break;
            case '5':
                if (n < 8) {
                    type[n] = -6;
                    pos[n] = x;
                    n++;
                    x += 18;
                }
                break;
            }
        }
        if (c == 13 || c == 10) {
            c = 0;
            continue;
        }
        if (c != 0) {
            buf[0] = c;
            buf[1] = 0;
            if (draw != 0) {
                FADE(a, off + x);
                if (a > 0) {
                    func_80066574(&D_80173CC0, D_800B6F4C, off + x, y, 1, 1, alpha * a / 255, buf);
                }
            }
            x += (func_80065560(buf) & 0xFFFF) + D_80182E88;
            if (buf[0] == ' ') {
                x--;
            }
        }
        c = func_800D7300();
    }
    if (draw != 0) {
        func_80065274(&D_80173CC0);
        func_80073368(&D_80173CC0);
        { Gfx *g = D_80173CC0++; g->w0 = 0xFC119623; g->w1 = 0xFF2FFFFF; }
        for (i = 0; i < n; i++) {
            FADE(a, off + pos[i] + 4);
            if (a > 0) {
                { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
                { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = ((alpha * 128 / 255) * a / 255) | 0xFFFFFF00; }
                if (type[i] < 0) {
                    func_80074E6C(&D_80173CC0, func_800639B0(D_800E6DE2), ~type[i], ((u16)pos[i] + off + 10) * 4, (y - 3) * 4, 0xC000);
                } else {
                    func_80074E6C(&D_80173CC0, func_800639B0(D_800E6DE0), type[i], ((u16)pos[i] + off + 10) * 4, (y - 3) * 4, 0x10000);
                }
            }
        }
        func_800733A8(&D_80173CC0);
    }
    return x;
}
