typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[4][4]; } MT;
typedef struct { s32 p[3]; } EN;
typedef struct { u8 pad0[0x5C]; s32 *P32 anim; } MD;
typedef struct { u8 pad0[8]; MD *P32 f8; } OB;
f32 func_8007B5A8(f32);
void func_80056A90(MT *, f32, f32, f32);
void func_80058138(MT *, V3 *, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80056ADC(MT *, MT *, f32, f32, f32);
void func_800567DC(f32 *, f32 *, f32 *);
void func_80057884(MT *, void *);
#ifdef TARGET_PC
void xg2_mtx_id(void *id, void *view, s32 far); /* port/src/interp.cpp: the next matrix is this object's */
#endif

void func_8013AB6C(void * P32 dst, EN * P32 e, V3 * P32 pl, OB * P32 o, s32 t) {
    MT m2;
    MT m1;
    MT m3;
    MT u1;
    MT m;
    MT u2;
    MT u3;
    V3 ax1;
    V3 ax2;
    V3 u4;
    V3 v;
    s32 *p;
    f32 a, b, c, amp, base;

    p = o->f8->anim;
    switch (*p) {
    case 0:
        func_80056A90(&m, 0.0f, 0.0f, 0.0f);
        break;
    case 1:
        a = t % 360;
        p++;
        amp = *p * 0.5f;
        p++;
        base = *p;
        p++;
        a = func_8007B5A8(a * 0.017452933f) * amp + (base + amp);
        b = func_8007B5A8(a * 0.017452933f);
        ax1.x = p[3];
        ax1.y = p[4];
        ax1.z = p[5];
        func_80058138(&m1, &ax1, b);
        func_80056A90(&m2, e->p[0] - p[0], e->p[1] - p[1], e->p[2] - p[2]);
        func_80056EA8(&m2, &m1, &m);
        func_80056ADC(&m, &m, p[0] - e->p[0], p[1] - e->p[1], p[2] - e->p[2]);
        break;
    case 2:
        a = t % 360;
        b = a + 90.0f;
        a = func_8007B5A8(a * 0.017452933f) * 5.0f;
        a = func_8007B5A8(a * 0.017452933f);
        p++;
        b = func_8007B5A8(b * 0.017452933f);
        b = b + b;
        b = func_8007B5A8(b * 0.017452933f);
        ax1.x = p[3];
        ax1.y = p[4];
        ax1.z = p[5];
        ax2.x = p[6];
        ax2.y = p[7];
        ax2.z = p[8];
        func_80058138(&m1, &ax1, a);
        func_80058138(&m3, &ax2, b);
        func_80056EA8(&m1, &m3, &m1);
        func_80056A90(&m2, e->p[0] - p[0], e->p[1] - p[1], e->p[2] - p[2]);
        func_80056EA8(&m2, &m1, &m);
        func_80056ADC(&m, &m, p[0] - e->p[0], p[1] - e->p[1], p[2] - e->p[2]);
        break;
    case 3:
        a = (t * 2) % 360;
        b = a + 90.0f;
        a = func_8007B5A8(a * 0.017452933f) * 4.0f;
        a = func_8007B5A8(a * 0.017452933f);
        p++;
        b = func_8007B5A8(b * 0.017452933f) * 10.0f;
        b = func_8007B5A8(b * 0.017452933f);
        ax1.x = p[3];
        ax1.y = p[4];
        ax1.z = p[5];
        ax2.x = p[6];
        ax2.y = p[7];
        ax2.z = p[8];
        func_80058138(&m1, &ax1, a);
        func_80058138(&m3, &ax2, b);
        func_80056EA8(&m1, &m3, &m1);
        b = t % 360;
        b = func_8007B5A8(b * 0.017452933f) * 20.0f;
        v.x = p[9];
        v.y = p[10];
        v.z = p[11];
        func_800567DC(&v.x, &v.y, &v.z);
        b = b - 10.0f;
        func_80056ADC(&m1, &m1, v.x *= b, v.y *= b, v.z *= b);
        func_80056A90(&m2, e->p[0] - p[0], e->p[1] - p[1], e->p[2] - p[2]);
        func_80056EA8(&m2, &m1, &m);
        func_80056ADC(&m, &m, p[0] - e->p[0], p[1] - e->p[1], p[2] - e->p[2]);
        break;
    case 99:
        a = (t * 2) % 360;
        b = a + 90.0f;
        a = func_8007B5A8(a * 0.017452933f) * 0.5f;
        a = func_8007B5A8(a * 0.017452933f);
        p++;
        b = func_8007B5A8(b * 0.017452933f) * 1.25f;
        b = func_8007B5A8(b * 0.017452933f);
        ax1.x = p[3];
        ax1.y = p[4];
        ax1.z = p[5];
        ax2.x = p[6];
        ax2.y = p[7];
        ax2.z = p[8];
        func_80058138(&m1, &ax1, a);
        func_80058138(&m3, &ax2, b);
        func_80056EA8(&m1, &m3, &m1);
        b = t % 360;
        b = func_8007B5A8(b * 0.017452933f) * 20.0f;
        v.x = p[9];
        v.y = p[10];
        v.z = p[11];
        b = b - 10.0f;
        func_800567DC(&v.x, &v.y, &v.z);
        func_80056ADC(&m1, &m1, v.x *= b, v.y *= b, v.z *= b);
        func_80056A90(&m2, e->p[0] - p[0], e->p[1] - p[1], e->p[2] - p[2]);
        func_80056EA8(&m2, &m1, &m);
        func_80056ADC(&m, &m, p[0] - e->p[0], p[1] - e->p[1], p[2] - e->p[2]);
        break;
    }
    func_80056ADC(&m, &m, e->p[0] - pl->x, e->p[1] - pl->y, e->p[2] - pl->z);
#ifdef TARGET_PC
    xg2_mtx_id(e, pl, 450);
#endif
    func_80057884(&m, dst);
}
