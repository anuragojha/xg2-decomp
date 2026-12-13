typedef struct { s16 grp : 5; s16 rest : 11; } NB;
typedef struct ND {
    s32 x, y, z;
    s16 nx, ny, nz;
    s16 f12;
    u8 pad14[2];
    u16 f16;
    u16 next;
    u8 pad1A[0x2C - 0x1A];
    s16 f2C[3];
    s16 f32;
    void *P32 f34;
} ND;
typedef struct { u8 pad[0x5C]; s32 *P32 f5C; } HO;
typedef struct { u8 pad[0x34]; HO *P32 f34; } HIT;
typedef struct { u8 pad[0x16D8]; s32 f16D8; u8 pad16DC[4]; s32 f16E0; } GS;
typedef struct { u8 pad[8]; void *P32 f8; } TW;
extern GS D_80182EA8;
extern u8 D_8017CC80[];
extern s32 D_80091FCC, D_80091FD0, D_800B332C;
extern TW *P32 D_8017CCB8;
void func_80057B74(f32 *, f32 *, f32 *);
void func_80056788(f32 *, f32 *, f32 *);
void func_800FDD50(f32 *, f32 *, s32, HIT *);
void func_8004FC94();

void func_8004FCF8(ND * P32 nodes, s32 arg1, s32 start, s32 arg3) {
    f32 d[3];
    f32 tmp[3];
    f32 e[3];
    f32 a[3];
    f32 b[3];
    f32 df[3];
    HIT hit;
    f32 best;
    f32 dot;
    s32 i, j, done;
    u16 c;
    ND *n;
    ND *m;
    ND *p;

    done = 0;
    i = start;
    best = 20000.0f;
    D_8017CC80[(s32)(nodes[start].f16 << 16) >> 27] = 1;
    do {
        c = nodes[i].next;
        if (c != i && D_8017CC80[(s32)(nodes[c].f16 << 16) >> 27] == 0 && nodes[c - 1].next == 0x8000) {
            func_8004FCF8(nodes, arg1, c, arg3);
        }
        n = (ND *)PC_ADDR((i * 56 + (s32)nodes));
        n->f12 = n->f2C[D_80182EA8.f16E0 % 3];
        if (D_80091FCC != 0) {
            n->x = -n->x;
            n->nx = -n->nx;
        }
        if (D_800B332C == 0) {
            if ((s16)n->f16 & (D_80091FD0 << 2)) {
                e[0] = n[1].x - n->x;
                e[1] = n[1].y - n->y;
                e[2] = n[1].z - n->z;
                d[0] = n->nx;
                d[1] = n->ny;
                d[2] = n->nz;
                func_80057B74(e, d, tmp);
                func_80057B74(e, tmp, d);
                func_80056788(&d[0], &d[1], &d[2]);
                a[0] = n->x;
                a[1] = n->y;
                a[2] = n->z;
                do {
                    b[0] = a[0] + d[0] * 500.0f;
                    b[1] = a[1] + d[1] * 500.0f;
                    b[2] = a[2] + d[2] * 500.0f;
                    func_800FDD50(a, b, 20, &hit);
                    df[0] = b[0] - a[0];
                    df[1] = b[1] - a[1];
                    df[2] = b[2] - a[2];
                    dot = d[0] * df[0] + d[1] * df[1] + d[2] * df[2];
                    if (dot <= 0.0f) {
                        a[0] += d[0] * 4.0f;
                        a[1] += d[1] * 4.0f;
                        a[2] += d[2] * 4.0f;
                    }
                } while (dot <= 0.0f);
                if (dot < best) {
                    best = dot;
                }
                nodes[i].f32 = dot + 18.0f;
                a[0] -= d[0] * 50.0f;
                a[1] -= d[1] * 50.0f;
                a[2] -= d[2] * 50.0f;
                func_800FDD50(b, a, 20, &hit);
                if (hit.f34 != D_8017CCB8->f8) {
                    nodes[i].f34 = hit.f34;
                } else {
                    nodes[i].f34 = 0;
                }
                if (done == 0 && (u32)(D_80182EA8.f16D8 - 1) < 2 && hit.f34 != 0 && *hit.f34->f5C == 99) {
                    j = i;
                    p = (ND *)PC_ADDR((i * 56 + (s32)nodes));
                    while (p[-1].next != 0x8000) {
                        p--;
                        j--;
                    }
                    while (nodes[j].next != 0x8000) {
                        nodes[j].f32 = 518;
                        nodes[j].f34 = 0;
                        nodes[j].f16 = (s16)nodes[j].f16 & ~0x1C;
                        j++;
                    }
                    done = 1;
                    func_8004FC94();
                }
            } else {
                n->f32 = 518;
                n->f34 = 0;
            }
        }
        i++;
        c = nodes[i].next;
        if (c == 0x8000) {
            break;
        }
        if (c & 0x8000) {
            i = c & 0x7FFF;
        }
    } while (i != start);
}
