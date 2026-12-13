typedef struct { s32 x, y, z; u8 padC[10]; s16 f16; u16 next; u8 pad1A[11]; u8 cnt; u16 vidx; u16 stamp; u8 pad2A[14]; } TN;
typedef struct { u8 r, g, b, a; u16 grp, vtx; } VB;
typedef struct { s32 f0, ox, oy, oz; } GR;
typedef struct { s16 x, y, z; u8 pad6[6]; u32 col; } VX;
typedef struct LT { u8 pad[4]; struct LT *P32 next; u8 col[3]; u8 padB; Vec3f pos; f32 r2; Vec3f dir; f32 cone; s32 type; } LT;
extern u8 D_80163658[];
extern LT *P32 D_80163698;
extern VX *P32 D_80173C80;
extern f32 D_80174728;
extern s32 D_8017C110;
f32 sqrtf(f32);
void func_800EF40C(s32, f32, TN *, VB *, GR *, Vec3f *, Vec3f *);

void func_800EED34(s32 i, f32 r, TN * P32 nodes, VB * P32 vb, GR * P32 g, Vec3f * P32 pos, Vec3f * P32 dir) {
    s16 k34_11;
    TN *n;
    VB *v;
    VX *vx;
    LT *l;
    s32 j, x;
    u32 R, G, B, col;
    f32 dx, dy, dz, px, py, pz, ex, ey, ez, d2, c, k, th;

#ifdef TARGET_PC
    /* with a high draw distance (Graphics > Draw distance) the whole lap can be in range: the walk
       below would circle the track forever. Stop once it is back where it started. */
    s32 xg2_start = i, xg2_steps = 0;
#endif
    dz = 0.0f;
    dy = dz;
    dx = dz;
    D_80163658[(nodes[i].f16 & 0xF800) >> 11] = 1;
    while (dx * dx + dy * dy + dz * dz < r) {
#ifdef TARGET_PC
        if (xg2_steps++ != 0 && (i == xg2_start || xg2_steps > 0x10000)) {
            break;
        }
#endif
        n = &nodes[i];
        if (n->next != i && !D_80163658[(nodes[n->next].f16 & 0xF800) >> 11]) {
            func_800EED34(n->next, r, nodes, vb, g, pos, dir);
            func_800EF40C(n->next, r, nodes, vb, g, pos, dir);
        }
        if (n->stamp != D_8017C110 && dx * dir->x + dy * dir->y + dz * dir->z > -1000.0f) {
            v = &vb[n->vidx];
            k34_11 = 24;
            for (j = 0; j < n->cnt; v++, j++) {
                l = D_80163698;
                vx = &D_80173C80[v->vtx];
                if (l != 0) {
                    R = v->r;
                    G = v->g;
                    B = v->b;
                    if (D_80174728 < 1.0f) {
                        R = R * D_80174728;
                        G = G * D_80174728;
                        B = B * D_80174728;
                    }
                    px = vx->x + g[v->grp].ox;
                    py = vx->y + g[v->grp].oy;
                    pz = vx->z + g[v->grp].oz;
                    for (; l != 0; l = l->next) {
                        ex = px - l->pos.x;
                        ey = py - l->pos.y;
                        ez = pz - l->pos.z;
                        d2 = ex * ex + ey * ey + ez * ez;
                        if (d2 < l->r2) {
                            switch ((u32)l->type) {
                            case 0:
                                k = (l->r2 - d2) / l->r2;
                                R += (s32)(l->col[0] * k);
                                G += (s32)(l->col[1] * k);
                                B += (s32)(l->col[2] * k);
                                goto chk;
                            case 1:
                                c = ((ex * l->dir.x + ey * l->dir.y + ez * l->dir.z) / sqrtf(d2) - 1.0f) * (d2 / l->r2) + 1.0f;
                                do {
                                    th = l->cone;
                                } while (0);
                                k = (l->r2 - d2) / l->r2;
                                break;
                            case 2:
                                k = (l->r2 - d2) / l->r2;
                                th = l->cone;
                                c = (ex * l->dir.x + ey * l->dir.y + ez * l->dir.z) / sqrtf(d2);
                                break;
                            default:
                                goto chk;
                            }
                            if (!(th < c)) {
                                goto chk;
                            }
                            k *= (c - th) / (1.0f - th);
                            R += (s32)(l->col[0] * k);
                            G += (s32)(l->col[1] * k);
                            B += (s32)(l->col[2] * k);
                        }
                    chk:
                        if (R >= 255 && G >= 255 && B >= 255) {
                            break;
                        }
                    }
                    if (R > 255) {
                        R = 255;
                    }
                    if (G > 255) {
                        G = 255;
                    }
                    if (B > 255) {
                        B = 255;
                    }
#ifdef TARGET_PC
                    /* the vertex colour's bytes are r, g, b, 0 in memory; the N64 builds them as a big-endian word.
                       As that word, a little-endian PC put red in the alpha byte: the track never took a light's colour */
                    col = R | (G << 8) | (B << 16);
#else
                    col = (R << k34_11) | (G << 16) | (B << 8);
#endif
                } else if (D_80174728 < 1.0f) {
                    R = v->r * D_80174728;
                    G = v->g * D_80174728;
                    B = v->b * D_80174728;
#ifdef TARGET_PC
                    col = R | (G << 8) | (B << 16);
#else
                    col = (B << 8) | (G << 16) | (R << k34_11);
#endif
                } else {
                    col = *(u32 *)v;
                }
                do {
                    *(u32 *)((u8 *)vx + 12) = col;
                } while (0);
            }
            n->stamp = D_8017C110;
        }
        i++;
        x = nodes[i].next;
        if (x == 0x8000) {
            break;
        }
        if (x & 0x8000) {
            i = x & 0x7FFF;
        }
        dx = nodes[i].x - pos->x;
        dy = nodes[i].y - pos->y;
        dz = nodes[i].z - pos->z;
    }
}
