/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct PL { f32 x, y, z; u8 pad0C[0xB0 - 0xC]; s32 fB0; u8 padB4[0x1FC - 0xB4]; f32 fwd[3]; u8 pad208[0x228 - 0x208]; } PL;
typedef struct O1 { u8 pad0[4]; void (*P32 fn)(PL *, struct O1 *, s32); struct O1 *P32 next; f32 x, y, z; u32 dl; u16 flags; s16 mask; f32 f20; } O1;
typedef struct O2 { u8 pad0[0x298]; f32 x, y, z; u32 dl; u16 flags; u8 pad2AA[2]; struct O2 *P32 next; u8 pad2B0[4]; void (*P32 fn)(PL *, struct O2 *, s32); u8 pad2B8[4]; s32 mask; } O2;
typedef struct { u32 dl; s32 d; } ENT;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118;
extern PL D_80090EA0[];
extern O1 *P32 D_8018D328;
extern O2 *P32 D_80164918;
void func_8010C1EC(PL *, s32);

#ifdef TARGET_PC
/* the N64 sorts at most 100 see-through objects here and never checks; high draw distances
   (Graphics > Draw distance) bring more into view, which overran the stack */
#define XG2_SORT_MAX 2048
/* the N64 stops drawing a view's objects once 470 of the frame's 500 matrix slots are used. Split screen and high
   draw distances reach that, and the objects late in the list (the bikes' light and boost trails) went missing.
   The PC buffer has 8192 slots (8004EC54); the same 30 are kept for what comes after */
#define XG2_MTX_MAX (8192 - 30)
#else
#define XG2_SORT_MAX 100
#define XG2_MTX_MAX 470
#endif

void func_800974CC(s32 idx, s32 arg1) {
    ENT list[XG2_SORT_MAX];
    f32 d[3];
    PL *p;
    f32 *fw;
    f32 r;
    s32 n;
    s32 cull;
    s32 i, j;
    O1 *o;
    O2 *q;

    s32 t;
    Gfx * g;
    p = &D_80090EA0[idx];
#ifdef TARGET_PC
    r = (f32)(p->fB0 + 500) * (f32)(p->fB0 + 500); /* s32 overflows past ~45000 (Draw distance: Max) */
#else
    r = (p->fB0 + 500) * (p->fB0 + 500);
#endif
    o = D_8018D328->next;
    n = 0;
    do {
    if (o != 0) {
        fw = p->fwd;
        do {
                if (o->flags & 4) {
                    o = o->next;
                    continue;
                }
                cull = 0;
                if (o->flags & 0x10) {
                    if (!((o->mask >> idx) & 1)) {
                        o = o->next;
                        continue;
                    }
                } else if (!(o->flags & 8)) {
                    d[0] = p->x - o->x;
                    d[1] = p->y - o->y;
                    d[2] = p->z - o->z;
                    if (r < d[0] * d[0] + d[1] * d[1] + d[2] * d[2]) {
                        cull = 1;
                    } else if (!(o->flags & 2)) {
                        if (o->f20 <= d[0] * p->fwd[0] + d[1] * fw[1] + d[2] * fw[2]) {
                            cull = 1;
                        }
                    }
                }
                if (!cull) {
                    PC_FN(o->fn)(p, o, arg1);
                    if (o->flags & 1) {
                        list[n].dl = o->dl;
                        list[n].d = (s32)(o->x - p->x) * (s32)(o->x - p->x) + (s32)(o->y - p->y) * (s32)(o->y - p->y) + (s32)(o->z - p->z) * (s32)(o->z - p->z);
                        n++;
                    }
                }
                o = o->next;
                if (D_8017C118 >= XG2_MTX_MAX) {
                    break;
                }
        } while (o != 0);
    }
    for (q = D_80164918; q != 0; q = q->next) {
        if (!(q->flags & 4) && ((q->mask >> idx) & 1)) {
            PC_FN(q->fn)(p, q, arg1);
            if (q->flags & 1) {
                list[n].dl = q->dl;
                list[n].d = (s32)(q->x - p->x) * (s32)(q->x - p->x) + (s32)(q->y - p->y) * (s32)(q->y - p->y) + (s32)(q->z - p->z) * (s32)(q->z - p->z);
                n++;
            }
        }
    }
    } while (0);
    if (D_8017C118 < XG2_MTX_MAX) {
        func_8010C1EC(p, arg1);
    }
    if (n != 0) {
        for (i = n - 1; i > 0; i--) {
            for (j = 0; j < i; j++) {
                if (list[j].d < list[j + 1].d) {
                    t = list[j + 1].d;
                    list[j + 1].d = list[j].d;
                    list[j].d = t;
                    t = list[j + 1].dl;
                    list[j + 1].dl = list[j].dl;
                    list[j].dl = t;
                }
            }
        }
        for (i = 0; i < n; i++) {
            g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = list[i].dl;
        }
    }
}
