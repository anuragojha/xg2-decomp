typedef struct { s32 x, y, z; s16 nx, ny, nz; u16 f12; u16 f14; s16 flags; u16 next; u8 pad1A[0x1E]; } TN;
typedef struct { u8 pad[56]; TN *P32 n; } S2;
typedef struct { u8 pad[8]; S2 *P32 s; } S1;
typedef struct { s16 f0, idx, n[2]; Vec3f a[2], b[2], c[2], d[2]; f32 len[2], t[2], f78, f7C; s32 f80; u8 pad84[4]; } TP;
typedef struct { u8 pad[0x38]; f32 f38; } OB;
typedef struct { u8 pad[0x530]; s32 f530; s32 f534; } TR;
typedef struct { u8 pad[4]; s32 f4; s32 f8; } AI;
typedef struct { u16 btn; s8 x; s8 y; } CT;
typedef struct {
    Vec3f f0;
    u8 padC[4];
    Vec3f pos;
    Vec3f f1C;
    u8 pad28[0xB8 - 0x28];
    Vec3f fB8;
    u8 padC4[0xF4 - 0xC4];
    Vec3f fF4;
    Vec3f f100;
    u8 pad10C[0x130 - 0x10C];
    s32 f130;
    u8 pad134[0x168 - 0x134];
    s32 f168;
    u8 pad16C[0x2DC - 0x16C];
    f32 f2DC;
    s32 f2E0;
    u8 pad2E4[0x318 - 0x2E4];
    f32 f318;
    u8 pad31C[0x324 - 0x31C];
    u32 f324;
    u8 pad328[0x334 - 0x328];
    Vec3f f334;
    u8 pad340[0x390 - 0x340];
    TR *P32 f390;
    u8 pad394[0x398 - 0x394];
    Vec3f vel;
    u8 pad3A4[0x3B0 - 0x3A4];
    TP trk;
    u8 pad438[0x440 - 0x438];
    s32 f440, f444, f448;
    u8 pad44C[0x4F4 - 0x44C];
    s32 f4F4;
    f32 f4F8[4];
    OB *P32 f508[4];
    u8 pad518[0x548 - 0x518];
    f32 f548;
    u8 pad54C[0x550 - 0x54C];
    s32 f550;
    u8 pad554[0x558 - 0x554];
    s32 f558;
    s32 f55C;
    u8 pad560[0x584 - 0x560];
    s32 f584;
    u8 pad588[0x5A8 - 0x588];
    s32 f5A8;
    u8 pad5AC[0x5C0 - 0x5AC];
    s32 f5C0, f5C4;
    u8 pad5C8[0x61C - 0x5C8];
    s32 f61C;
    u8 pad620[0x65C - 0x620];
    s32 f65C;
    u8 pad660[0x668 - 0x660];
} PR;
extern S1 *P32 D_8017CCB8;
extern PR D_80170880[];
extern s32 D_80173CC8[];
extern s32 D_80092B88, D_80091968, D_80173C28, D_80091E74, D_8017CC58, D_80173BC8;
extern s16 D_8016B66E;
extern AI *P32 D_80174550;
float sqrtf(float);
#define DOT(a, b) ((a)->x * (b)->x + (a)->y * (b)->y + (a)->z * (b)->z)
#ifdef TARGET_PC
#define DOT2(a, b) DOT(a, (b))  /* no GCC statement expressions in MSVC; b has no side effects */
#else
#define DOT2(a, b) ({ Vec3f *vp_ = (b); DOT(a, vp_); })
#endif
void func_80056788(f32 *x, f32 *y, f32 *z);
void func_800567DC(f32 *x, f32 *y, f32 *z);
void func_80057B74(f32 *a, f32 *b, f32 *o);
s16 func_80058940(s16);
s32 func_800F02A4(TN *t, s32 i);
void func_800F1024(TP *, TN *, TN *, TN *, s32);
f32 func_800F7E9C(TN *, TN *, PR *);
#ifdef TARGET_PC
/* The look-ahead below runs off the track's node table at every dead end (func_800F02A4 answers -1 and is used as
   a node all the same), as on the N64: see xg2_stray_view (port/src/assets.cpp). */
const void *xg2_stray_view(const void *p, int what);
#define NV(n) ((TN *)xg2_stray_view(n, 0))
#else
#define NV(n) (n)
#endif

void func_800F8088(CT * P32 out, PR * P32 p, s32 * P32 map) {
    Vec3f d;
    Vec3f fwd;
    Vec3f pad;
    Vec3f n;
    TP lt;
    Vec3f e;
    Vec3f acc;
    TN *nodes;
    TP *tp;
    s32 k;
    TP *at;
    PR *ahead;
    PR *behind;
    TR *tr;
    s32 s, j, i, q, q2, nn;
    s32 qa, qb, fire, hum, boost, ram, v;
    s32 a, b, c;
    s32 nx;
    f32 cur, speed, dl, dot, t, side, g, la, dist, w, lo, hi, m, dd, cl, al, mid, st, f;
    f32 t_527;

    nodes = D_8017CCB8->s->n;
    out->btn = 0;
    k = p->trk.idx;
    tp = &p->trk;
    tr = p->f390;
    cur = tp->len[k];
    fwd = p->fF4;
    fwd.x = p->pos.x - p->f1C.x;
    fwd.y = p->pos.y - p->f1C.y;
    fwd.z = p->pos.z - p->f1C.z;
    func_80056788(&fwd.x, &fwd.y, &fwd.z);
    lt.idx = p->trk.idx;
    lt.n[0] = p->trk.n[0];
    lt.n[1] = p->trk.n[1];
    lt.t[0] = p->trk.t[0];
    lt.t[1] = p->trk.t[1];
    lt.f7C = p->trk.f7C;
    lt.f78 = p->trk.f78;
    speed = sqrtf(DOT(&p->vel, &p->vel));
    la = speed;
    d.x = p->pos.x - p->f1C.x;
    d.y = p->pos.y - p->f1C.y;
    d.z = p->pos.z - p->f1C.z;
    dl = sqrtf(DOT(&d, &d));
    dot = DOT(&d, &tp->c[k]) / dl;
    s = k;
    j = k ^ 1;
    if (tp->n[j] != -1 && dot < 0.0f) {
        t = DOT(&d, &tp->c[j]);
        if (t > 0.0f) {
            dot = t / dl;
            s = j;
        }
    }
    func_80057B74(&tp->c[s], &tp->d[s], &n);
    func_80056788(&n.x, &n.y, &n.z);
    t = DOT(&n, &fwd);
    fwd.x -= n.x * t;
    fwd.y -= n.y * t;
    fwd.z -= n.z * t;
    func_800567DC(&fwd.x, &fwd.y, &fwd.z);
    if (dot < -0.1f || p->f61C != 0) {
        if (p->f61C == 0 || p->f130 > 0 || p->f168 > 0) {
            { Vec3f *vp = &p->f100; side = DOT(vp, &tp->c[s]); }
            if (dot < -0.2f) {
                side = tp->len[s];
            }
        } else {
            side = p->f61C;
        }
        if (side < 0.0f) {
            out->x = -70;
            p->f61C = -1;
        } else {
            out->x = 70;
            p->f61C = 1;
        }
        if (5.0f < speed) {
            out->btn |= map[4];
        } else {
            out->btn |= map[0];
        }
        if (0.1f < dot) {
            p->f61C = 0;
        }
        return;
    }
    dot = DOT(&fwd, &tp->c[s]);
    g = 20.0f;
    if (D_80092B88 & 0x400) {
        g = 80.0f;
        la = la * (dot * g);
    } else {
        la = la * (dot * g);
    }
    e = tp->a[s];
    a = tp->n[s];
    b = func_800F02A4(nodes, a);
    c = func_800F02A4(nodes, b);
    acc = tp->d[s];
    la += 10.0f;
    dist = 10.0f;
    do {
        if (NV(&nodes[b])->next == 0x8000) {
            b = func_800F02A4(nodes, NV(&nodes[a])->next);
            c = func_800F02A4(nodes, b);
        }
        nx = NV(&nodes[c])->next;
        if (nx != c) {
            if (!(nx & 0x8000) && func_800F7E9C(NV(&nodes[c]), NV(&nodes[nx]), p) < 0.0f) {
                c = NV(&nodes[c])->next;
            }
        }
        func_800F1024(&lt, NV(&nodes[a]), NV(&nodes[b]), NV(&nodes[c]), s);
        w = dist / la;
        acc.x += lt.d[s].x * w;
        acc.y += lt.d[s].y * w;
        acc.z += lt.d[s].z * w;
        d.x = e.x - lt.a[s].x;
        d.y = e.y - lt.a[s].y;
        d.z = e.z - lt.a[s].z;
        a = b;
        b = c;
        dist += sqrtf(DOT(&d, &d));
        c = func_800F02A4(nodes, b);
    } while (dist < la);
    lo = -lt.f7C * 0.6f;
    hi = lt.f78 * 0.6f;
    if (p->f4F4 != 0) {
        s32 j_b;
        f32 t_b;
        f32 m_b;
        m_b = p->f4F8[0];
        j_b = 0;
        for (i = 1; i < p->f4F4; i++) {
            if (p->f4F8[i] < m_b) {
                j_b = i;
                m_b = p->f4F8[i];
            }
        }
        t_b = p->f508[j_b]->f38;
        if (lo < t_b && t_b < hi) {
            hi = t_b;
            lo = t_b;
        }
    }
    nn = D_80091968;
    i = nn;
    do {
        nn--;
        q = D_80173CC8[(p->f444 + nn) % i];
    } while (D_80170880[q].f558 != 0 && nn > 0 && D_80170880[q].f5A8 != 0);
    if (nn != 0) {
        behind = &D_80170880[q];
    } else {
        behind = 0;
    }
    nn = 0;
    do {
        nn++;
        q2 = D_80173CC8[(p->f444 + nn) % D_80091968];
    } while (D_80170880[q2].f558 != 0 && nn < D_80091968 && D_80170880[q].f5A8 != 0);
    boost = 0;
    ram = 0;
    qa = q < D_80173C28;
    qb = q2 < D_80173C28;
    if (nn < D_80091968) {
        ahead = &D_80170880[q2];
        d.x = p->pos.x - ahead->pos.x;
        d.y = p->pos.y - ahead->pos.y;
        d.z = p->pos.z - ahead->pos.z;
        dd = sqrtf(DOT(&d, &d));
        if (dd == 0.0f) {
            dd = 1.0f;
        }
        d.x = d.x / dd;
        d.y = d.y / dd;
        d.z = d.z / dd;
        t = DOT(&d, &fwd);
        if (dd < 3000.0f && D_80091E74 >= 1261) {
            boost = 1;
        }
        p->f5C0 -= D_8017CC58;
        if (p->f5C0 <= 0) {
            p->f5C0 = func_80058940(40) + 20;
            if (func_80058940(2) == 0 && D_80091E74 >= 1261) {
                p->f5C4 = 1;
            } else {
                p->f5C4 = 0;
            }
        }
        if (p->f5C4 != 0 && func_80058940(100) >= 20 / D_8017CC58 && t < -0.9999f && dd < 2000.0f && 50.0f < dd && p->f318 > 0.0f) {
            ram = 1;
        }
        d.x = p->fB8.x - D_80170880[q2].fB8.x;
        d.y = p->fB8.y - D_80170880[q2].fB8.y;
        d.z = p->fB8.z - D_80170880[q2].fB8.z;
        { Vec3f *vp = &p->fF4; cl = DOT(vp, &d); }
        if (cl < 1.0f) {
            cl = 1.0f;
        }
        if (dd / cl < 250.0f) {
            s32 j_b;
            at = &D_80170880[q2].trk;
            j_b = at->idx;
            switch (p->f448) {
            case 0:
                if (at->len[j_b] < tp->len[k]) {
                    lo = at->len[j_b] + 150.0f;
                    p->f448 = -1;
                } else {
                    hi = at->len[j_b] - 150.0f;
                    p->f448 = 1;
                }
                break;
            case -1:
                if (at->len[j_b] < hi * 0.5f) {
                    lo = at->len[j_b] + 150.0f;
                } else {
                    p->f448 = 1;
                    hi = at->len[j_b] - 150.0f;
                }
                break;
            case 1:
                if (lo * 0.5f < at->len[j_b]) {
                    hi = at->len[j_b] - 150.0f;
                } else {
                    p->f448 = -1;
                    lo = at->len[j_b] + 150.0f;
                }
                break;
            }
        } else {
            p->f448 = 0;
        }
    } else {
        p->f448 = 0;
        ahead = 0;
    }
    if (p->f65C != 0) {
        if (boost != 0) {
            out->btn |= map[6];
        }
        if (ram != 0) {
            if (D_8016B66E < 20) {
                out->btn &= ~map[6];
                p->f65C = 0;
            }
        }
    } else if (boost != 0) {
        out->btn |= map[6];
        p->f65C = 1;
    }
    func_80056788(&acc.x, &acc.y, &acc.z);
    fire = 0;
    hum = 0;
    if (p->f584 != 0) {
        p->f584--;
    } else {
        switch (p->f324) {
        case 60:
            p->f55C = 0;
            break;
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            if (p->f55C != 0) {
                p->f55C--;
            } else if (ahead != 0) {
                d.x = ahead->f0.x - p->f0.x;
                d.y = ahead->f0.y - p->f0.y;
                d.z = ahead->f0.z - p->f0.z;
                hum = qb;
                dd = sqrtf(DOT(&d, &d));
                if (dd < 4000.0f && 1000.0f < dd) {
                    fire = 1;
                    p->f55C = 120;
                }
            }
            break;
        case 4:
        case 5:
        case 6:
            if (ahead != 0) {
                d.x = ahead->f0.x - p->f0.x;
                d.y = ahead->f0.y - p->f0.y;
                d.z = ahead->f0.z - p->f0.z;
                hum = qb;
                dd = sqrtf(DOT(&d, &d));
                if (dd < 2000.0f && 500.0f < dd) {
                    if (0.9f < DOT(&p->trk.c[p->trk.idx], &ahead->trk.c[p->trk.idx])) {
                        fire = 1;
                    }
                }
            }
            break;
        case 0:
        case 1:
        case 2:
        case 3:
            if (ahead != 0) {
                d.x = ahead->f0.x - p->f0.x;
                d.y = ahead->f0.y - p->f0.y;
                d.z = ahead->f0.z - p->f0.z;
                hum = qb;
                dd = sqrtf(DOT(&d, &d));
                if (dd < 1000.0f && 500.0f < dd) {
                    if (0.999f < DOT(&p->trk.c[p->trk.idx], &ahead->trk.c[p->trk.idx])) {
                        fire = 1;
                    }
                }
            }
            break;
        case 19:
            if (ahead != 0) {
                d.x = ahead->f0.x - p->f0.x;
                d.y = ahead->f0.y - p->f0.y;
                d.z = ahead->f0.z - p->f0.z;
                dd = sqrtf(DOT(&d, &d));
                if (dd < 1000.0f && dd > 0.0f) {
                    func_80056788(&d.x, &d.y, &d.z);
                    { Vec3f *vp = &p->f334; t = DOT(&d, vp); }
                    if (t < 0.6f && -0.6f < t) {
                        fire = 1;
                        hum = qb;
                    }
                }
            }
            if (behind != 0) {
                d.x = behind->f0.x - p->f0.x;
                d.y = behind->f0.y - p->f0.y;
                d.z = behind->f0.z - p->f0.z;
                hum = qa;
                dd = sqrtf(DOT(&d, &d));
                if (dd < 1000.0f && dd > 0.0f) {
                    func_80056788(&d.x, &d.y, &d.z);
                    { Vec3f *vp = &p->f334; t = DOT(&d, vp); }
                    if (t < 0.6f && -0.6f < t) {
                        fire = 1;
                    }
                }
            }
            break;
        case 14:
            if (ahead != 0) {
                d.x = ahead->f0.x - p->f0.x;
                d.y = ahead->f0.y - p->f0.y;
                d.z = ahead->f0.z - p->f0.z;
                dd = sqrtf(DOT(&d, &d));
                if (dd < 1000.0f && dd > 0.0f) {
                    func_80056788(&d.x, &d.y, &d.z);
                    { Vec3f *vp = &p->f334; t = DOT(&d, vp); }
                    if (t < 0.6f && -0.6f < t) {
                        fire = 1;
                        hum = qb;
                    }
                }
            }
            if (behind != 0) {
                d.x = behind->f0.x - p->f0.x;
                d.y = behind->f0.y - p->f0.y;
                d.z = behind->f0.z - p->f0.z;
                hum = qa;
                dd = sqrtf(DOT(&d, &d));
                if (dd < 500.0f && dd > 0.0f) {
                    func_80056788(&d.x, &d.y, &d.z);
                    { Vec3f *vp = &p->f334; t = DOT(&d, vp); }
                    if (t < 0.6f && -0.6f < t) {
                        fire = 1;
                    }
                }
            }
            break;
        case 27:
            if (behind != 0) {
                d.x = behind->f0.x - p->f0.x;
                d.y = behind->f0.y - p->f0.y;
                d.z = behind->f0.z - p->f0.z;
                hum = qa;
                dd = sqrtf(DOT(&d, &d));
                if (dd < 2000.0f && dd > 0.0f) {
                    fire = 1;
                }
            }
            break;
        case 12:
        case 13:
            if (behind != 0) {
                d.x = behind->f0.x - p->f0.x;
                d.y = behind->f0.y - p->f0.y;
                d.z = behind->f0.z - p->f0.z;
                hum = qa;
                dd = sqrtf(DOT(&d, &d));
                if (dd < 5000.0f) {
                    if (500.0f < dd && DOT2(&d, &p->f334) / dd < -0.99f) {
                        fire = 1;
                    }
                }
            }
            break;
        case 18:
            if (behind != 0) {
                d.x = behind->f0.x - p->f0.x;
                d.y = behind->f0.y - p->f0.y;
                d.z = behind->f0.z - p->f0.z;
                hum = qa;
                dd = sqrtf(DOT(&d, &d));
                if (dd < 5000.0f && 1000.0f < dd) {
                    fire = 1;
                }
            }
            break;
        case 20:
            if (behind != 0) {
                d.x = behind->f0.x - p->f0.x;
                d.y = behind->f0.y - p->f0.y;
                d.z = behind->f0.z - p->f0.z;
                hum = qa;
                dd = sqrtf(DOT(&d, &d));
                if (dd < 900.0f) {
                    if (dd > 0.0f && DOT2(&d, &p->f334) / dd < -0.99f) {
                        fire = 1;
                    }
                }
            }
            break;
        default:
            if (!(D_80091E74 & 0x7F)) {
                fire = 1;
            }
            break;
        }
    }
    if (fire != 0) {
        if (hum != 0) {
            if (func_80058940(256) >= D_80174550->f4) {
                out->btn |= map[7];
            } else {
                p->f584 = D_80174550->f8;
            }
        } else {
            out->btn |= map[7];
        }
    }
    if (tr->f530 == 4 && tr->f534 == 20 && behind != 0) {
        t_527 = behind->trk.len[behind->trk.idx];
        if (lo < t_527 && t_527 < hi) {
            hi = t_527;
            lo = t_527;
        }
    }
    dist = DOT(&fwd, &acc);
    if (-0.1f < dist && dist < 0.1f && p->f440 != 1 && D_80173BC8 == 0) {
        v = (u16)D_80170880[D_80173CC8[(p->f444 + 1) % D_80091968]].trk.f80 - (u16)p->trk.f80;
        if (v < 0) {
            v += 0x10000;
        }
        if (!(v <= 2000) && p->f2E0 != 0 && p->f2DC < 0.1f) {
            out->btn |= map[5];
        }
    }
    t = (hi + lo) * 0.5f;
    if (D_80092B88 & 0x400) {
        t = cur - t;
        if (cur < lo || hi < cur) {
            st = t * 0.006666667f + dist * 8.0f;
        } else {
            st = t * 0.01f + dist * 32.0f;
        }
    } else {
        t = cur - t;
        if (cur < lo || hi < cur) {
            st = t * 0.006666667f + dist * 10.0f;
        } else {
            st = t * 0.0002f + dist * 4.0f;
        }
    }
    if (st < -1.3f || 1.3f < st) {
        out->btn |= map[1];
    } else {
        out->btn &= ~map[1];
    }
    out->btn &= ~map[1];
    if ((-3.0f < st && st < 3.0f) || speed < 50.0f) {
        if (D_80173BC8 == 0) {
            out->btn |= map[0];
        }
    } else {
        out->btn |= map[4];
    }
    if (speed < 60.0f) {
        if (speed < 20.0f) {
            f = 0.3f;
        } else {
            f = (speed - 20.0f) * 0.0175f + 0.3f;
        }
        st *= f;
    }
    if (st < -1.0f) {
        st = -1.0f;
    }
    if (1.0f < st) {
        st = 1.0f;
    }
#ifdef TARGET_PC /* f550 is the rider's tint, four bytes (r, g, b, a: func_8012A290); the N64 reads them as one big-endian
    word, so this asks "is the tint white (r, g and b all 255)?". On PC the word's bytes are reversed: test them one by one */
    if (p->f548 < 0.4f || !(((u8 *)&p->f550)[0] == 0xFF && ((u8 *)&p->f550)[1] == 0xFF && ((u8 *)&p->f550)[2] == 0xFF)) {
#else
    if (p->f548 < 0.4f || (p->f550 & ~0xFF) != -0x100) {
#endif
        out->x = -st * 70.0f;
    }
    p->f4F4 = 0;
}
