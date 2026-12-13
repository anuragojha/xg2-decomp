typedef struct { f32 x, y, z; } V3;
typedef struct { s32 w[0x42]; } S108;
typedef struct { s16 f0, idx; u8 pad4[4]; V3 a[2]; V3 b[2]; V3 c[2]; V3 d[2]; u8 pad68[0x10]; f32 f78, f7C; union { s32 w; struct {
#ifdef TARGET_PC /* the track-progress word (lap << 16 | progress): on PC its low half comes first */
u16 lo, hi;
#else
u16 hi, lo;
#endif
} h; } f80; u8 pad84[4]; } TP;
typedef struct EL { V3 p; u8 padC[4]; V3 f10; V3 f1C; V3 f28; V3 f34; u8 pad40[0xB8 - 0x40]; V3 fB8; V3 fC4; V3 fD0; V3 fDC; u8 padE8[0xF4 - 0xE8]; V3 fF4; u8 pad100[0x10C - 0x100]; f32 f10C; u8 pad110[0x190 - 0x110]; S108 f190; V3 f298; u8 pad2A4[4]; s32 f2A8; u8 pad2AC[0x398 - 0x2AC]; V3 f398; u8 pad3A4[0x3B0 - 0x3A4]; TP trk; u8 pad438[0x450 - 0x438]; s32 f450; u8 pad454[0x4E0 - 0x454]; s32 f4E0; u8 pad4E4[0x518 - 0x4E4]; V3 f518, f524, f530, f53C; u8 pad548[0x568 - 0x548]; s32 f568; s32 f56C; u8 pad570[0x654 - 0x570]; struct EL *P32 next; } EL;
typedef struct { TP trk; S108 f88; V3 f190; u8 pad19C[0x1B0 - 0x19C]; EL *P32 f1B0; u8 pad1B4[4]; f32 f1B8, f1BC; s32 f1C0; s16 state, type, timer; } OB;
extern s32 D_8017CC58, D_80168EAC, D_80092B88;
EL *P32 func_800F7FA8(PC_DECL_AS(u16, s32));
EL *P32 func_800F7FC8(PC_DECL_AS(u16, s32));
void func_8005E004(u8 *a0, s32 a1);
void func_80056788(f32 *x, f32 *y, f32 *z);
void func_80097F10(s32, s32);
void func_8014B404(EL *);
void func_8012A290(EL *, f32, f32, s32);
s32 func_800F1604(TP *t, Vec3f *p, Vec3f *out);
void func_8005CE14(s32 a0);
u8 *P32 func_80061A9C(u8 *d, s32 c, u32 n);
void func_8005E2E4(V3 *, void *, s32, f32, s32, s32 *);
f32 sqrtf(f32);

void func_80128704(OB * P32 o, OB * P32 b2) {
    V3 d;
    V3 out;
    s32 snd[3];
    V3 *pa, *pb, *pc, *pd;
    f32 s, w, k, along, side, up;
    EL *e;
    s32 n;
    s32 old;

    switch (o->type) {
    case 0:
    case 4:
        switch (o->state) {
        case 0:
        case 6:
            o->f1BC += D_8017CC58 << 7;
            if (o->f1BC >= 4096.0f) {
                if (o->type == 4) {
                    o->state = 7;
                } else {
                    o->state = 2;
                }
                o->f1BC = 4096.0f;
            }
            break;
        case 2:
            if (o->timer != 0) {
                o->timer -= D_8017CC58;
            }
            if (o->f1B0->f4E0 == -1 && o->timer > 0) {
                break;
            }
            if (o->timer <= 0) {
                o->f1B0->f4E0 = -2;
            } else {
                o->f1B0->f4E0 = -1;
            }
            o->state = 3;
            o->timer = 1800;
            b2->trk = o->f1B0->trk;
            b2->state = 0;
            b2->timer = 1800;
            b2->f1BC = 0.0f;
            b2->f1B8 = (b2->trk.f78 + b2->trk.f7C) * 0.0025f;
            func_8005E004(o->f1B0, 52);
            break;
        case 3:
            if (o->timer != 0) {
                o->timer -= D_8017CC58;
                if (o->timer > 0) {
                    break;
                }
            }
            o->state = 4;
            o->f1BC = 4096.0f;
            break;
        case 4:
            o->f1BC -= D_8017CC58 << 7;
            if (o->f1BC <= 0.0f) {
                o->f1BC = 0.0f;
                o->timer = 0;
                D_80168EAC = 1;
            }
            break;
        case 7:
            o->timer -= D_8017CC58;
            break;
        case 1:
        case 5:
            break;
        }
        break;
    case 1:
    case 5:
        switch (o->state) {
        case 0:
        case 6:
            o->f1BC += D_8017CC58 << 7;
            if (o->f1BC >= 4096.0f) {
                o->state = 3;
                o->f1BC = 4096.0f;
            }
            break;
        case 3:
            pd = &o->trk.d[o->trk.idx];
            pb = &o->trk.b[o->trk.idx];
            pa = &o->trk.a[o->trk.idx];
            pc = &o->trk.c[o->trk.idx];
            if (o->type == 1) {
                k = o->f1B8 * 100.0f;
                w = 200.0f;
            } else {
                k = o->f1B8 * 100.0f;
                w = 600.0f;
            }
            n = 1;
            e = func_800F7FA8(PC_NUM_AS(u16, o->trk.f80.h.lo));
            if (e == 0) {
                n = 0;
                e = func_800F7FC8(PC_NUM_AS(u16, o->trk.f80.h.lo));
            }
            while (e != 0) {
                if (e->f450 == 0) {
                    d.x = e->p.x - pa->x;
                    d.y = e->p.y - pa->y;
                    d.z = e->p.z - pa->z;
                    along = d.x * pd->x + d.y * pd->y + d.z * pd->z;
                    if (-k < along && along < k) {
                        side = d.x * pb->x + d.y * pb->y + d.z * pb->z;
                        if (side <= w && -w < side) {
                            d.x = along * pd->x + side * pb->x + pa->x;
                            d.y = along * pd->y + side * pb->y + pa->y;
                            d.z = along * pd->z + side * pb->z + pa->z;
                            d.x = e->p.x - d.x;
                            d.y = e->p.y - d.y;
                            d.z = e->p.z - d.z;
                            up = d.x * pc->x + d.y * pc->y + d.z * pc->z;
                            if (up >= 0.0f && up < 200.0f) {
                                func_8005E004(e, 80);
                                k = sqrtf(e->f398.x * e->f398.x + e->f398.y * e->f398.y + e->f398.z * e->f398.z);
                                along /= o->f1B8;
                                along *= b2->f1B8;
                                e->f190 = b2->f88;
                                e->f298 = b2->f190;
                                old = e->trk.f80.w;
                                e->trk = b2->trk;
                                if (o->state == 3) {
                                    e->trk.f80.w = old - (o->trk.f80.w - b2->trk.f80.w);
                                    e->f2A8 -= ((old & ~0xFFFF) - (b2->trk.f80.w & ~0xFFFF)) >> 16;
                                } else {
                                    old &= ~0xFFFF;
                                    e->trk.f80.w = e->trk.f80.h.lo | old;
                                }
                                pa = &b2->trk.a[b2->trk.idx];
                                pb = &b2->trk.b[b2->trk.idx];
                                pc = &b2->trk.c[b2->trk.idx];
                                pd = &b2->trk.d[b2->trk.idx];
                                if (pb->x == 0.0f && pb->y == 0.0f && pb->z == 0.0f) {
                                    d.x = 0.0f;
                                    d.z = 0.0f;
                                    d.y = 0.7f;
                                } else {
                                    d.x = pb->x;
                                    d.y = pb->y;
                                    d.z = pb->z;
                                }
                                func_80056788(&d.x, &d.y, &d.z);
                                e->f1C.x = pa->x - d.x * 40.0f + pd->x * along;
                                e->f1C.y = pa->y - d.y * 40.0f + pd->y * along;
                                e->f1C.z = pa->z - d.z * 40.0f + pd->z * along;
                                e->f10.x = e->f1C.x + pc->x * e->f10C;
                                e->f10.y = e->f1C.y + pc->y * e->f10C;
                                e->f10.z = e->f1C.z + pc->z * e->f10C;
                                e->fB8.x = pc->x * k;
                                e->fB8.y = pc->y * k;
                                e->fB8.z = pc->z * k;
                                e->fF4.x = pc->x;
                                e->fF4.y = pc->y;
                                e->fF4.z = pc->z;
                                e->fC4 = e->fB8;
                                e->f518 = e->f10;
                                e->f524 = e->f1C;
                                e->f530 = e->f10;
                                e->f53C = e->f1C;
                                e->f28 = e->f10;
                                e->fD0 = e->fB8;
                                e->f34 = e->f1C;
                                e->fDC = e->fC4;
                                e->f56C = 1;
                                e->p.x = e->f1C.x + (e->f10.x - e->f1C.x) * 0.5f;
                                e->p.y = e->f1C.y + (e->f10.y - e->f1C.y) * 0.5f;
                                e->p.z = e->f1C.z + (e->f10.z - e->f1C.z) * 0.5f;
                                if (e->f568 != 0) {
                                    func_80097F10(e->f568, 1);
                                }
                                if (D_80092B88 & 0x400) {
                                    func_8014B404(e);
                                }
                                func_8012A290(e, 1.0f, 1.0f, 1);
                                o->state = 4;
                                o->timer = 32;
                                b2->state = 4;
                                b2->timer = 32;
                                break;
                            }
                        }
                    }
                }
                e = e->next;
                if (e == 0 && n != 0) {
                    n--;
                    e = func_800F7FC8(PC_NUM_AS(u16, o->trk.f80.h.lo));
                }
            }
            if (o->state != 3) {
                break;
            }
            if (o->timer != 0) {
                o->timer -= D_8017CC58;
                if (o->timer > 0) {
                    break;
                }
            }
            o->state = 4;
            o->f1BC = 4096.0f;
            break;
        case 4:
            o->f1BC -= D_8017CC58 << 7;
            if (o->f1BC <= 0.0f) {
                o->f1BC = 0.0f;
                o->timer = 0;
                D_80168EAC = 1;
            }
            break;
        case 1:
        case 2:
        case 5:
            break;
        }
        break;
    }
    if (o->type != 5) {
        d = o->trk.a[o->trk.idx];
        func_800F1604(&o->trk, &d, &out);
    }
    if (D_80168EAC != 0) {
        if (o->f1C0 != 0) {
            func_8005CE14(o->f1C0);
            o->f1C0 = 0;
        }
    } else if (o->type != 2 && o->type != 5 && o->type != 4 && o->state != 1) {
        func_80061A9C(snd, 0, 12);
        { s32 vol = o->f1BC * 12.0f;
        func_8005E2E4(&o->trk.a[o->trk.idx], snd, 79, 1.0f, vol, &o->f1C0); }
    }
}
