/* CC_FLAGS: -fforce-addr */
typedef struct { s32 x, y, z; s16 r0, r1; u8 col[3]; u8 pad13; } PT;
typedef struct { u8 col[3]; u8 p3; u8 colc[3]; u8 p7; s8 dir[3]; u8 pB; u8 padC[4]; } LI;
typedef struct { u8 amb[8]; LI l[7]; } LT;
typedef struct { u8 pad[12]; Vec3f pos; LT *P32 lt; PT *P32 pts; u8 pad20[4]; u16 *P32 list; u8 pad28[4]; s32 n; s32 *P32 str; } LC;
extern f32 D_80174728;
f32 sqrtf(f32);
void func_80056788(f32 *, f32 *, f32 *);

void func_800ED918(LC * P32 c, u16 * P32 nd) {
    Vec3f d;
    PT *p;
    u16 *idx;
    s32 *str;
    LT *lt;
    u8 *l;
    s32 i, j, k, n, s, min;
    f32 dist, f, dx, dy, dz;

    n = c->n;
    idx = &c->list[nd[2]];
    str = c->str;
    lt = c->lt;
    for (i = 0; i < (nd[0] & 0x7FFF); idx++, i++) {
        p = &c->pts[(s16)*idx];
        dx = c->pos.x - p->x;
        dy = c->pos.y - p->y;
        dz = c->pos.z - p->z;
        d.x = dx;
        d.y = dy;
        d.z = dz;
        dist = sqrtf(dx * dx + dy * dy + dz * dz);
        if (dist < p->r0) {
            if (dist < p->r1 || p->r1 == p->r0) {
                f = 1.0f;
            } else {
                f = (p->r0 - dist) / (p->r0 - p->r1);
            }
            if (D_80174728 < 1.0f) {
                f *= D_80174728;
            }
            func_80056788(&d.x, &d.y, &d.z);
            s = (p->col[0] + p->col[1] + p->col[2]) * f;
            if (s != 0) {
            k = 0;
            if (n < 7) {
                { u8 *q = (u8 *)lt + n * 16 + 8; *q = p->col[0] * f; }
                { u8 *q = (u8 *)lt + n * 16 + 12; *q = p->col[0] * f; }
                { u8 *q = (u8 *)lt + n * 16 + 9; *q = p->col[1] * f; }
                { u8 *q = (u8 *)lt + n * 16 + 13; *q = p->col[1] * f; }
                { u8 *q = (u8 *)lt + n * 16 + 10; *q = p->col[2] * f; }
                { u8 *q = (u8 *)lt + n * 16 + 14; *q = p->col[2] * f; }
                lt->l[n].dir[0] = d.x * 128.0f;
                lt->l[n].dir[1] = d.y * 128.0f;
                lt->l[n].dir[2] = d.z * 128.0f;
                str[n] = s;
                n++;
            } else {
                min = str[0];
                for (j = 1; j < 7; j++) {
                    if (str[j] < min) {
                        min = str[j];
                        k = j;
                    }
                }
                if (min < s) {
                    { u8 *q = (u8 *)lt + k * 16 + 8; *q = p->col[0] * f; }
                    { u8 *q = (u8 *)lt + k * 16 + 12; *q = p->col[0] * f; }
                    { u8 *q = (u8 *)lt + k * 16 + 9; *q = p->col[1] * f; }
                    { u8 *q = (u8 *)lt + k * 16 + 13; *q = p->col[1] * f; }
                    { u8 *q = (u8 *)lt + k * 16 + 10; *q = p->col[2] * f; }
                    { u8 *q = (u8 *)lt + k * 16 + 14; *q = p->col[2] * f; }
                    lt->l[k].dir[0] = d.x * 128.0f;
                    lt->l[k].dir[1] = d.y * 128.0f;
                    lt->l[k].dir[2] = d.z * 128.0f;
                    str[k] = s;
                }
            }
            }
        }
    }
    c->n = n;
}
