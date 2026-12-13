typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[16]; } MT;
typedef struct {
    MT m;
    V3 dir;
    V3 side;
    V3 pos;
    V3 vel;
    V3 sm;
    f32 f7C;
    f32 f80;
    u8 pad84[4];
    f32 rad;
    f32 speed;
    s32 f90;
    u8 pad94[0xA0 - 0x94];
    s16 timer;
    s16 state;
    s16 type;
    s16 fA6;
    s16 fA8;
    s16 fAA;
    s16 fAC;
    s16 bounces;
    s16 fB0;
    u8 padB2[2];
} BL;
typedef struct { BL b[50]; u8 pad[0x26AE - 50 * 0xB4]; s16 count; } POOL;
typedef struct { V3 pos; u8 padC[0xB8 - 0xC]; V3 fB8, fC4; u8 padD0[0x558 - 0xD0]; s32 f558; u8 pad55C[0x668 - 0x55C]; } PLR;
typedef struct {
    u8 pad0[0xC];
    s32 *P32 fC;
    V3 pos;
    u8 pad1C[0x28 - 0x1C];
    V3 f28;
    u8 pad34[0x298 - 0x34];
    V3 f298;
    u8 pad2A4[0x340 - 0x2A4];
    V3 dir;
    u8 pad34C[0x398 - 0x34C];
    V3 f398;
    u8 pad3A4[0x3B2 - 0x3A4];
    u16 f3B2, f3B4, f3B6;
    
#ifdef TARGET_PC /* the track-progress word (lap << 16 | progress) is an s32: on PC its low half comes first */
u8 pad3B8[0x430 - 0x3B8]; u16 f432; u16 f430;
#else
u8 pad3B8[0x432 - 0x3B8];
    u16 f432;
#endif

    u8 pad434[0x560 - 0x434];
    s32 f560;
    u16 f562;
} SH;
#ifdef TARGET_PC /* the caller passes s32s at 0x24..0x34: on PC each word's low half comes first */
typedef struct { V3 dir; V3 fC; V3 f18; u16 f26; u8 pad26[2]; u16 f2A; u8 pad2A[2]; u16 f2E; u8 pad2E[2]; u16 f32; u8 pad32[2]; u16 f36; u8 pad36[2]; f32 f38; } SH2;
#else
typedef struct { V3 dir; V3 fC; V3 f18; u8 pad24[2]; u16 f26; u8 pad28[2]; u16 f2A; u8 pad2C[2]; u16 f2E; u8 pad30[2]; u16 f32; u8 pad34[2]; u16 f36; f32 f38; } SH2;
#endif
typedef struct { u8 pad[5848]; s32 mode; } GS;
extern POOL D_80168FC0;
extern s32 D_8017C958, D_80091968;
extern PLR D_80170880[];
extern GS D_80182EA8;
void func_80057B74(f32 *a, f32 *b, f32 *o);
void func_80056788(f32 *x, f32 *y, f32 *z);
void func_8005DF20(f32, f32, f32, f32, f32, f32, s32, s32, f32, s32);
void func_8010DAE0(BL *);
s16 func_80058940(s32);
f32 sqrtf(f32);

s32 func_8010D09C(SH * P32 o, V3 * P32 at, s32 kind, s32 alt) {
    POOL *g80_1;
    V3 tmp;
    f32 tbl[10] = { 1.0f, 3.0f, 1.0f, 1.0f, 1.0f, 1.0f, 3.0f, 6.0f, 15.0f, 10.0f };
    V3 d;
    V3 t;
    BL *b;
    PLR *p;
    SH2 *q;
    V3 *nd;
    s32 i, n, best_i, id, vol;
    f32 best, best_d, r, dt, c, spd, pitch, cs;

    n = 0;
    switch (kind) {
    case -1:
        if (D_80168FC0.count == 50) {
            break;
        }
        g80_1 = &D_80168FC0;
        for (i = 0, b = (*g80_1).b; i < 50; i++, b++) {
            if (b->state == 0) {
                b->pos.x = at->x;
                b->pos.y = at->y;
                b->pos.z = at->z;
                b->timer = 17;
                b->state = 2;
                b->fA6 = 0;
                b->type = kind;
                (*g80_1).count++;
                return 0;
            }
        }
        return 0;
    case 4:
        n++;
    case 3:
        n++;
    case 2:
    case 9:
        n++;
    case 1:
        n++;
    case 0:
    case 6:
    case 7:
    case 8:
        if (D_80168FC0.count == 50) {
            break;
        }
        best = 0.996f;
        best_d = 0.0f;
        best_i = -1;
        if (kind >= 6 && kind <= 8) {
            r = 40.0f;
        } else if (alt != 0) {
            r = 50.0f;
        } else if (kind == 0) {
            r = 100.0f;
        } else if (kind == 1) {
            r = 80.0f;
        } else if (kind == 2) {
            r = 80.0f;
        } else if (kind == 3) {
            r = 67.0f;
        } else {
            r = 50.0f;
        }
        if ((D_80182EA8.mode != 2 || o->f560 > 0) && D_8017C958 == 0) {
            for (i = 0; i < D_80091968; i++) {
                p = &D_80170880[i];
                nd = &o->dir;
                if ((void *)p != (void *)o && p->f558 < 129) {
                    d.x = p->pos.x - o->pos.x;
                    d.y = p->pos.y - o->pos.y;
                    d.z = p->pos.z - o->pos.z;
                    dt = d.x * nd->x + d.y * nd->y + d.z * nd->z;
                    if (!(dt <= 0.0f) && !(4096.0f < dt)) {
                        func_80056788(&d.x, &d.y, &d.z);
                        cs = d.x * nd->x + d.y * nd->y + d.z * nd->z;
                        if (best < cs) {
                            best = cs;
                            best_d = dt;
                            best_i = i;
                        }
                    }
                }
            }
        }
        if (best_i == -1) {
            d = o->dir;
        } else {
            spd = sqrtf(o->f398.x * o->f398.x + o->f398.y * o->f398.y + o->f398.z * o->f398.z);
            spd += r;
            c = best_d / spd * 0.5f;
            t.x = (D_80170880[best_i].fB8.x + D_80170880[best_i].fC4.x) * c;
            t.y = (D_80170880[best_i].fB8.y + D_80170880[best_i].fC4.y) * c;
            t.z = (D_80170880[best_i].fB8.z + D_80170880[best_i].fC4.z) * c;
            d.x = D_80170880[best_i].pos.x + t.x - o->pos.x;
            d.y = D_80170880[best_i].pos.y + t.y - o->pos.y;
            d.z = D_80170880[best_i].pos.z + t.z - o->pos.z;
            func_80056788(&d.x, &d.y, &d.z);
        }
        for (i = 0; i < 50; i++) {
            b = &D_80168FC0.b[i];
            if (b->state != 0) {
                continue;
            }
            b->dir.x = -o->f298.x;
            b->dir.y = -o->f298.y;
            b->dir.z = -o->f298.z;
            func_80057B74(&d, &b->dir, &tmp);
            func_80057B74(&tmp, &d, &b->dir);
            func_80056788(&b->dir.x, &b->dir.y, &b->dir.z);
            if (D_8017C958 != 0) {
                b->pos = o->f28;
            } else {
                b->pos = o->pos;
            }
            spd = sqrtf(o->f398.x * o->f398.x + o->f398.y * o->f398.y + o->f398.z * o->f398.z);
            spd += r;
            b->speed = spd;
            if (*o->fC == 0 && kind < 5) {
                b->pos.y += 60.0f;
            } else {
                b->pos.y += 40.0f;
            }
            b->vel.x = d.x * spd;
            b->vel.y = d.y * spd;
            b->vel.z = d.z * spd;
            func_80057B74(&b->vel, &b->dir, &b->side);
            func_80056788(&b->side.x, &b->side.y, &b->side.z);
            b->timer = 200;
            b->state = 1;
            b->rad = tbl[kind];
            b->type = kind;
            D_80168FC0.count++;
            b->fA8 = o->f3B2;
            b->fAA = o->f3B4;
            b->fAC = o->f3B6;
            b->f90 = o->f432;
            b->bounces = n;
            b->fB0 = *(u16 *)((u8 *)o + N64_SUBWORD(0x562, 2)); /* low half of the s32 f560 */
            if (alt != 0) {
                b->vel.x = -d.x * r;
                b->vel.y = -d.y * r;
                b->vel.z = -d.z * r;
                b->pos.x += -d.x * 200.0f;
                b->pos.y += -d.y * 200.0f;
                b->pos.z += -d.z * 200.0f;
            }
            func_8010DAE0(b);
            switch (kind) {
            case 0:
            case 5:
            case 6:
            default:
                id = 55;
                pitch = 1.3f;
                vol = 50000;
                break;
            case 1:
            case 7:
                id = 56;
                pitch = 1.25f;
                vol = 55000;
                break;
            case 2:
            case 8:
                id = 56;
                pitch = 1.1f;
                vol = 60000;
                break;
            case 3:
                id = 57;
                pitch = 1.0f;
                vol = 0x10000;
                break;
            case 4:
                id = 57;
                pitch = 1.25f;
                vol = 0x10000;
                break;
            case 9:
                id = 55;
                pitch = 1.5f;
                vol = 0x10000;
                break;
            }
            func_8005DF20(b->pos.x, b->pos.y, b->pos.z, b->vel.x, b->vel.y, b->vel.z, id, 0, pitch, vol);
            return 1;
        }
        return 1;
    case 5:
    case 16:
        if (D_80168FC0.count == 50) {
            return 0;
        }
        do {
            q = (SH2 *)o;
            d = q->dir;
        } while (0);
        func_80056788(&d.x, &d.y, &d.z);
        for (i = 0; i < 50; i++) {
            b = &D_80168FC0.b[i];
            if (b->state != 0) {
                continue;
            }
            b->dir = q->fC;
            func_80057B74(&d, &b->dir, &tmp);
            func_80057B74(&tmp, &d, &b->dir);
            func_80056788(&b->dir.x, &b->dir.y, &b->dir.z);
            b->pos.x = q->f18.x;
            b->pos.y = q->f18.y;
            b->pos.z = q->f18.z;
            b->speed = q->f38 + 50.0f;
            b->vel.x = d.x * b->speed;
            b->vel.y = d.y * b->speed;
            b->vel.z = d.z * b->speed;
            func_80057B74(&b->vel, &b->dir, &b->side);
            func_80056788(&b->side.x, &b->side.y, &b->side.z);
            b->timer = 200;
            b->state = 1;
            b->rad = 1.0f;
            b->fB0 = q->f36;
            D_80168FC0.count++;
            b->fA8 = q->f26;
            b->fAA = q->f2A;
            b->fAC = q->f2E;
            b->f90 = q->f32;
            if (kind == 16) {
                b->bounces = 0;
            } else {
                b->bounces = 1;
            }
            b->type = kind;
            func_8010DAE0(b);
            if (kind == 16) {
                func_8005DF20(b->pos.x, b->pos.y, b->pos.z, b->vel.x, b->vel.y, b->vel.z, 59, 0, func_80058940(256) / 2560.0f + 1.4f, 60000);
            } else if (kind == 5) {
                func_8005DF20(b->pos.x, b->pos.y, b->pos.z, b->vel.x, b->vel.y, b->vel.z, 59, 0, func_80058940(256) / 2560.0f + 0.8f, 0x10000);
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 0;
}
