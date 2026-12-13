typedef struct { f32 x, y, z; u8 padC[4]; u16 rot, rs; u16 n; u16 t; u8 st; u8 a; u16 f1A; } PE;
typedef struct { u8 pad0[0x24]; PE e[8]; u8 pad104[0x10]; f32 vx, vy, vz; u8 pad120[0x14]; f32 w; u16 f138, f13A; } PS;
typedef struct { f32 x, y, z; } V3;
extern s32 D_8017CC58;
extern V3 D_8018D3D8;
s16 func_80058940(s32);
u8 func_800589DC(s32, s32, s32);

void func_8009CC90(PS * P32 o) {
    s32 j, i;
    PE *e;

    for (j = 0; j < D_8017CC58; j++) {
        for (i = 0; i < 8; i++) {
            e = &o->e[i];
            switch (e->st) {
            case 0:
                if (--e->t == 0) {
                    e->f1A = 0;
                    e->a = 0;
                    e->t = 0;
                    e->st = 1;
                    e->rs = func_80058940(100) + 100;
                    if (func_80058940(2)) {
                        e->rs = -e->rs;
                    }
                }
                break;
            case 1:
                e->x += o->vx;
                e->y += o->vy;
                e->z += o->vz;
                e->a = func_800589DC(0, 255, e->t);
                e->t += 128;
                if (e->t == 4096) {
                    e->st = 2;
                    e->a = 255;
                    e->t = 32;
                }
                break;
            case 2:
                e->x += o->vx;
                e->y += o->vy;
                e->z += o->vz;
                e->n++;
                if (--e->t == 0) {
                    e->t = 0;
                    e->st = 3;
                }
                if (o->w > 0.0f) {
                    e->x += D_8018D3D8.x * o->w;
                    e->y += D_8018D3D8.y * o->w;
                    e->z += D_8018D3D8.z * o->w;
                }
                break;
            case 3:
                e->x += o->vx;
                e->y += o->vy;
                e->z += o->vz;
                e->n++;
                if (o->w > 0.0f) {
                    e->x += D_8018D3D8.x * o->w;
                    e->y += D_8018D3D8.y * o->w;
                    e->z += D_8018D3D8.z * o->w;
                }
                if (e->t > 3072) {
                    e->a = func_800589DC(0, 255, (4096 - e->t) * 4);
                }
                e->f1A += 20;
                if ((e->t += 20) >= 4096) {
                    e->t = 1;
                    e->st = 0;
                    e->x = 0.0f;
                    e->y = 0.0f;
                    e->z = 0.0f;
                    e->n = 100;
                }
                break;
            }
            e->rot -= e->rs;
        }
        o->f138 = (o->f138 + 1) & 0x3FFF;
        o->f13A = (o->f13A + 2) & 0x3FFF;
    }
}
