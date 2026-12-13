typedef struct { u16 f0; u8 f2, f3; u16 f4, f6; u8 pad8[4]; } CT;
typedef struct { s16 x, y, z; } V6;
typedef struct { u32 base; s32 ox, oy, oz; } CG;
typedef struct {
    Vec3f *P32 from;
    Vec3f *P32 to;
    u8 pad8[8];
    Vec3f *P32 out;
    u8 pad14[28];
    CT *P32 tris;
    CG *P32 grps;
    Vec3f *P32 nrm;
    u8 pad3C[4];
    f32 *P32 mtx;
    u16 *P32 nodes;
    u16 *P32 leaves;
    CT *P32 *P32 cur;
    CT *P32 *P32 end;
} CS;
extern CG *P32 D_80163B1C;
extern s32 D_80091FD0;
void func_800576FC(f32 *, Vec3f *, Vec3f *);

#define VTX(b, i, hi) ((V6 *)((hi) ? (b) + (i) * 6 : (b) + (i) * 16))

s32 func_800FD140(CS * P32 s, u16 * P32 n) {
    f32 hit[3];
    Vec3f push;
    CT *t;
    CG *g, *g2;
    Vec3f *nm;
    V6 *v0, *v1, *v2;
    f32 *h;
    u32 base, hi, b;
    s32 fl, ret, count, leaf, k, vis, in;
    f32 x0, y0, z0, d1, d2, r;
    f32 u0, u1, u2, w0, w1, w2;

    ret = 0;
    if (n[0] > 0xFDFF) {
        count = n[0] - 0xFE00;
        if (count == 0) {
            return ret;
        }
        leaf = 1;
        n = (u16 *)((u8 *)s->leaves + (n[2] << leaf));
    } else {
        count = 1;
        leaf = 0;
        n = (u16 *)((u8 *)s->nodes + (n[0] << count));
    }
    for (;;) {
        t = &s->tris[*n];
        k = t->f4;
        vis = k & 0x8000;
        if (leaf != 0 && vis) {
            goto next;
        }
        k &= 0x7FFF;
        base = s->grps[k].base;
        hi = base & 0x80000000;
        base |= 0x80000000;
        b = base;
        if (hi) {
            v0 = (V6 *)(base + (t->f0 & 0x1F) * 6);
        } else {
            v0 = (V6 *)(base + (t->f0 & 0x1F) * 16);
        }
        nm = &s->nrm[t->f6];
        g = (CG *)(k * 16 + (u32)s->grps);
        x0 = v0->x + g->ox;
        y0 = v0->y + g->oy;
        z0 = v0->z + g->oz;
        d1 = (s->from->x - x0) * nm->x + (s->from->y - y0) * nm->y + (s->from->z - z0) * nm->z;
        d2 = (s->to->x - x0) * nm->x + (s->to->y - y0) * nm->y + (s->to->z - z0) * nm->z;
        if (!(D_80091FD0 & t->f2)) {
            goto next;
        }
        if (vis) {
            goto next;
        }
        if (s->cur != s->end) {
            t->f4 |= 0x8000;
            *s->cur = t;
            s->cur++;
        }
        if (!(d1 * d2 < 0.0f)) {
            goto next;
        }
        if (hi) {
            v1 = (V6 *)(b + ((t->f0 & 0x3E0) >> 5) * 6);
            v2 = (V6 *)(b + ((t->f0 & 0x7C00) >> 10) * 6);
        } else {
            v1 = (V6 *)(base + ((t->f0 & 0x3E0) >> 1));
            v2 = (V6 *)(base + ((t->f0 & 0x7C00) >> 6));
        }
        r = d1 / (d1 - d2);
        hit[0] = s->from->x - (s->from->x - s->to->x) * r;
        hit[1] = s->from->y - (s->from->y - s->to->y) * r;
        hit[2] = s->from->z - (s->from->z - s->to->z) * r;
        h = hit;
        g2 = (CG *)(k * 16 + (u32)D_80163B1C);
        fl = t->f3;
        if (fl & 0x80) {
            u0 = (v0->y + g2->oy) - hit[1];
            u1 = (v1->y + g2->oy) - hit[1];
            u2 = (v2->y + g2->oy) - hit[1];
        } else {
            u0 = (v0->x + g2->ox) - hit[0];
            u1 = (v1->x + g2->ox) - hit[0];
            u2 = (v2->x + g2->ox) - hit[0];
        }
        if (fl & 0x40) {
            w0 = (v0->y + g2->oy) - h[1];
            w1 = (v1->y + g2->oy) - h[1];
            w2 = (v2->y + g2->oy) - h[1];
        } else {
            w0 = (v0->z + g2->oz) - h[2];
            w1 = (v1->z + g2->oz) - h[2];
            w2 = (v2->z + g2->oz) - h[2];
        }
        if (!(fl & 0x20)) {
            if (u0 * (w1 - w0) < (u1 - u0) * w0) {
                in = 0;
            } else if (u1 * (w2 - w1) < (u2 - u1) * w1) {
                in = 0;
            } else if (u2 * (w0 - w2) < (u0 - u2) * w2) {
                in = 0;
            } else {
                in = 1;
            }
        } else {
            in = 0;
            if (!(u0 * (w1 - w0) > (u1 - u0) * w0 || u1 * (w2 - w1) > (u2 - u1) * w1 || u2 * (w0 - w2) > (u0 - u2) * w2)) {
                in = 1;
            }
        }
        if (in == 0) {
            goto next;
        }
        switch (t->f3 & 0x1F) {
        case 0:
        case 1:
        case 14:
            func_800576FC(s->mtx, nm, &push);
            s->out->x += push.x;
            s->out->y += push.y;
            s->out->z += push.z;
            ret = 1;
            break;
        }
    next:
        if (--count == 0) {
            break;
        }
        n++;
    }
    if (leaf == 0) {
        if (0.0f < d2 || 0.0f < d1) {
            ret |= func_800FD140(s, n + 1);
        }
        if (d2 < 0.0f || d1 < 0.0f) {
            ret |= func_800FD140(s, n + 2);
        }
    }
    return ret;
}
