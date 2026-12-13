typedef struct N {
    u8 pad0[0xC];
    Vec3f p;
    u8 pad18[0x1E - 0x18];
    s16 f1E;
    u8 pad20[4];
    u8 *P32 f24;
    s32 f28;
    s32 f2C;
    struct N *P32 next;
    u8 pad34[0x3C - 0x34];
    f32 f3C;
    s32 f40;
    u8 pad44[4];
    s16 f48;
    s16 f4A;
    s16 *P32 f4C;
    s16 f50;
    s16 f52;
    u8 pad54[2];
    s16 f56;
    s16 f58;
    s16 f5A;
    s16 h5C[8];
    u8 pad6C[3];
    u8 f6F;
    u8 f70;
    u8 f71;
    u8 f72;
} N;
typedef struct {
    Vec3f p;
    u8 padC[0xF4 - 0xC];
    Vec3f fF4;
    u8 pad100[0x2D0 - 0x100];
    s32 f2D0;
    u8 pad2D4[0x398 - 0x2D4];
    Vec3f f398;
    u8 pad3A4[0x4F4 - 0x3A4];
    s32 f4F4;
    f32 f4F8[4];
    N *P32 f508[4];
    u8 pad518[0x558 - 0x518];
    s32 f558;
    u8 pad55C[4];
    s32 f560;
    u8 pad564[0x668 - 0x564];
} P;
typedef struct { s16 a; s16 b; } T4;
typedef struct {
    u8 pad[36];
    N *P32 head;
    s32 count;
    s32 f2C;
    s32 a48[48];
    s32 a240[16];
} M;
extern s32 D_8017C958;
extern s32 D_8017CC58;
extern s32 D_8017CA40;
extern s32 D_8017C950;
extern s32 D_80091968;
extern s16 *P32 D_8014D138[];
extern T4 D_8014D5B8[];
extern s32 D_801747D0[];
extern P D_80170880[];
extern s32 D_801605B8, D_801605C0, D_801605C4;
extern volatile s32 D_801605D0, D_801605D4, D_801605C8;
void func_800576FC(f32 *m, f32 *v, f32 *o);
void func_8005E004(u8 *a0, s32 a1);
void func_80097954(N *);
void func_800ED1C0(N *);
s32 func_800ED2CC(Vec3f *o, Vec3f *c, Vec3f *d, f32 r);
void func_801114B0(P *, s32);
f32 sqrtf(f32);

void func_800EC8A4(M * P32 m) {
    Vec3f pos;
    Vec3f dir;
    Vec3f prev;
    Vec3f vel;
    N *n;
    P *p;
    s32 i;
    s32 j;
    s32 q;
    s32 w;
    s32 k;
    s32 best;
    s32 t;
    s32 skip;
    s32 dt;
    f32 d;
    f32 r;
    f32 mx;
    f32 dx, dy, dz;
    Vec3f *f;
    s16 *tbl;
    s32 t0, t3, e, a, b, c, v, bb;
    s32 *pa, *pb, *pc;

    n = m->head;
    for (i = 0; i < m->count; i++) {
        switch (n->f48) {
        case 0:
            if (D_8017C958 != 0) {
                t0 = n->f40 - D_8017CC58;
                n->f40 = t0;
                if (t0 <= 0) {
                    n->f48 = 1;
                    n->f4A = 0;
                    n->f3C = 0.0f;
                    n->f40 = t0 + n->f56;
                }
            } else if (D_8017CA40 >= n->f52) {
                n->f48 = 1;
            }
            break;
        case 1:
            if (n->f4A > 0) {
                n->f4A -= (u16)D_8017CC58;
            } else {
                n->f48 = 2;
                n->f4A = 100;
                n->f50 = 255;
                n->f6F++;
                e = n->f4C[n->f6F];
                if (e == -1) {
                    n->f6F = 0;
                } else if (e == -2) {
                    n->f48 = 6;
                    func_800ED1C0(n);
                } else if (e == -3) {
                    n->f6F++;
                    tbl = D_8014D138[n->f4C[n->f6F]];
                    n->f6F = 0;
                    n->f4C = tbl;
                }
                if (n->f4C[n->f6F + 1] == -2) {
                    n->f70 = 0;
                    n->f71 = 255;
                    n->f72 = 255;
                }
#ifdef TARGET_PC
                /* at the list's end marker (-2) the original reads the entry before D_8014D5B8 (8014D5B0): a
                   pointer (to 8014D4FC), whose upper half is the index there (-32748: the word at 80154820). The
                   PC pointer's half changed with every build, so the junk stored here did too (the replay tests
                   saw it). Read what the N64 reads. (The node is finished then, state 6: nothing uses f28.) */
                if (n->f4C[n->f6F] < 0) {
                    unsigned int xg2_pc_to_n64(const void *p);
                    void *xg2_n64_to_pc(unsigned int a);
                    const u32 w = xg2_pc_to_n64(*(void *P32 *)&D_8014D5B8[n->f4C[n->f6F]]);
                    const void *src = xg2_n64_to_pc(0x801747D0u + (s16)(w >> 16) * 4);
                    n->f28 = src != 0 ? *(const s32 *)src : 0;
                } else
#endif
                n->f28 = D_801747D0[D_8014D5B8[n->f4C[n->f6F]].a];
                n->f2C = n->f28 + 32;
            }
            break;
        case 2:
            if (D_8017C958 != 0 && n->f5A != 0) {
                n->f3C += D_8017CC58 * (1.0f / 30.0f);
                if (1.0f <= n->f3C) {
                    n->f3C = 1.0f;
                }
            }
            n->f50 -= D_8017CC58 * 8;
            if (n->f50 < 0) {
                n->f48 = 3;
                n->f50 = 0;
                n->f4A = 120;
                n->f3C = 1.0f;
            }
            break;
        case 3:
            for (q = 0; q < D_80091968; q++) {
                if (n->h5C[q] != 0) {
                    n->h5C[q] -= (u16)D_8017CC58;
                    if (n->h5C[q] <= 0) {
                        n->h5C[q] = 0;
                    }
                }
            }
            if (D_8017C958 != 0 && n->f5A != 0) {
                t3 = n->f40 - D_8017CC58;
                n->f40 = t3;
                if (t3 <= 0) {
                    n->f50 = 255;
                    n->f48 = 5;
                    n->f40 = t3 + n->f58;
                }
            }
            break;
        case 4:
            n->f50 = 255;
            n->f4A = 10;
            n->f48 = 1;
            break;
        case 5:
            n->f3C -= D_8017CC58 * (1.0f / 30.0f);
            if (n->f3C <= 0.0f) {
                n->f3C = 0.0f;
                n->f48 = 0;
            }
            break;
        case 6:
            break;
        }
        n->f1E = 0;
        if (n->f48 != 0 && n->f48 != 6) {
            func_80097954(n);
        }
        n = n->next;
    }
    dt = D_8017CC58;
    a = D_801605D0 + dt * 2;
    bb = D_801605B8 + dt * 200;
    D_801605B8 = bb;
    D_801605D0 = a;
    D_801605D0 = a & 0x3FFF;
    c = D_801605C8 + (dt << 8);
    b = D_801605D4 + dt * 4;
    D_801605D4 = b;
    D_801605C8 = c;
    D_801605D4 = b & 0x3FFF;
    D_801605C8 = c & 0xFFFF;
    v = D_801605C4 + D_801605C0 * dt;
    D_801605C4 = v;
    if (v > 0x1000) {
        D_801605C4 = 0x1000;
        D_801605C0 = -D_801605C0;
    }
    if (D_801605C4 < 0) {
        D_801605C4 = 0;
        D_801605C0 = -D_801605C0;
    }
    if (m->f2C != 0) {
        n = m->head;
        for (i = 0; i < m->count; i++) {
            if (m->a48[i] != 0) {
                k = 0;
                p = 0;
                while (m->a240[i] != 0) {
                    if (m->a240[i] & 1) {
                        p = &D_80170880[k];
                        k++;
                        m->a240[i] >>= 1;
                        break;
                    }
                    k++;
                    m->a240[i] >>= 1;
                }
                if (n->f24 != 0) {
                    func_800576FC(n->f24 + 0xA0, &n->p, &pos);
                } else {
                    pos = n->p;
                }
                r = 200.0f;
                if (D_8017C958 != 0) {
                    r = 300.0f;
                }
                while (p != 0) {
                    dx = p->p.x - pos.x;
                    dy = p->p.y - pos.y;
                    dz = p->p.z - pos.z;
                    d = sqrtf(dx * dx + dy * dy + dz * dz);
                    if (d < 4000.0f) {
                        dir.x = dx;
                        dir.y = dy;
                        dir.z = dz;
                        f = &p->fF4;
                        if (dir.x * f->x + dir.y * f->y + dir.z * f->z < 0.0f) {
                            if (p->f4F4 < 4) {
                                p->f4F8[p->f4F4] = d;
                                p->f508[p->f4F4] = n;
                                p->f4F4++;
                            } else {
                                best = -1;
                                mx = d;
                                for (w = 0; w < 4; w++) {
                                    if (mx < p->f4F8[w]) {
                                        mx = p->f4F8[w];
                                        best = w;
                                    }
                                }
                                if (best != -1) {
                                    p->f4F8[best] = d;
                                    p->f508[best] = n;
                                }
                            }
                        }
                    }
                    if (d < 1024.0f) {
                        vel.x = p->f398.x * D_8017CC58;
                        vel.y = p->f398.y * D_8017CC58;
                        vel.z = p->f398.z * D_8017CC58;
                        prev.x = p->p.x - vel.x;
                        prev.y = p->p.y - vel.y;
                        prev.z = p->p.z - vel.z;
                        if (func_800ED2CC(&pos, &prev, &vel, r) != 0) {
                            t = n->f4C[n->f6F];
                            skip = 0;
                            if (t == 28) {
                                if (p->f558 != 0) {
                                    skip = 1;
                                } else {
                                    func_801114B0(p, 28);
                                    if (p->f560 < D_8017C950) {
                                        func_8005E004(p, 8);
                                    }
                                    p->f2D0 |= 0x10;
                                }
                            } else {
                                func_801114B0(p, t);
                                if (p->f560 < D_8017C950) {
                                    func_8005E004(p, 8);
                                }
                                p->f2D0 |= 0x10;
                            }
                            if (skip == 0) {
                                n->h5C[p->f560] = 60;
                                if (D_8017C958 != 0 && n->f5A != 0) {
                                    n->f48 = 5;
                                    n->f50 = 255;
                                    n->f40 += n->f58;
                                } else {
                                    n->f48 = 4;
                                }
                            }
                            break;
                        }
                    }
                    p = 0;
                    while (m->a240[i] != 0) {
                        if (m->a240[i] & 1) {
                            p = &D_80170880[k];
                            m->a240[i] >>= 1;
                            k++;
                            break;
                        }
                        k++;
                        m->a240[i] >>= 1;
                    }
                }
                m->a48[i] = 0;
                m->a240[i] = 0;
            }
            n = n->next;
        }
    }
}
