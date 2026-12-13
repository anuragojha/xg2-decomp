/* CC_FLAGS: -fforce-addr */
typedef struct { u16 btn; s8 x; s8 y; u8 err; } Pad;
typedef struct { s32 id; s32 t; } RE;
typedef struct ZN { u8 pad[0x34]; struct ZN *P32 next; } ZN;
typedef struct { u8 pad[0x1DC]; s32 f1DC; } DO;
typedef struct {
    Vec3f pos;
    u8 padC[4];
    Vec3f p10;
    Vec3f p1C;
    Vec3f p28;
    Vec3f p34;
    Vec3f vel;
    u8 pad4C[0x2A4 - 0x4C];
    s32 f2A4;
    u8 pad2A8[0x398 - 0x2A8];
    u8 f398[0x98];
    s32 f430;
    u8 pad434[0x1C];
    s32 f450;
    s32 f454;
    s32 f458;
    s32 f45C;
    u8 pad460[0xF8];
    s32 f558;
    u8 pad55C[4];
    s32 f560;
    u8 pad564[4];
    DO *P32 f568;
    s32 f56C;
    s32 f570;
    u8 pad574[0x14];
    s32 f588;
    u8 pad58C[0xC];
    s32 f598;
    u8 pad59C[8];
    s32 f5A4;
    u8 pad5A8[0xA4];
    s32 f64C;
    u8 pad650[4];
    void *P32 f654;
    u8 pad658[0x10];
} PL;
typedef struct { u8 pad[8]; s32 f8; s32 fC; u8 pad10[8]; s32 f18; u8 pad1C[0x10]; } CT;
typedef struct { Vec3f v[8]; u8 pad[0xD4 - 0x60]; } TR;
typedef struct { u8 padAFC[0xAFC]; s32 fAFC; s32 fB00; s32 fB04; u8 padB08[0x16D8 - 0xB08]; s32 mode; } GS;
typedef struct { void *P32 out; void *P32 in; } MQ;
extern GS D_80182EA8;
extern PL D_80170880[];
extern Pad D_8017CA08[], D_80173BD0[], D_80192840[];
extern Pad *P32 D_8017CDC8;
extern s32 D_8016DF88[], D_8016DFB0[], D_8016DFD8[];
extern CT D_80091EA0[], D_80091F50;
extern TR D_8016BE58[];
extern ZN *P32 D_801605D8[];
extern PL *P32 D_80174748[];
extern RE D_80173D10[];
extern u8 D_80090EA0[][0x228];
extern u16 D_80091F7C, D_80091F7E, D_80091F80, D_80091F82;
extern s32 D_801747C8, D_80174BF0, D_8017C898, D_80173C40;
extern s32 D_8017C938, D_8017C888, D_8017C93C, D_80173C28, D_80091E74, D_8017C958, D_80174C10, D_8017C940;
extern s32 D_8017C1AC, D_80170874, D_80091E7C, D_80091E78, D_80173C1C, D_80091968, D_8017CC58, D_8017CDF0;
extern s32 D_80178750, D_80174C38, D_8017C954, D_80174BEC, D_80174C24, D_80174C20, D_8017C1A8, D_80173C38;
extern s32 D_80093F04, D_80173BC8, D_801786C8, D_8017C950, D_80174C14, D_80174C28, D_8017CA20, D_80091E98;
u64 func_8007C948(void);
s32 func_8007CD08(void *, s32 *P32 *, s32);
void func_8007CE48(void *, void *, s32);
void func_80052F5C(void);
void func_8012A290(PL *, f32, f32, s32);
void func_80134C30(void);
void func_8013BD04(s32, s32);
void func_8005C8D4(s32 a0);
void func_8005CF84(s32 a0);
void func_8005CF9C(s32 a0);
void func_8013D7E0(void);
s32 func_8005CCE0(s32 a0, f32 a1, s32 a2, s32 a3, s32 a4);
void func_800F8088(Pad *, PL *, CT *);
void func_800F3F74(Pad *, s32, s32, s32, CT *, s32, s32);
void func_80100A04(Pad *, PL *, s32, CT *);
s32 func_80052C04(PL *);
void func_80144DA0(PL *, s32, s32);
void func_80101CC0(PL *, Vec3f *, void *, Vec3f *);
void func_8005CFE0(s32 a0, s32 a1);
void func_8005E04C(PL *, s32, f32, s32);
void func_80097F10(void *, s32);
void func_800ED21C(ZN *, PL *);
void func_8009B2BC(void);
void func_800EFF00(void);
void func_80097430(void);
void func_8012A408(void);
void func_8005E8AC(void);
void func_800A6844(void);
void func_800AD138(void);
void func_8005D0C8(void);
void func_8013BD90(void);
void func_80053F00(s32 i);
void func_800F2958(PL *, Pad *, s32, CT *);
void func_8006D1EC(void);

void func_800541C0(MQ * P32 mq) {
    s32 *gp1195;
    TR *g129_13;
    ZN *P32 *g127_13;
    Pad zero;
    s32 prev[4];
    Vec3f v;
    Vec3f n;
    s32 *P32 msg;
    void *out;
    void *in;
    s32 last;
    s32 i, k, c, t, z, m, r, dbg;
    PL *p;
    ZN *e;
    f32 vol;
    u64 tm;

    /* (last: the first race frame passes it before anything sets it, as the animation time of the trackside
     * models. The N64 keeps it at 100(sp) in this thread's stack, fresh zeroed memory (D_8017AF58, 800555D8):
     * 0 there) */
    PC_DEFINED(last = 0;)
    vol = 1.0f;
    for (i = 3; i >= 0; i--) {
        prev[i] = 0;
    }
    zero.btn = 0;
    zero.x = 0;
    zero.y = 0;
    tm = func_8007C948();
    do {
        D_80091F7C = tm;
        D_80091F7E = tm >> 16;
    } while (0);
    out = mq->out;
    in = mq->in;
    dbg = 0;
    g127_13 = D_801605D8;
    g129_13 = D_8016BE58;
    for (;;) {
        func_8007CD08(in, &msg, 1);
        switch (*msg) {
        case 19:
            func_80052F5C();
            D_8017C938 = 1;
            func_8007CE48(out, &D_801747C8, 0);
            break;
        case 22:
            D_8017C938 = 1;
        case 20:
            D_8017C93C = 0;
            if (D_8017C888 != 0 && D_8017C938 != 0) {
                if (D_8017C888 == 4) {
                    for (i = 0; i < D_80173C28; i++) {
                        func_8012A290(&D_80170880[i], 1.0f, 8.0f, 4);
                    }
                }
                if (--D_8017C888 == 0) {
                    D_80091E74 = 420;
                }
            }
            if (D_8017C958 == 0) {
                func_80134C30();
            }
            D_80174C10 = D_8017C940;
            if (D_8017C940 == 0) {
                do {
                    D_8017C1AC++;
                } while (0);
                D_80091E7C = D_80091E74++;
                t = D_80170874++;
                if (D_8017C938 == 0) {
                    func_8013BD04(D_80170874, t);
                } else {
                    D_80091E78++;
                    func_8013BD04(D_80170874, last);
                    last = D_80170874;
                }
                if (vol < 1.0f) {
                    vol += 0.1f;
                    if (1.0f < vol) {
                        vol = 1.0f;
                    }
                    func_8005C8D4(D_80182EA8.fB00 * vol);
                    func_8005CF84(D_80182EA8.fAFC * vol);
                    func_8005CF9C(D_80182EA8.fB04 * vol);
                }
                if (D_80173C1C != 0) {
                    func_8013D7E0();
                }
                for (i = 0; i < D_80091968; i++) {
                    D_80170880[i].f570 = 0;
                }
                { __typeof__(&g129_13[0]) _p3 = &g129_13[0]; for (i = 0; i < D_80091968; _p3++, i++) {
                    p = &D_80170880[i];
                    D_8017CC58 = 1;
                    switch (p->f588) {
                    case 0:
                        D_8017CDC8 = &D_8017CA08[i];
                        if (D_8017CA08[i].btn & ~prev[i] & 0x1000) {
                            if (D_8017CDF0 == 0 && D_80091E74 >= 16 && p->f450 == 0) {
                                D_8017C940 = 1;
                                D_80178750 = 0;
                                D_80174C38 = 0;
                                D_8017C954 = 0;
                                D_80174BEC = 0;
                                D_80174C24 = i;
                                D_80174C20 = 0;
                                D_8017C1A8 = 0;
                                D_80173C38 = 0;
                                D_80093F04 = 1;
                                func_8005CCE0(25, 1.0f, 0x10000, 64, 32);
                                func_8005CCE0(16, 1.5f, 50000, 64, 0);
                                D_8017C938 = 1;
                            }
                        }
                        prev[i] = D_8017CDC8->btn;
                        if (dbg || p->f450 != 0) {
                            if (p->f5A4 >= 2 && (D_8017CDC8->btn & ~D_8016DF88[i] & (D_80091EA0[i].f18 | 0x1000))) {
                                p->f5A4 = 1;
                            }
                            D_8017CDC8 = &D_80173BD0[i];
                            if (D_8017C938 != 0) {
                                func_800F8088(&D_80173BD0[i], p, &D_80091EA0[i]);
                            }
                            func_800F3F74(D_8017CDC8, i, i, D_8016DF88[i], &D_80091EA0[i], D_8017C938, D_80170874);
                        } else {
                            func_800F3F74(D_8017CDC8, i, i, D_8016DF88[i], &D_80091EA0[i], D_8017C938, D_80170874);
                        }
                        if (D_80173BC8 == 0 && p->f450 == 0) {
                            func_80100A04(D_8017CDC8, p, D_8016DF88[i], &D_80091EA0[i]);
                        } else {
                            func_80100A04(&zero, p, 0, &D_80091EA0[i]);
                        }
                        D_8016DF88[i] = D_8017CA08[i].btn;
                        D_8016DFB0[i] = D_8017CA08[i].x;
                        D_8016DFD8[i] = D_8017CA08[i].y;
                        if (func_80052C04(p) != 0) {
                            p->f588 = 4;
                            func_80144DA0(p, 0, 0);
                            func_80144DA0(p, 0, 1);
                        }
                        break;
                    case 1:
                        D_8017CDC8 = &D_80173BD0[i];
                        if (D_8017C938 != 0) {
                            func_800F8088(&D_80173BD0[i], p, &D_80091F50);
                        }
                        func_800F3F74(D_8017CDC8, i, i, D_8016DF88[i], &D_80091F50, D_8017C938, D_80170874);
                        if (D_80173BC8 == 0 && p->f450 == 0) {
                            func_80100A04(D_8017CDC8, p, D_8016DF88[i], &D_80091F50);
                        } else {
                            func_80100A04(&zero, p, 0, &D_80091F50);
                        }
                        D_8016DF88[i] = D_80173BD0[i].btn;
                        D_8016DFB0[i] = D_80173BD0[i].x;
                        D_8016DFD8[i] = D_80173BD0[i].y;
                        if (func_80052C04(p) != 0) {
                            p->f588 = 4;
                            func_80144DA0(p, 0, 0);
                            func_80144DA0(p, 0, 1);
                        }
                        break;
                    case 4:
                        v.x = p->pos.x;
                        v.y = p->pos.y;
                        v.z = p->pos.z;
                        n.x = -p->vel.x;
                        n.y = -p->vel.y;
                        n.z = -p->vel.z;
                        if (p->f558 >= 255) {
                            func_80101CC0(p, &v, D_80170880[i].f398, &D_80170880[i].vel);
                            if (p->f450 == 0) {
                                func_8005CFE0(113, i);
                                D_80173D10[D_801786C8].id = i;
                                D_80173D10[D_801786C8].t = D_80091E74;
                                D_801786C8++;
                                p->f450 = 1;
                                p->f454 = D_80091E74;
                                p->f458 = 255;
                                p->f45C = D_80091E74 - p->f2A4;
                            }
                            if (p->f568 != 0) {
                                p->f568->f1DC = 0;
                            }
                            p->f588 = 5;
                            p->f558 = 255;
                            p->pos.y += 1048576.0f;
                            p->p10.y += 1048576.0f;
                            p->p1C.y += 1048576.0f;
                            p->p28.y += 1048576.0f;
                            p->p34.y += 1048576.0f;
                            if (p->f64C == 1) {
                                _p3->v[0].y += 1048576.0f;
                                _p3->v[1].y += 1048576.0f;
                                _p3->v[2].y += 1048576.0f;
                                _p3->v[3].y += 1048576.0f;
                                _p3->v[4].y += 1048576.0f;
                                _p3->v[5].y += 1048576.0f;
                                _p3->v[6].y += 1048576.0f;
                                _p3->v[7].y += 1048576.0f;
                            }
                        } else {
                            if (p->f560 >= D_80173C28) {
                                D_8017CDC8 = &D_80173BD0[i];
                                if (D_8017C938 != 0) {
                                    func_800F8088(&D_80173BD0[i], p, &D_80091F50);
                                }
                                func_800F3F74(D_8017CDC8, i, i, D_8016DF88[i], &D_80091F50, D_8017C938, D_80170874);
                                D_8016DF88[i] = D_80173BD0[i].btn;
                                D_8016DFB0[i] = D_80173BD0[i].x;
                                D_8016DFD8[i] = D_80173BD0[i].y;
                            } else {
                                func_800F3F74(&D_8017CA08[i], i, i, D_8016DF88[i], &D_80091EA0[i], D_8017C938, D_80170874);
                            }
                            if (!(++p->f558 & 0xF)) {
                                func_8005E04C(p, 11, 1.75f, 0x10000);
                            }
                        }
                        break;
                    case 2:
                    case 3:
                    case 5:
                        break;
                    }
                    if (p->f568 != 0) {
                        for (k = 0; k < D_8017CC58; k++) {
                            func_80097F10(p->f568, 0);
                        }
                    }
                    z = (p->f430 >> 11) & 0x1F;
                    e = g127_13[z];
                    m = 1;
                    if (e == 0) {
                        r = p->f430 & 0x7FF;
                        m = 0;
                        if (r < 256) {
                            z--;
                        } else if (r > 1792) {
                            z++;
                        }
                        e = g127_13[z & 0x1F];
                    }
                    while (e != 0) {
                        func_800ED21C(e, p);
                        e = e->next;
                        if (e == 0 && m != 0) {
                            r = p->f430 & 0x7FF;
                            m--;
                            if (r < 256) {
                                z--;
                            } else if (r > 1792) {
                                z++;
                            }
                            e = g127_13[z & 0x1F];
                        }
                    }
                } }
                do {
                    gp1195 = &D_8017C950;
                } while (0);
                { __typeof__(&D_80170880[0]) _p4 = &D_80170880[0]; for (i = 0; i < D_80091968; i++, _p4++) {
                    if (_p4->f570 == 0) {
                        _p4->f56C = 0;
                    }
                } }
                D_8017CC58 = D_8017C1AC;
                func_8009B2BC();
                if ((*gp1195) < D_80174C14) {
                    func_80097F10(D_80090EA0[(*gp1195)], 0);
                }
                if (D_8017C938 != 0) {
                    for (i = 31; i >= 0; i--) {
                        D_80174748[i] = 0;
                    }
                    for (i = 0; i < D_80091968; i++) {
                        p = &D_80170880[i];
                        if (p->f598 != 1) {
                            p->f654 = D_80174748[(p->f430 >> 11) & 0x1F];
                            D_80174748[(p->f430 >> 11) & 0x1F] = p;
                        }
                    }
                    func_800EFF00();
                    func_80097430();
                    func_8012A408();
                    func_8005E8AC();
                    func_800A6844();
                    func_800AD138();
                    func_8005D0C8();
                    if (D_8017C938 != 0) {
                        D_8017C938 = 0;
                        D_8017C1AC = 0;
                    }
                }
                if (D_8017CDF0 == 0) {
                    if (D_80182EA8.mode == 4) {
                        c = 0;
                        for (i = 0; i < D_80173C28; i++) {
                            if (D_80170880[i].f450 != 0 && D_80170880[i].f454 + 120 < D_80091E74) {
                                c++;
                            }
                        }
                        if (!(c < D_80173C28 - 1)) {
                            D_8017CDF0 = 1;
                        }
                    } else if (D_8017C958 != 0) {
                        c = 0;
                        for (i = 0; i < D_80173C28; i++) {
                            if (D_80170880[i].f450 != 0 && D_80170880[i].f454 + 180 < D_80091E74) {
                                c++;
                            }
                        }
                        if (D_80173C28 >= 2 && !(c < D_80173C28 - 1)) {
                            D_8017CDF0 = 1;
                        }
                    } else if (D_80182EA8.mode == 1) {
                        if (D_80170880[0].f588 == 5 && D_80170880[0].f454 + 180 < D_80091E74) {
                            D_8017CDF0 = 1;
                        }
                    } else if (D_80182EA8.mode == 2) {
                        if (D_80170880[0].f588 == 5 && D_80170880[0].f454 + 30 < D_80091E74) {
                            D_8017CDF0 = 1;
                        }
                    } else if (D_80182EA8.mode != 14) {
                        c = 0;
                        t = 0;
                        for (i = 0; i < D_80173C28; i++) {
                            if (D_80170880[i].f450 != 0) {
                                if (D_80170880[i].f588 == 5) {
                                    if (D_80170880[i].f454 + 180 < D_80091E74) {
                                        c++;
                                    }
                                } else if (D_80170880[i].f5A4 != 0) {
                                    if (D_80170880[i].f454 + D_80170880[i].f5A4 < D_80091E74) {
                                        c++;
                                    } else {
                                        t = 1;
                                    }
                                } else if (D_80170880[i].f454 + 60 < D_80091E74) {
                                    c++;
                                }
                            }
                        }
                        if (c == D_80173C28) {
                            D_8017CDF0 = 1;
                        }
                        if (t == 0) {
                            c = 0;
                            if (D_80173C28 < D_80091968) {
                                for (i = 0; i < D_80091968; i++) {
                                    if (D_80170880[i].f450 != 0) {
                                        c++;
                                    }
                                }
                            } else {
                                { __typeof__(&D_80170880[0]) _p8 = &D_80170880[0]; for (i = 0; i < D_80091968; i++, _p8++) {
                                    if (_p8->f588 == 5 && _p8->f454 + 180 < D_80091E74) {
                                        c++;
                                    }
                                } }
                            }
                            if (!(c < D_80091968 - 1)) {
                                D_8017CDF0 = 1;
                            }
                        }
                    }
                }
                func_8013BD90();
                D_80178750 = (D_80178750 >= 8) ? D_80178750 - 8 : 0;
            } else {
                if (vol > 0.0f) {
                    vol -= 0.1f;
                    if (vol < 0.0f) {
                        vol = 0.0f;
                    }
                    func_8005C8D4(D_80182EA8.fB00 * vol);
                    func_8005CF84(D_80182EA8.fAFC * vol);
                    func_8005CF9C(D_80182EA8.fB04 * vol);
                }
                for (i = 0; i < D_80173C28; i++) {
                    if (i == D_80174C24) {
                        func_80053F00(i);
                    }
                    if (D_80170880[i].f588 == 0 && D_80170880[i].f568 != 0) {
                        if (D_80091EA0[i].f8 != 0x8000 && D_80091EA0[i].fC != 0x8000) {
                            func_800F2958(&D_80170880[i], &D_8017CA08[i], D_8016DF88[i], &D_80091EA0[i]);
                        }
                        func_80097F10(D_80170880[i].f568, 0);
                    }
                    D_8016DF88[i] = D_8017CA08[i].btn;
                    D_8016DFB0[i] = D_8017CA08[i].x;
                    D_8016DFD8[i] = D_8017CA08[i].y;
                    prev[i] = D_8017CA08[i].btn;
                }
                if (D_80174C38 < D_8017C954) {
                    D_80174C38 = ((t = D_8017C954 - D_80174C38) < 48) ? D_80174C38 + t : D_80174C38 + 48;
                } else if (D_8017C954 < D_80174C38) {
                    D_80174C38 = ((t = D_80174C38 - D_8017C954) < 48) ? D_80174C38 - t : D_80174C38 - 48;
                }
                if (D_80174C20 < D_8017C1A8) {
                    D_80174C20 = ((t = D_8017C1A8 - D_80174C20) < 48) ? D_80174C20 + t : D_80174C20 + 48;
                } else if (D_8017C1A8 < D_80174C20) {
                    D_80174C20 = ((t = D_80174C20 - D_8017C1A8) < 48) ? D_80174C20 - t : D_80174C20 - 48;
                }
                if (D_80174BEC != 0) {
                    D_80178750 = (D_80178750 >= 8) ? D_80178750 - 8 : 0;
                } else {
                    D_80178750 = (255 - D_80178750 >= 12) ? D_80178750 + 12 : 255;
                }
            }
            if (D_80182EA8.mode == 14) {
                if (D_80091E74 > 7200) {
                    D_8017CDF0 = 1;
                }
                for (i = 0; i < 4; i++) {
                    if (D_80192840[i].btn & 0x9000) {
                        D_8017CDF0 = 1;
                        D_80174C28 = 1;
                        break;
                    }
                }
            }
            if (D_8017CDF0 == 1) {
                func_8007CE48(out, &D_80174BF0, 0);
            }
            D_8017CA20 = 0;
            D_80091E98 = D_8017CDC8->btn;
            func_8007CE48(out, &D_8017C898, 0);
            break;
        case 23:
            if (D_8017C940 != 0) {
                D_80091F7C = D_80091F80;
                D_80091F7E = D_80091F82;
            } else {
                D_80091F80 = D_80091F7C;
                D_80091F82 = D_80091F7E;
            }
            func_8006D1EC();
            func_8007CE48(out, &D_80173C40, 0);
            break;
        }
    }
}
