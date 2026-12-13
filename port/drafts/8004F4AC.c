typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[4][4]; } MT;
typedef struct { u16 col; u8 f2; u8 f3; u16 f4; u16 f6; u8 pad8[4]; } FE;
typedef struct { u32 f0; u8 pad4[12]; } TB;
typedef struct {
    s32 f0, f4, f8, fC, f10; u8 pad14[0x1C - 0x14]; s32 *P32 f1C; s32 f20; u8 pad24[4]; s32 f28; u8 pad2C[4]; s32 f30;
    u8 pad34[4]; s32 f38; u8 pad3C[4]; s32 f40; TB *P32 f44; u8 pad48[4]; V3 *P32 f4C; FE *P32 f50; s32 f54; s32 f58; s32 f5C;
    MT f60; MT fA0; MT fE0; MT f120; s32 f160, f164, f168, f16C, f170, f174;
} MD;
extern s32 D_80091FCC, D_80091FD0;
void func_8004F440(MD *);
s32 func_8004D380(void);
void *P32 func_8004D4A8(s32);
void func_80057C20(void *, void *, void *, V3 *);
void func_80056A90(MT *, f32, f32, f32);
void func_8013BDF4(s32 *a);
#define RL(f, T) if (o->f != 0) { o->f = (T)PC_ADDR(((s32)o->f & 0xFFFFFF) + base); }

void func_8004F4AC(MD * P32 o, s32 base) {
    V3 pad;
    V3 ax;
    FE *e;
    TB *tb;
    V3 *nv;
    V3 *n;
    u16 *buf;
    u16 *map;
    s32 i, j, k, max, b, v, ns;
    u16 a;  /* u16 as on the N64 (lhu): s16 made sums of 32768 and up negative, so too little was allocated */
    s32 r, g, bl, t, axis, sgn;
    u32 p;
    s32 *img;
    f32 x, y, z, fx, fy, fz, tt;

    f32 q_131;
    RL(f20, s32);
    RL(f28, s32);
    RL(f30, s32);
    RL(f5C, s32);
    RL(f4C, V3 *);
    RL(f1C, s32 *);
    RL(f38, s32);
    RL(f40, s32);
    RL(f50, FE *);
    RL(f54, s32);
    RL(f160, s32);
    RL(f164, s32);
    RL(f168, s32);
    RL(f16C, s32);
    RL(f170, s32);
    RL(f174, s32);
    max = 0;
    a = 0;
    b = 0;
    e = o->f50;
    for (i = 0; i < o->f58; i++, e++) {
        e->f2 &= 0xEF;
    }
    func_8004F440(o);
    buf = PC_ADDR(func_8004D380());
    buf[max] = 0;
    e = o->f50;
    for (i = 0; i < o->f58; e++, i++) {
        e->f6 += a;
        b = e->f4 += b;
        a = e->f6;
        if (max < a) {
            max = a;
            buf[a] = 0;
        }
    }
    e = o->f50;
    for (i = 0; i < o->f58; i++) {
        if (e->f2 & (D_80091FD0 | 0x10)) {
            buf[e->f6] = 1;
        }
        e++;
    }
    k = 0;
    for (i = 0; i < max + 1; i++) {
        if (buf[i] != 0) {
            k++;
        }
    }
    o->f4C = func_8004D4A8(k * 12);
    map = PC_ADDR(func_8004D380());
    k = 0;
    for (i = 0; i < max + 1; i++) {
        if (buf[i] != 0) {
            map[i] = k++;
        } else {
            do {
                map[i] = 0xFFFF;
            } while (0);
        }
    }
    ns = 0;
    e = o->f50;
    tb = o->f44;
    nv = o->f4C;
    for (i = 0; i < o->f58; e++, i++) {
        if (map[e->f6] == 0xFFFF) {
            e->f6 = 0;
            continue;
        }
        r = e->col & 0x1F;
        g = (e->col >> 5) & 0x1F;
        bl = (e->col >> 10) & 0x1F;
        if (D_80091FCC != 0) {
            k = bl;
            bl = g;
            g = k;
            e->col = (g << 5) | (bl << 10) | r;
            if (e->f3 & 0x80) {
                e->f3 ^= 0x20;
            }
        }
        e->f6 = map[e->f6];
        v = e->f6;
        if (v == ns) {
            p = tb[e->f4].f0;
            if (p & 0x80000000) {
                p |= 0x80000000;
                func_80057C20((u8 *)p + r * 6, (u8 *)p + g * 6, (u8 *)p + bl * 6, &nv[v]);
            } else {
                p |= 0x80000000;
                func_80057C20((u8 *)p + r * 16, (u8 *)p + g * 16, (u8 *)p + bl * 16, &nv[v]);
            }
            ns++;
        }
        x = (&nv[v])->x;
        ax.x = 1.0f;
        ax.y = 0.0f;
        ax.z = 0.0f;
        {
            q_131 = ax.y;
            ax.y = ax.x;
            ax.x = ax.z;
            ax.z = q_131;
        }
        z = (&nv[v])->z;
        y = (&nv[v])->y;
        tt = ax.y;
        ax.y = ax.x;
        ax.x = ax.z;
        ax.z = tt;
        fx = x;
        fy = y;
        fz = z;
        if (fx < 0.0f) {
            x = -fx;
        }
        if (y < 0.0f) {
            fy = -y;
        }
        if (z < 0.0f) {
            fz = -z;
        }
        axis = 0;
        if (fy < x && fz < x) {
            axis = 2;
        }
        if (fy < fz && x <= fz) {
            axis = 1;
        }
        switch (axis) {
        case 0:
            if (y < 0.0f) {
                sgn = 0;
            } else {
                sgn = 1;
            }
            break;
        case 1:
            sgn = 0;
            if (z < 0.0f) {
                sgn = 1;
            }
            break;
        case 2:
            sgn = 0;
            if (fx < 0.0f) {
                sgn = 1;
            }
            break;
        }
        e->f3 = (e->f3 & 0x1F) | (axis << 6) | (sgn << 5);
    }
    if (D_80091FCC != 0) {
        o->f10 = -(o->f10 + o->f8 * o->f4);
        img = o->f1C;
        if (img != 0) {
            for (i = 0; i < o->fC; i++) {
                for (max = 0; max < o->f8 / 2; max++) {
                    t = img[i * o->f8 + max];
                    img[i * o->f8 + max] = img[i * o->f8 + o->f8 - max - 1];
                    img[i * o->f8 + o->f8 - max - 1] = t;
                }
            }
        }
    }
    func_80056A90(&o->f60, 0.0f, 0.0f, 0.0f);
    func_80056A90(&o->fA0, 0.0f, 0.0f, 0.0f);
    func_80056A90(&o->fE0, 0.0f, 0.0f, 0.0f);
    func_80056A90(&o->f120, 0.0f, 0.0f, 0.0f);
    if (D_80091FCC != 0) {
        func_8013BDF4(PC_ADDR(o->f5C));
    }
}
