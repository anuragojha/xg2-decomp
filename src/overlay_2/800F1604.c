typedef struct { s32 x, y, z; s16 nx, ny, nz; u16 f12; u16 f14; s16 flags; u16 next; u8 pad1A[0x1E]; } TN;
typedef struct { u8 pad[56]; TN *P32 n; } S2;
typedef struct { u8 pad[8]; S2 *P32 s; } S1;
typedef struct { s16 f0, idx, n[2]; Vec3f a[2], b[2], c[2], d[2]; f32 len[2], t[2], f78, f7C; s32 f80; } TP;
extern S1 *P32 D_8017CCB8;
extern s32 D_80091FD0;
s32 func_800F02A4(TN *, s32);
s32 func_800F01E8(TN *, s32);
s32 func_800F035C(Vec3f *, TN *, TN *, TN *);
void func_800F0600(TP *, Vec3f *, TN *, TN *, TN *, s32, s32);
void func_800F13E4(TN *, TP *, Vec3f *);

s32 func_800F1604(TP * P32 t, Vec3f * P32 p, Vec3f * P32 out) {
    s32 old[2];
    f32 pos[2][2];
    TN *nodes;
    s32 i, a, b, s, k;
    s32 ret;
    s32 flag;

    b = 0;
    ret = 0;
    flag = 1;
    nodes = D_8017CCB8->s->n;
    if (nodes == 0) {
        out->x = 0.0f;
        out->y = -0.3f;
        out->z = 0.0f;
        t->n[0] = -1;
        t->n[1] = -1;
        t->c[0].x = 0.0f;
        t->c[0].y = 0.0f;
        t->c[0].z = 1.0f;
        t->c[0].x = 0.0f;
        t->c[0].y = 0.0f;
        t->c[0].z = -1.0f;
        t->b[0].x = 0.0f;
        t->b[0].y = -0.3f;
        t->b[0].z = 0.0f;
        t->d[0].x = 1.0f;
        t->d[0].y = 0.0f;
        t->d[0].z = 0.0f;
        t->len[0] = 0.0f;
        t->t[0] = 0.0f;
        t->idx = 0;
        t->f80 = 0;
        return b;
    }
    k = t->idx;
    i = t->n[k];
    old[0] = t->n[0];
    old[1] = t->n[1];
    do {
        if (nodes[i].next != i && t->n[k ^ 1] == -1 && (nodes[nodes[i].next].flags & (D_80091FD0 << 2))) {
            t->n[k ^ 1] = nodes[i].next;
        }
        a = func_800F02A4(nodes, i);
        if (a == -1) {
            i = -1;
            break;
        }
        b = func_800F02A4(nodes, a);
        if (b == -1) {
            i = -1;
            break;
        }
        s = func_800F035C(p, &nodes[i], &nodes[a], &nodes[b]);
        if (nodes[i].flags & 1) {
            t->f0 = i;
        }
        if (nodes[i].flags & 2) {
            t->f0 = -1;
        }
        if (s < 0) {
            if (nodes[i].f12 == 0) {
                t->f80 -= 0x10000;
            }
            i = func_800F01E8(nodes, i);
        }
        if (s > 0) {
            i = a;
            if (nodes[a].f12 == 0) {
                t->f80 += 0x10000;
            }
        }
    } while (i != -1 && s != 0);
    if (nodes[i].next & 0x8000) {
        i = -1;
    }
    if (i != -1) {
        func_800F0600(t, p, &nodes[i], &nodes[a], &nodes[b], k, flag);
        pos[k][0] = t->f7C;
        pos[k][1] = t->f78;
        flag = 0;
    }
    t->n[k] = i;
    i = t->n[k ^ 1];
    if (i != -1) {
        do {
            a = func_800F02A4(nodes, i);
            if (a == -1) {
                i = -1;
                break;
            }
            b = func_800F02A4(nodes, a);
            if (b == -1) {
                i = -1;
                break;
            }
            s = func_800F035C(p, &nodes[i], &nodes[a], &nodes[b]);
            if (s < 0) {
                if (nodes[i].f12 == 0) {
                    ret = -1;
                    t->f80 -= 0x10000;
                }
                i = func_800F01E8(nodes, i);
            }
            if (s > 0) {
                i = a;
                if (nodes[a].f12 == 0) {
                    ret = 1;
                    t->f80 += 0x10000;
                }
            }
        } while (i != -1 && s != 0);
        if (nodes[i].next & 0x8000) {
            i = -1;
        }
        if (i != -1) {
            func_800F0600(t, p, &nodes[i], &nodes[a], &nodes[b], k ^ 1, flag);
            pos[k ^ 1][0] = t->f7C;
            pos[k ^ 1][1] = t->f78;
        }
    }
    t->n[k ^ 1] = i;
    func_800F13E4(nodes, t, p);
    t->f7C = pos[t->idx][0];
    t->f78 = pos[t->idx][1];
    *out = t->b[t->idx];
    return ret;
}
