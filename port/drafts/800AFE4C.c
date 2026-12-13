typedef struct { s16 x, y, z, w; } QT;
typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MX;

void func_800AFE4C(QT * P32 q, MX * P32 o) {
    s32 x, y, z, w, xx, yy, zz, a, b;

    x = q->x;
    xx = (x * x) >> 12;
    y = q->y;
    yy = (y * y) >> 12;
    z = q->z;
    zz = (z * z) >> 12;
    o->m[2][2] = 4096 - (xx + yy) * 2;
    o->m[0][0] = 4096 - (zz + yy) * 2;
    o->m[1][1] = 4096 - (xx + zz) * 2;
    o->t[0] = 0;
    zz = q->w;
    o->t[2] = 0;
    o->t[1] = 0;
    b = (zz * z) >> 12;
    a = (x * y) >> 12;
    o->m[0][1] = (a - b) * 2;
    o->m[1][0] = (a + b) * 2;
    a = (z * x) >> 12;
    xx = (zz * y) >> 12;
    o->m[2][0] = (a - xx) * 2;
    o->m[0][2] = (a + xx) * 2;
    b = (zz * x) >> 12;
    yy = (y * z) >> 12;
    o->m[1][2] = (yy - b) * 2;
    o->m[2][1] = (yy + b) * 2;
}