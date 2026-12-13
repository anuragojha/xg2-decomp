typedef struct { f32 x, y, z; } V3;
typedef struct { u8 pad0[4]; s16 type; u8 pad6[10]; s32 f10; f32 f14; V3 pos; V3 f24; V3 f30; u8 pad3C[4]; V3 f40; u8 pad4C[0x68 - 0x4C]; } EN;
typedef struct { u8 pad0[4]; s32 f4; u8 pad8[8]; u32 n; EN e[1]; } ST;
extern f32 D_800E1F78, D_800E1F7C, D_800E46C8;
extern s32 D_800E46EC, D_800E46F0, D_800E46F4, D_800E46F8;
extern u8 D_800E1F30[];
void func_800567DC(f32 *x, f32 *y, f32 *z);
void func_80057B74(f32 *a, f32 *b, f32 *o);
s32 func_8006216C(s32 key);
void func_800A109C(f32);
void func_8005F5B0(s32, f32, f32, f32, f32, f32, s32);
void func_8005CD90(s32 a0, f32 a1, s32 a2, s32 a3, s32 a4);
s32 func_8005CCE0(s32 a0, f32 a1, s32 a2, s32 a3, s32 a4);
void func_8005CE14(s32 a0);

#define MIN(a, b) ((a) <= (b) ? (a) : (b))
#define CLAMP(x, lo, hi) (MIN(x, hi) <= (lo) ? (lo) : MIN(x, hi))
#define CLAMP2(x, lo, hi) (MIN(x, hi) > (lo) ? MIN(x, hi) : (lo))

void func_800BEBCC(ST * P32 st, s32 mode) {
    V3 d;
    V3 e;
    V3 a;
    V3 b;
    V3 c;
    EN *p1;
    EN *p2;
    EN *p3;
    EN *p4;
    s32 fB;
    f32 v26;
    s32 fA;
    s32 pan;
    s32 kind;
    f32 pitch;
    u32 i;
    f32 v28;
    f32 v20;
    f32 v24;
    f32 t;
    f32 s;
    f32 vol;
    s32 n;

    f32 q_183;
    p1 = 0;
    p2 = 0;
    p3 = 0;
    p4 = 0;
    fB = 0;
    v26 = 0.0f;
    fA = 0;
    pan = 64;
    kind = 2;
    pitch = 1.0f;
    i = 0;
    v28 = v26;
    v20 = v26;
    v24 = v20;

    for (; i < st->n; i++) {
        if (st->e[i].f10 != 0) {
            switch (st->e[i].type) {
            case 1:
                p1 = &st->e[i];
                break;
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
            case 20:
            case 21:
            case 22:
            case 23:
            case 36:
            case 39:
                p2 = &st->e[i];
                break;
            case 42:
                p3 = &st->e[i];
                break;
            case 60:
                p4 = &st->e[i];
                break;
            }
        }
    }
    if (p2 != 0 && p3 != 0) {
        if (mode == 10) {
            t = p3->f14 * 10.0f;
        } else {
            t = (p3->f14 - 1.0f) * 10.0f;
        }
        if (mode == 0 && st->f4 < 120) {
            pitch = 0.5f;
        } else {
            pitch = MIN(t * 0.0125f, 2.0f) + 0.15f;
        }
        s = 1.0f - t * 0.00390625f;
        if (!(0.0f <= s)) {
            s = 0.0f;
        } else {
        }
        v28 = s * MIN(t * 0.03125f, 0.5f);
        v26 = MIN(t * 0.0625f, 0.15f);
        v20 = MIN(t * 0.0625f, 0.75f);
        v24 = CLAMP(t * 0.015625f - 0.15f, 0.0f, 2.0f);
        if (mode == 10) {
        } else if (mode == 0) {
                if (st->f4 < 120) {
                    v20 = 0.0f;
                    v26 = 0.0f;
                    v24 = 0.0f;
                } else {
                    kind = 1;
                    v28 *= 0.5f;
                    v26 *= 0.75f;
                    v20 *= 0.75f;
                    v24 *= 0.75f;
                    pitch *= 1.5f;
                    fA = 1;
                }
        } else if (mode == 9) {
                v28 *= 1.8f;
                v26 *= 0.3f;
                v20 *= 0.6f;
                v24 *= 0.7f;
        } else {
            fA = 1;
            fB = 1;
        }
        if (fA != 0 && p1 != 0) {
            d.x = p2->pos.x - p1->pos.x;
            d.y = p2->pos.y - p1->pos.y;
            d.z = p2->pos.z - p1->pos.z;
            func_800567DC(&d.x, &d.y, &d.z);
            a.x = p1->f30.x;
            a.y = p1->f30.y;
            a.z = p1->f30.z;
            b.x = p1->f24.x;
            b.y = p1->f24.y;
            b.z = p1->f24.z;
            func_80057B74(&a, &b, &c);
            func_800567DC(&c.x, &c.y, &c.z);
            t = (d.x * c.x + d.y * c.y + d.z * c.z) * 64.0f;
            pan = CLAMP(t + 64.0f, 0.0f, 127.0f);
        }
        if (fB != 0 && p1 != 0) {
            f32 t_b;
            f32 s_b;
            d.x = p2->pos.x - p1->pos.x;
            d.y = p2->pos.y - p1->pos.y;
            d.z = p2->pos.z - p1->pos.z;
            func_800567DC(&d.x, &d.y, &d.z);
            e.x = p2->pos.x - p2->f40.x;
            e.y = p2->pos.y - p2->f40.y;
            e.z = p2->pos.z - p2->f40.z;
            t_b = (d.x * e.x + d.y * e.y + d.z * e.z) * 0.0078125f;
            s_b = CLAMP(1.0f - t_b, 0.5f, 1.5f);
            pitch = CLAMP(pitch * s_b, 0.1f, 2.0f);
        }
    } else if (mode == 90) {
        pitch = 0.1f;
    }
    if (func_8006216C(D_800E1F30) != 0) {
        f32 t_b;
        t_b = D_800E1F78 * (255.0f - D_800E1F7C) * (1.0f / 255.0f);
        v28 *= t_b;
        v26 *= t_b;
        v20 *= t_b;
        v24 *= t_b;
        func_800A109C(t_b);
    }
    func_8005F5B0(kind, v28, v26, v20, v24, pitch, pan);
    if (p4 != 0) {
        d.x = p4->pos.x - p1->pos.x;
        d.y = p4->pos.y - p1->pos.y;
        d.z = p4->pos.z - p1->pos.z;
        func_800567DC(&d.x, &d.y, &d.z);
        a.x = p1->f30.x;
        a.y = p1->f30.y;
        a.z = p1->f30.z;
        b.x = p1->f24.x;
        b.y = p1->f24.y;
        b.z = p1->f24.z;
        func_80057B74(&a, &b, &c);
        func_800567DC(&c.x, &c.y, &c.z);
        t = (d.x * c.x + d.y * c.y + d.z * c.z) * 64.0f;
        pitch = 1.0f;
        pan = CLAMP(t + 64.0f, 0.0f, 127.0f);
        e.x = p4->pos.x - p4->f40.x;
        e.y = p4->pos.y - p4->f40.y;
        e.z = p4->pos.z - p4->f40.z;
        {
            q_183 = (d.x * e.x + d.y * e.y + d.z * e.z) * 0.0078125f;
            s = CLAMP(1.0f - q_183, 0.5f, 1.5f);
        }
        pitch = CLAMP(pitch * s, 0.1f, 2.0f);
        if (func_8006216C(D_800E1F30) != 0) {
            vol = D_800E46C8 * D_800E1F78 * (255.0f - D_800E1F7C) * (1.0f / 255.0f);
        } else {
            vol = 1.0f;
        }
        {
            f32 g = p4->f14 * 60000.0f;
            n = vol * g;
        }
        if (D_800E46EC != 0) {
            func_8005CD90(D_800E46EC, pitch, n, pan, 0);
        } else {
            D_800E46EC = func_8005CCE0(75, pitch, n, pan, 0);
        }
    } else if (D_800E46EC != 0) {
        func_8005CE14(D_800E46EC);
        D_800E46EC = 0;
    }
    if (mode == 90) {
        n = 0;
        if (st->f4 >= 60) {
            if (st->f4 < 90) {
                n = ((st->f4 - 60) << 16) / 30;
            } else {
                n = 0x10000;
            }
        }
        n = n * D_800E46C8 * D_800E1F78 * (255.0f - D_800E1F7C) * (1.0f / 255.0f);
        if (D_800E46F0 != 0) {
            func_8005CD90(D_800E46F0, 1.0f, n, 64, 0);
        } else {
            D_800E46F0 = func_8005CCE0(102, 1.0f, n, 64, 0);
        }
    } else if (D_800E46F0 != 0) {
        func_8005CE14(D_800E46F0);
        D_800E46F0 = 0;
    }
    if (mode == 0) {
        n = D_800E1F78 * 50000.0f * D_800E46C8 * (255.0f - D_800E1F7C) * (1.0f / 255.0f);
        if (D_800E46F4 != 0) {
            func_8005CD90(D_800E46F4, 1.0f, n, 64, 0);
        } else {
            D_800E46F4 = func_8005CCE0(99, 1.0f, n, 64, 0);
        }
        n = D_800E1F78 * 60000.0f * D_800E46C8 * (255.0f - D_800E1F7C) * (1.0f / 255.0f);
        if (D_800E46F8 != 0) {
            func_8005CD90(D_800E46F8, 1.0f, n, 64, 0);
        } else {
            D_800E46F8 = func_8005CCE0(105, 1.0f, n, 64, 0);
        }
    } else {
        if (D_800E46F4 != 0) {
            func_8005CE14(D_800E46F4);
            D_800E46F4 = 0;
        }
        if (D_800E46F8 != 0) {
            func_8005CE14(D_800E46F8);
            D_800E46F8 = 0;
        }
    }
}
