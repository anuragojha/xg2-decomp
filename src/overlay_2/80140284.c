typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 f0, f4, f8, f12, f16, f20; s32 f24, f28, f32, f36; u8 pad[4]; s32 f44; u8 pad2[4]; s32 f52; } CR;
typedef struct { s16 f0, idx, i4, i6; V3 a[2]; 
#ifdef TARGET_PC /* the track-progress word (lap << 16 | progress) is an s32: on PC its low half comes first */
u8 pad20[0x80 - 0x20]; u16 h82; u16 h80;
#else
u8 pad20[0x82 - 0x20]; u16 h82;
#endif
 u8 pad84[4]; } TP;
typedef struct EL { V3 p; u8 padC[0x620 - 0xC]; V3 a, b, n; s32 f644; u8 pad648[0x654 - 0x648]; struct EL *P32 next; u8 pad658[0x10]; } EL;
typedef struct { u8 pad0[0x108]; MT m[3]; V3 vel, dirA, dirB, acc, p1, p2, q1, q2, r1, r2, o1, o2; u8 *P32 f258; f32 f25C, f260, f264, f268; s32 h26C, h270; s32 f274; u16 trk[3]; s16 state; s16 timer; s16 h282, h284; s16 t; u8 pad288[0x298 - 0x288]; V3 pos; u8 pad2A4[0x2B0 - 0x2A4]; void *P32 fn; u8 pad2B4[8]; s32 f2BC; } OB;
extern s32 D_8017CC58, D_80091968, D_80168EAC;
extern EL D_80170880[];
void func_800FFC78();
void func_800FDA98(V3 *, V3 *, s32, CR *);
void func_800F1604(TP *, V3 *, V3 *);
f32 func_80058A00(f32, f32, f32);
void func_8005DED4(f32, f32, f32, f32, f32, f32, s32, s32);
EL *P32 func_800F7FA8(s32);
EL *P32 func_800F7FC8(s32);
void func_800FFAFC(OB *);
void func_80056A90(MT *, f32, f32, f32);
void func_800576FC(MT *, V3 *, V3 *);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056E5C(MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80056ADC(MT *, MT *, f32, f32, f32);
void func_8005CE14(s32);
void func_80061A9C(void *, s32, s32);
void func_8005E1B4(V3 *, void *, s32, f32, s32, s32 *);
f32 sqrtf(f32);

void func_80140284(OB * P32 a0, s32 a1) {
    CR res;
    TP tp;
    V3 old;
    V3 d;
    MT s;
    MT r;
    MT tmp;
    V3 n;
    V3 u;
    s32 snd[3];
    OB *o;
    s32 flag;
    f32 len;
    f32 dot;
    EL *e;
    s32 k;
    s32 i;
    MT *m1;
    MT *m2;
    V3 *pa;
    V3 *pb;

    o = a0;
    flag = 0;

    switch (o->state) {
    case 0:
        old = o->pos;
        d.x = o->vel.x * D_8017CC58;
        d.y = o->vel.y * D_8017CC58;
        d.z = o->vel.z * D_8017CC58;
        o->pos.x += d.x;
        o->pos.y += d.y;
        o->pos.z += d.z;
        o->p1.x += d.x;
        o->p1.y += d.y;
        o->p1.z += d.z;
        o->p2.x += d.x;
        o->p2.y += d.y;
        o->p2.z += d.z;
        o->vel.x -= o->acc.x * D_8017CC58;
        o->vel.y -= o->acc.y * D_8017CC58;
        o->vel.z -= o->acc.z * D_8017CC58;
        func_800FDA98(&old, &o->pos, 1, &res);
        if (res.f52 != 0) {
            if (res.f24 == 15) {
                o->fn = func_800FFC78;
                goto end;
            }
            o->f258 = (u8 *)PC_ADDR(res.f52);
            o->state = 1;
        } else {
            tp.idx = o->trk[0];
            tp.i4 = o->trk[1];
            tp.i6 = o->trk[2];
            func_800F1604(&tp, &o->pos, &old);
            o->trk[0] = tp.idx;
            o->trk[1] = tp.i4;
            o->trk[2] = tp.i6;
            o->f274 = tp.h82;
            old.x = o->pos.x - tp.a[tp.idx].x;
            old.y = o->pos.y - tp.a[tp.idx].y;
            old.z = o->pos.z - tp.a[tp.idx].z;
            if (sqrtf(old.x * old.x + old.y * old.y + old.z * old.z) > 3072.0f) {
                o->fn = func_800FFC78;
            }
        }
        break;
    case 1:
        if (o->t < 4096.0f) {
            o->t += D_8017CC58 * 68.26667f;
            if (o->t >= 4096.0f) {
                o->t = 4096;
                o->state = 2;
                func_8005DED4(o->r1.x, o->r1.y, o->r1.z, 0.0f, 0.0f, 0.0f, 52, 0);
                func_8005DED4(o->r2.x, o->r2.y, o->r2.z, 0.0f, 0.0f, 0.0f, 52, 0);
            }
        }
        o->q1.x = func_80058A00(o->p1.x, o->r1.x, o->t);
        o->q1.y = func_80058A00(o->p1.y, o->r1.y, o->t);
        o->q1.z = func_80058A00(o->p1.z, o->r1.z, o->t);
        o->q2.x = func_80058A00(o->p2.x, o->r2.x, o->t);
        o->q2.y = func_80058A00(o->p2.y, o->r2.y, o->t);
        o->q2.z = func_80058A00(o->p2.z, o->r2.z, o->t);
        break;
    case 2:
        o->timer -= D_8017CC58;
        flag = 1;
        if (o->timer <= 0) {
            o->state = 3;
        }
        break;
    case 3:
        o->t -= 136.53334f;
        if (o->t <= 0.0f) {
            o->t = 0;
            o->fn = func_800FFC78;
            for (i = 0; i < D_80091968; i++) {
                D_80170880[i].f644 = 0;
            }
        }
        o->f25C = func_80058A00(3.0f, 0.1f, o->t);
        o->f260 = func_80058A00(o->f264, 0.1f, o->t);
        break;
    }
    if (o->state != 0 && o->t < 4096.0f) {
        o->f25C = func_80058A00(1.0f, 3.0f, o->t);
        o->f260 = func_80058A00(0.01f, o->f264, o->t);
    }
    o->h282 += 8;
    o->h284 += 12;
    if (flag != 0) {
        n.x = o->q1.x - o->q2.x;
        n.y = o->q1.y - o->q2.y;
        n.z = o->q1.z - o->q2.z;
        len = sqrtf(n.x * n.x + n.y * n.y + n.z * n.z);
        n.x /= len;
        n.y /= len;
        n.z /= len;
        k = 1;
        e = func_800F7FA8(o->f274);
        if (e == 0) {
            k = 0;
            e = func_800F7FC8(o->f274);
        }
        while (e != 0) {
            f32 lo;
            pb = &o->dirB; lo = 0.0f; pa = &o->dirA;
            d.x = e->p.x - o->q1.x;
            d.y = e->p.y - o->q1.y;
            d.z = e->p.z - o->q1.z;
            dot = d.x * pb->x + d.y * pb->y + d.z * pb->z;
            if (!(dot < lo) && !(o->f268 < dot)) {
                dot = d.x * pa->x + d.y * pa->y + d.z * pa->z;
                if (dot < len && -(len * 0.5f) <= dot) {
                    e->f644 = 1;
                    e->n = n;
                    e->a = o->q1;
                    e->b = o->q2;
                }
            }
            e = e->next;
            if (e == 0 && k != 0) {
                k--;
                e = func_800F7FC8(o->f274);
            }
        }
    }
    func_800FFAFC(a0);
    if (a0->f2BC != 0) {
        if (o->state == 0) {
            func_80056A90(&tmp, 0.0f, 0.0f, 0.0f);
            m1 = &tmp;
            m2 = &tmp;
        } else {
            m1 = (MT *)(o->f258 + 160);
            m2 = (MT *)(o->f258 + 224);
        }
        func_800576FC(m2, &o->dirA, &n);
        func_800576FC(m2, &o->acc, &u);
        func_80058294(&o->m[0], n.x, n.y, n.z, u.x, u.y, u.z);
        func_80056E5C(&s, o->f25C, o->f25C, o->f25C);
        func_80056EA8(&s, &o->m[0], &o->m[0]);
        func_800576FC(m1, &o->q1, &o->o1);
        func_800576FC(m1, &o->q2, &o->o2);
        if (o->state != 0) {
            func_80056E5C(&r, o->f260, 1.0f, o->f260);
            func_80056ADC(&r, &s, 22.698326f, 16.77815f, 0.015180588f);
            func_80056EA8(&s, &o->m[0], &o->m[1]);
            func_80056ADC(&r, &s, -22.533318f, 16.77815f, 0.015180588f);
            func_80056EA8(&s, &o->m[0], &o->m[2]);
        }
    }
end:
    if (D_80168EAC != 0 || a0->fn == func_800FFC78 || o->state == 0) {
        if (o->h26C != 0) {
            func_8005CE14(o->h26C);
            o->h26C = 0;
        }
        if (o->h270 != 0) {
            func_8005CE14(o->h270);
            o->h270 = 0;
        }
    } else {
        func_80061A9C(snd, 0, 12);
        {
            s32 q_211 = (o->t << 16) / 4096.0f;
            func_8005E1B4(&o->q1, snd, 73, 1.0f, q_211, &o->h26C);
            func_8005E1B4(&o->q2, snd, 73, 1.0f, q_211, &o->h270);
        }
    }
}
