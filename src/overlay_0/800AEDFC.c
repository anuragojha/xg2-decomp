typedef struct { u8 pad0[0x530]; s32 f530; s32 f534; } PV;
typedef struct { u8 pad0[8]; s32 f8; } VX;
typedef struct {
    u8 pad0[0x4C];
    s32 state;
    s32 t;
    u8 pad54[0x2DC - 0x54];
    f32 f2DC;
    u8 pad2E0[0x390 - 0x2E0];
    PV *P32 f390;
    u8 pad394[0x4D8 - 0x394];
    s32 f4D8;
    u8 pad4DC[0x4E4 - 0x4DC];
    s32 f4E4;
    u8 pad4E8[0x560 - 0x4E8];
    s32 f560;
    u8 pad564[0x580 - 0x564];
    f32 f580;
} AN;
typedef struct { u8 pad[0x16F8]; VX *P32 f16F8[4]; } GS;
extern GS D_80182EA8;
extern s32 D_80173BC8, D_80091E74, D_8017C958;
extern u8 D_80092B38[];
void func_8005E004(AN *, s32);
s32 func_800AE614(s32);
f32 fabsf(f32);

#define ABS(x) ((x) < 0 ? -(x) : (x))
#define SET(s) { o->state = (s); o->t = 0; }

void func_800AEDFC(AN * P32 o) {
    s32 done = 0;
    s32 busy = 0;
    PV *pv = o->f390;
    s32 flags = 0;
    s32 sp;
    s32 len;
    f32 v;

    switch (o->state) {
    case 7:
        sp = o->f580 * 16.0f;
        flags = 3;
        break;
    case 1:
        sp = o->f580 * 6.0f;
        flags = 3;
        break;
    case 4:
        sp = o->f580 * 3.0f;
        flags = 3;
        break;
    case 0:
        sp = 0;
        if (o->f4D8 >= 6) {
            sp = o->f580 * 3.0f;
        }
        flags = 3;
        break;
    case 2:
        sp = o->f580 * 4.0f;
        break;
    case 3:
        sp = o->f580 * 1.5f;
        break;
    default:
        sp = 128;
        break;
    }
    if (ABS(sp) > 512) {
        sp = (sp < 0) ? -512 : 512;
    }
    sp /= 2;
    len = func_800AE614(o->state) << 8;
    if (((flags & 1) && o->t + sp >= len) ||
        ((flags & 2) && o->t + sp >= len / 2 && o->t < len / 2) ||
        ((flags & 1) && o->t + sp < 0) ||
        ((flags & 2) && o->t + sp < len / 2 && o->t >= len / 2)) {
        func_8005E004(o, 39);
    }
    o->t += sp;
    if (o->t >= len || o->t < 0 || ABS(sp) < 16) {
        done = 1;
    }
    if (pv != 0 && pv->f534 < 31 && pv->f530 != 0 && pv->f530 != 1 && pv->f530 != 6) {
        busy = 1;
    } else if (o->state == 0) {
        done = 1;
    }
    if (D_80173BC8 != 0) {
        if (o->state != 6) SET(6);
    } else if (0.1f < o->f2DC) {
        if (o->state != 3) SET(3);
    } else if (busy) {
        if (o->state != 0) SET(0);
    } else if (o->f4D8 < 6) {
        switch (o->state) {
        case 1:
        case 4:
        case 7:
            if (o->f4E4 < D_80091E74 - 20 && D_8017C958 == 0) {
                if (D_80092B38[D_80182EA8.f16F8[o->f560]->f8 % 13] != 0) {
                    func_8005E004(o, 44);
                } else {
                    func_8005E004(o, 45);
                }
                o->f4E4 = D_80091E74;
            }
            SET(2);
            break;
        case 2:
            if (done) SET(0);
            break;
        case 6:
            SET(0);
            break;
        }
    } else {
        v = fabsf(o->f580);
        if (v < 0.75f) {
            SET(5);
        } else if (v < 12.0f) {
            switch (o->state) {
            case 0:
            case 1:
            case 2:
            case 4:
                if (done) o->state = 7;
                break;
            case 7:
                break;
            default:
                SET(7);
                break;
            }
        } else if (v < 48.0f) {
            switch (o->state) {
            case 0:
            case 2:
            case 4:
            case 7:
                if (done) o->state = 1;
                break;
            case 1:
                break;
            case 3:
            case 5:
            case 6:
            default:
                SET(1);
                break;
            }
        } else {
            switch (o->state) {
            case 0:
            case 1:
            case 2:
            case 7:
                if (done) o->state = 4;
                break;
            case 4:
                break;
            default:
                SET(4);
                break;
            }
        }
    }
    o->t %= func_800AE614(o->state) << 8;
    if (o->t < 0) {
        o->t += func_800AE614(o->state) << 8;
    }
}
