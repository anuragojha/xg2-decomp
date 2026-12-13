/* CC_FLAGS: -fforce-addr */
typedef struct { u8 pad0[0x1DC]; s32 f1DC; u8 pad1E0[0x218 - 0x1E0]; s32 f218; } CM;
typedef struct { u8 pad0[0xC]; f32 fC, f10, f14; u8 pad18[0x228 - 0x18]; } CAM;
typedef struct {
    f32 f0, f4, f8;
    s32 *P32 fC;
    u8 pad10[0x110 - 0x10];
    f32 f110;
    u8 pad114[0x168 - 0x114];
    s32 f168;
    u8 pad16C[0x2DC - 0x16C];
    f32 f2DC;
    u8 pad2E0[0x398 - 0x2E0];
    f32 f398, f39C, f3A0;
    u8 pad3A4[0x450 - 0x3A4];
    s32 f450;
    u8 pad454[0x558 - 0x454];
    s32 f558;
    u8 pad55C[0x568 - 0x55C];
    CM *P32 f568;
    u8 pad56C[0x588 - 0x56C];
    s32 f588;
    u8 pad58C[0x618 - 0x58C];
    s32 f618;
    u8 pad61C[0x648 - 0x61C];
    f32 f648;
    u8 pad64C[0x668 - 0x64C];
} PL;
typedef struct { s32 vol[4]; s32 h[4]; s32 snd[4]; } EN;
extern PL D_80170880[];
extern CAM D_80090EA0[];
extern EN D_80181588[];
extern s32 D_80181648, D_8018164C, D_80091968, D_8017C950, D_8017C958, D_80092B88, D_80091E5C;
extern s8 D_80092A94[];
extern s32 D_80181688[], D_80181668[], D_80181678[], D_80181658[];
s32 func_8005D9BC(f32, f32, f32, f32, f32, f32, f32 *, s32 *, s32 *, s32 *, s32);
s32 func_8005CCE0(s32 a0, f32 a1, s32 a2, s32 a3, s32 a4);
void func_8005CD90(s32 a0, f32 a1, s32 a2, s32 a3, s32 a4);
s32 func_8005CE68(s32 id, f32 *a, s32 *b, s32 *c);

#define MINF(a, b) ((a) <= (b) ? (a) : (b))

void func_8005E8AC(void) {
    s32 k232_44;
    s32 *g230_23;
    s32 k60_24;
    f32 k58_14;
    f32 dist[8];
    s32 idx[8];
    f32 pp[4];
    f32 pitch;
    s32 vol;
    s32 pan;
    s32 fx;
    f32 *pq;
    s32 i, j, k, m, n, q, mode, v, sorted;
    s32 mode_c69;
    f32 e, a, b, c, d, g, t, w;
    PL *p;
    CM *cm;
    EN *s;

    f32 q_195;
    k58_14 = 0.1f;
    k60_24 = 128;
    for (i = 0; i < D_80181648; i++) {
        f32 pitch_b;
        p = &D_80170880[i];
        s = &D_80181588[i];
        cm = p->f568;
        mode = 2;
        if (cm != 0) {
            mode = cm->f1DC;
            e = cm->f218 * 0.00390625f;
        } else {
            e = 0.0f;
        }
        switch (p->f168) {
        case 0:
        case 1:
        case 14:
            v = 0;
            break;
        default:
            v = 1;
            break;
        }
        if (v == 0) {
            t = 1.0f - p->f110 * 0.001953125f;
            if (!(t >= 0.0f)) {
                t = 0.0f;
            }
            a = t * MINF(p->f110 * 0.03125f, 0.6f);
        } else {
            a = 0.0f;
        }
        b = 0.25f;
        mode_c69 = mode;
        c = b;
        if (p->f618 != 0) {
            c = 0.6f;
        }
        t = p->f110 * 0.015625f;
        if (MINF(t - 0.15f, 2.0f) <= 0.0f) {
            d = 0.0f;
        } else {
            d = MINF(t - 0.15f, 2.0f);
        }
        if (p->f618 != 0) {
            g = d * 1.2f;
        } else {
            g = d * 0.9f;
        }
        if ((D_80092B88 & 0x400) && D_8017C958 == 0) {
            g *= 0.75f;
        }
        if (e > 0.0f) {
            f32 t_b;
            t_b = e * k58_14 + 1.0f;
            a /= t_b;
            b /= t_b;
            g /= t_b;
            c *= e * 0.5f + 1.0f;
        }
        c = c + p->f2DC * 0.33333334f;
        if (D_8017C958 != 0) {
            b *= 0.25f;
        } else if (D_80181648 >= 2) {
            a *= 0.9f;
            b *= 0.9f;
            c *= 0.9f;
        }
        if (mode_c69 == 1) {
            g *= 0.9f;
            a *= 1.5f;
            b *= 0.3f;
            c *= 0.8f;
        }
        if (p->f648 != 0.0f) {
            f32 t_b;
            t_b = 1.0f - p->f648;
            c *= t_b;
            g *= t_b;
            a *= p->f648 * 0.5f + 1.0f;
            b *= p->f648 * 0.25f + 1.0f;
        }
        if (!(a <= 1.0f)) {  /* as on the N64 (c.le.s): a NaN becomes 1 */
            a = 1.0f;
        }
        pitch_b = 1.0f;
        s->vol[0] = a * 65536.0f;
        s->vol[1] = b * 65536.0f;
        s->vol[2] = c * 65536.0f;
        s->vol[3] = g * 65536.0f;
        if (p->f588 == 5) {
            vol = 0;
        } else {
            s32 v_b;
            v_b = 0x10000;
            if (p->f588 == 4) {
                v_b = 0x10000 - (p->f558 << 8);
            }
            vol = v_b;
        }
        pan = 64;
        fx = 0;
        if (p->f450 != 0 || mode_c69 == 2 || mode_c69 == 4) {
            func_8005D9BC(p->f0, p->f4, p->f8, p->f398, p->f39C, p->f3A0, &pitch_b, &vol, &pan, &fx, 0);
        } else {
            v = D_80092A94[i + D_80091E5C * 4];
            pan = (((v + 64 < k60_24) ? v + 64 : 127) <= 0) ? 0 : ((v + 64 < k60_24) ? v + 64 : 127);
            fx = e * 0.25f;
        }
        if (D_8017C958 != 0) {
            pp[0] = pitch_b * MINF(p->f110 * 0.00390625f + 0.4f, 2.0f);
            pp[1] = pitch_b * MINF(p->f110 * 0.005f + 0.5f, 2.0f);
            pp[2] = pitch_b * MINF(p->f110 * 0.00390625f + 1.2f, 2.0f);
            pp[3] = pitch_b * MINF(p->f110 * 0.0055555557f + 0.7f, 2.0f);
        } else {
            pp[0] = pitch_b * MINF(p->f110 * 0.00390625f + 0.4f, 2.0f);
            pp[1] = pitch_b * MINF(p->f110 * 0.01f + 0.2f, 2.0f);
            pp[2] = pitch_b * MINF(p->f110 * 0.00390625f + 0.9f, 2.0f);
            pp[3] = pitch_b * MINF(p->f110 * 0.0125f + 0.15f, 2.0f);
            if (D_80092B88 & 0x400) {
                pp[3] = pp[3] * 0.75f;
            }
        }
        pq = pp;
        for (j = 0; j < 4; j++) {
            if (D_80181588[i].snd[j] == -1) {
                pq++;
                continue;
            }
            if (D_80181588[i].h[j] == 0 || func_8005CE68(D_80181588[i].h[j], 0, 0, 0) == 0) {
                D_80181588[i].h[j] = func_8005CCE0(D_80181588[i].snd[j], *pq++, (f32)vol * D_80181588[i].vol[j] * 1.8181818e-05f, pan, fx);
            } else {
                func_8005CD90(D_80181588[i].h[j], *pq++, (f32)vol * D_80181588[i].vol[j] * 1.8181818e-05f, pan, fx);
            }
        }
    }
    if (D_8018164C > 0) {
        n = 0;
        for (i = D_80181648; i < D_80091968; i++) {
            if (*D_80170880[i].fC != 0) {
                w = 281474976710656.0f;
                for (k = 0; k < D_8017C950; k++) {
                    f32 a_b;
                    f32 b_b;
                    a_b = D_80090EA0[k].fC - D_80170880[i].f0;
                    b_b = D_80090EA0[k].f10 - D_80170880[i].f4;
                    {
                        q_195 = D_80090EA0[k].f14 - D_80170880[i].f8;
                        d = a_b * a_b + b_b * b_b + q_195 * q_195;
                    }
                    if (d < w) {
                        w = d;
                    }
                }
                dist[n] = w;
                idx[n] = i;
                n++;
            }
        }
        do {
            sorted = 1;
            for (k = 0; k < n - 1; k++) {
                if (dist[k + 1] < dist[k]) {
                    t = dist[k];
                    m = idx[k];
                    dist[k] = dist[k + 1];
                    sorted = 0;
                    idx[k] = idx[k + 1];
                    dist[k + 1] = t;
                    idx[k + 1] = m;
                }
            }
        } while (sorted == 0);
        for (k = 0; k < n; k++) {
            D_80181688[idx[k]] = k < D_8018164C;
        }
        g230_23 = D_80181658;
        k232_44 = 32;
        for (k = 0; k < D_8018164C; k++) {
            if (D_80181688[D_80181668[k]] == 0 && D_80181678[k] <= 0) {
                for (m = D_80181648; m < D_80091968; m++) {
                    if (D_80181688[m] != 0) {
                        for (q = 0; q < D_8018164C; q++) {
                            if (D_80181668[q] == m) {
                                break;
                            }
                        }
                        do {
                            if (q >= D_8018164C) {
                                D_80181668[k] = m;
                            }
                        } while (0);
                    }
                }
            }
            p = &D_80170880[D_80181668[k]];
            pitch = MINF(p->f110 * 0.008928572f, 2.0f) + 0.15f;
            vol = MINF(p->f110 * 4096.0f, 65536.0f);
            pan = 64;
            fx = 0;
            if (p->f588 == 5) {
                vol = 0;
            } else if (p->f588 == 4) {
                vol = vol * (256 - p->f558) / 256;
            }
            if (D_80181688[D_80181668[k]] != 0) {
                D_80181678[k] += k232_44;
                if (D_80181678[k] > 256) {
                    D_80181678[k] = 256;
                }
            } else {
                D_80181678[k] -= k232_44;
                if (D_80181678[k] < 0) {
                    D_80181678[k] = 0;
                }
            }
            func_8005D9BC(p->f0, p->f4, p->f8, p->f398, p->f39C, p->f3A0, &pitch, &vol, &pan, &fx, 0);
            if (g230_23[k] == 0 || func_8005CE68(g230_23[k], 0, 0, 0) == 0) {
                g230_23[k] = func_8005CCE0(7, pitch, vol * D_80181678[k] / 256, pan, fx);
            } else {
                func_8005CD90(g230_23[k], pitch, vol * D_80181678[k] / 256, pan, fx);
            }
        }
    }
}
