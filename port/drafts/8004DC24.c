typedef struct { u32 origin, yScale, vStart, vBurst, vIntr; } FR;
typedef struct { u8 type; u32 ctrl, width, burst, vSync, hSync, leap, hStart, xScale, vCurrent; FR fld[2]; } VM;
typedef struct { s16 h[2]; } U;
extern s32 D_80000300;
extern VM D_80095650[];
extern u8 D_80090E94[];
void func_8004D8C0(s32 w, s32 h);
void func_8007BCA8(void);

void func_8004DC24(VM * P32 m, s32 w, s32 h, s32 dx, s32 dy, s32 a5, s32 a6) {
    U v0, v1, o0, o1;
    s16 c[2];
    s32 hlo;
    s32 idx, hs, hs0, hw, sw, ys, xs;
    s32 vh0;
    s32 sv0;
    s32 sv1;
    s16 vh1;
    s16 hl;

    s32 hc;
    func_8004D8C0(w, h);
    idx = (h > 256) << 1;
    if (w > 320) {
        idx |= 1;
    }
    switch (D_80000300) {
    case 0:
        idx += 4;
        break;
    case 1:
        break;
    case 2:
        idx += 8;
        break;
    }
    *m = D_80095650[D_80090E94[idx]];
    if (D_80090E94[idx] == 16) {
        m->fld[0].yScale = 853;
        m->fld[0].vStart = 0x2C0268;
    }
    hs0 = m->hStart;
    hlo = (s16)hs0;
    hw = hlo - (hs0 >> 16);
    sw = (w * hw) / w;
    *(s32 *)&v0 = m->fld[0].vStart;
    vh0 = v0.h[1] - v0.h[0];
    *(s32 *)&v1 = m->fld[1].vStart;
    o0 = v0;
    o1 = v1;
    vh1 = v1.h[1] - v1.h[0];
    sv0 = (h * vh0) / h;
    sv1 = (h * vh1) / h;
    c[0] = v0.h[0] + vh0 / 2;
    c[0] -= dy;
    ys = m->fld[0].yScale & 0xFFFF0000;
    c[1] = v1.h[0] + vh1 / 2;
    v0.h[1] = c[0] + sv0 / 2 - a6 * 2;
    c[1] -= dy;
    v0.h[0] = c[0] - sv0 / 2 + a6 / 2;
    ys |= (((h - 3) << 11) / (v0.h[1] - v0.h[0])) & 0xFFFF;
    {
        hc = hw / 2 + (hs0 >> 16) - dx;
        hs = ((hc - sw / 2 + a5 / 2) << 16) | ((hc + sw / 2 - a5 * 2) & 0xFFFF);
    }
    v0.h[1] -= 3;
    do {
        v1.h[1] = c[1] + sv1 / 2 - a6 * 2;
        v1.h[0] = c[1] - sv1 / 2 + a6 / 2;
        v1.h[1] -= 3;
        hl = hs;
        xs = (w << 10) / (hl - (hs >> 16));
        if (o0.h[1] < v0.h[1]) {
            v0.h[1] = o0.h[1];
        }
        if (o1.h[1] < v1.h[1]) {
            v1.h[1] = o1.h[1];
        }
        if (hlo < hl) {
            hs = (hs & 0xFFFF0000) | (hs0 & 0xFFFF);
        }
        m->fld[1].yScale = ys;
        m->fld[0].yScale = ys;
        m->fld[0].vStart = *(s32 *)&v0;
        m->fld[1].vStart = *(s32 *)&v1;
        m->fld[0].origin = 0;
        m->fld[1].origin = w * 2;
        m->width = w;
        m->xScale = xs;
        m->hStart = hs;
        func_8007BCA8();
    } while (0);
}
