typedef struct {
    s32 snd;
    u32 id;
    u8 flags, minp, fA, fB;
    f32 fC, f10;
}
TD;
typedef struct {
    s16 type;
    u8 pad2[0x12];
    f32 f14, f18, f1C;
    u8 pad20[0x48];
}
PT;
typedef struct MI_ {
    u8 pad0[4];
    s32 f4;
    u8 pad8[8];
    u32 n;
    u8 pad14[4];
    PT part[26];
    u8 padAC8_[0xAC8 - 0x18 - 26 * 0x68];
    TD *P32 def;
    s32 snd;
    s32 fAD0, fAD4, fAD8, fADC;
    u32 fAE0;
    f32 ax, ay, az;
    struct MI_ *P32 next;
}
MI;
typedef struct {
    u8 pad[0x430];
    s16 lap;
}
PS;
typedef struct {
    f32 x, y, z;
    u8 padC[0xA4];
    s32 fB0;
    u8 padB4[0x1C];
    PS *P32 fD0;
    u8 padD4[0x10C];
    s32 f1E0;
}
PR;
extern MI *P32 D_8018D73C;
extern PR *P32 D_8018D610;
extern f32 D_8018D634, D_8018D638, D_8018D63C, D_8018D640;
extern s32 D_800B3328, D_80091E74, D_80091FCC;
void func_8009EDA8(MI *);
void func_800A69B4(PR * P32 p) {
    MI *m;
    f32 x, y, z, r, rr;
    s32 lap;
    PT *pt;
    f32 *pr;

    m = D_8018D73C;
    if (p->f1E0 != 0 || p->fD0 == 0) return;
    D_8018D610 = p;
    for (; m != 0; m = m->next) {
        x = p->x + m->ax;
        y = p->y + m->ay;
        z = p->z + m->az;
        if (m->fAD0 != 0) {
            if (m->def->fB == 1 && m->f4 == 0) {
                lap = p->fD0->lap - 1;
                if (lap < 0) lap = 0;
                if (!((m->def->fA >> (lap % 3)) & 1)) continue;
            }
            D_8018D634 = x;
            D_8018D638 = y;
            D_800B3328 = 1;
            pr = &D_8018D640;
            r = p->fB0 + 500.0f;
            D_8018D63C = z;
            if (!(m->def->f10 <= r)) r = m->def->f10;
            *pr = r;
            func_8009EDA8(m);
            D_800B3328 = 0;
            m->fAD4 = D_80091E74;
        } else {
            lap = p->fD0->lap - 1;
            if (lap < 0) lap = 0;
            if (((m->def->fA >> (lap % 3)) & 1) && m->fADC < lap) {
                x += m->part[m->fAE0].f14;
                y += m->part[m->fAE0].f1C;
                z += m->part[m->fAE0].f18;
                rr = p->fB0 * m->def->fC;
                if (D_80091FCC != 0) x = (p->x + p->x) - x;
                if (x * x + y * y + z * z < rr * rr) {
                    m->fADC = lap;
                    m->fAD4 = D_80091E74;
                }
            }
        }
    }
}
