/* CC_FLAGS: -fforce-addr */
typedef struct { f32 x, y, z; } V3;
typedef struct { V3 cur; V3 vel; V3 p0; V3 p1; V3 p2; V3 p3; V3 p4; V3 p5; V3 p6; f32 t; f32 speed; } SP;
typedef struct { u8 pad0[0xC]; V3 pos; u8 pad18[0x24 - 0x18]; V3 ax1; V3 ax2; V3 ax3; f32 w; f32 h; f32 l; SP s[4]; } SO;
extern V3 D_80090EA0;
extern s32 D_8017CC58;
s16 func_80058940(s32);
void func_80056788(f32 *x, f32 *y, f32 *z);
f32 func_8014883C(f32 t, f32 p0, f32 p1, f32 p2, f32 p3);
#define DOT(a, b) ((a)->x * (b)->x + (a)->y * (b)->y + (a)->z * (b)->z)
#define MIN(a, b) ((a) > (b) ? (b) : (a))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

void func_801488D0(SO * P32 o) {
    V3 old;
    V3 d;
    SP *s;
    s32 i, n, r;
    s32 r_c30;
    f32 a, b, c, u;
    f32 half;
    V3 *a1;
    V3 *a2;

    half = 0.5f;
    a1 = &o->ax1;
    a2 = &o->ax2;
    for (i = 0; i < 4; i++) {
        s = &o->s[i];
        n = 1;
        if (s->t < 0.0f && func_80058940(256) < D_8017CC58 * 4) {
            r = func_80058940(256) < 128;
            do {
                s->p0 = o->pos;
                a = o->w * func_80058940(256) / 256.0f;
            } while (0);
            b = o->h * func_80058940(256) / 256.0f;
            s->p0.y += o->ax1.y * a;
            s->p0.z += o->ax1.z * a;
            s->p0.x += o->ax1.x * a;
            s->p0.x += o->ax2.x * b;
            s->p0.z += o->ax2.z * b;
            s->p0.y += o->ax2.y * b;
            d.y = s->p0.y - D_80090EA0.y;
            d.z = s->p0.z - D_80090EA0.z;
            d.x = s->p0.x - D_80090EA0.x;
            func_80056788(&d.x, &d.y, &d.z);
            do {
                a += (half - func_80058940(256) / 256.0f) * 80.0f;
                a += DOT(&d, a1) * ((half - func_80058940(256) / 256.0f) * 512.0f);
            } while (0);
            b += (half - func_80058940(256) / 256.0f) * 80.0f;
            a = MAX(MIN(a, o->w), 0.0f);
            r_c30 = r;
            b += DOT(&d, a2) * ((half - func_80058940(256) / 256.0f) * 512.0f);
            b = MAX(MIN(b, o->h), 0.0f);
            s->p6 = o->pos;
            s->p6.y += o->ax1.y * a;
            s->p6.z += o->ax1.z * a;
            s->p6.x += o->ax1.x * a;
            s->p6.x += o->ax2.x * b;
            s->p6.y += o->ax2.y * b;
            s->p6.z += o->ax2.z * b;
            s->p3.y = (s->p0.y + s->p6.y) * half;
            s->p3.x = (s->p0.x + s->p6.x) * half;
            s->p3.z = (s->p0.z + s->p6.z) * half;
            c = o->l * (func_80058940(256) / 512.0f + half);
            s->p3.x += o->ax3.x * c;
            s->p3.y += o->ax3.y * c;
            s->p3.z += o->ax3.z * c;
            s->p1 = s->p0;
            s->p5 = s->p6;
            s->p1.x += o->ax3.x * o->l * 0.25f;
            s->p1.y += o->ax3.x * o->l * 0.25f;
            s->p1.z += o->ax3.x * o->l * 0.25f;
            s->p5.x += o->ax3.x * o->l * 0.25f;
            s->p5.y += o->ax3.x * o->l * 0.25f;
            s->p5.z += o->ax3.x * o->l * 0.25f;
            s->p4 = s->p3;
            s->p2 = s->p4;
            d.x = s->p6.x - s->p0.x;
            d.y = s->p6.y - s->p0.y;
            d.z = s->p6.z - s->p0.z;
            u = half;
            if (r_c30) {
                u = -0.75f;
            }
            s->p2.x -= d.x * u;
            s->p2.y -= d.y * u;
            s->p2.z -= d.z * u;
            s->p4.x += d.x * u;
            s->p4.y += d.y * u;
            s->p4.z += d.z * u;
            s->t = 0.0f;
            s->speed = func_80058940(256) * 2.9296874e-05f + 0.01f;
            s->cur = s->p0;
            n = 2;
        }
        while (s->t >= 0.0f) {
            if (--n == -1) {
                break;
            }
            s->t += s->speed * D_8017CC58;
            if (1.0f < s->t) {
                s->t = -1.0f;
                continue;
            }
            old = s->cur;
            if (s->t < half) {
                u = s->t * 2.0f;
                s->cur.x = func_8014883C(u, s->p0.x, s->p1.x, s->p2.x, s->p3.x);
                s->cur.y = func_8014883C(u, s->p0.y, s->p1.y, s->p2.y, s->p3.y);
                s->cur.z = func_8014883C(u, s->p0.z, s->p1.z, s->p2.z, s->p3.z);
            } else {
                u = 2.0f - s->t * 2.0f;
                s->cur.x = func_8014883C(u, s->p6.x, s->p5.x, s->p4.x, s->p3.x);
                s->cur.y = func_8014883C(u, s->p6.y, s->p5.y, s->p4.y, s->p3.y);
                s->cur.z = func_8014883C(u, s->p6.z, s->p5.z, s->p4.z, s->p3.z);
            }
            s->vel.x = s->cur.x - old.x;
            s->vel.y = s->cur.y - old.y;
            s->vel.z = s->cur.z - old.z;
        }
    }
}
