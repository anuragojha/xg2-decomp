typedef struct { f32 x, y, z; } V3;
typedef struct { V3 pos; u8 pad[0x648 - 0xC]; f32 f648; } VH;
typedef struct { u8 pad[0xD0]; VH *P32 veh; u8 pad1[0x1CE - 0xD4]; u16 f1CE; u8 pad2[0x228 - 0x1D0]; } PL;
typedef struct { u8 pad[0xC]; V3 pos; u8 pad1[0x24 - 0x18]; s32 type; f32 f28, f2C; u8 f30; u8 pad2[3]; V3 ax[3]; f32 ext[3]; s32 handle; } E;
extern s32 D_8017C950, D_80092844;
typedef struct { u8 pad[5856]; s32 sub; } GS;
extern GS D_80182EA8;
extern PL D_80090EA0[];
extern s32 D_801604B0[];
void func_8005CE14(s32);
s32 func_8005CE68(s32, s32, s32, s32);
s32 func_8005CCE0(s32, f32, s32, s32, s32);
void func_8005CD90(s32, f32, s32, s32, s32);
void func_8005D9BC(f32, f32, f32, f32, f32, f32, f32 *, s32 *, s32 *, s32 *, s32);
s32 func_8005E45C(f32, f32, f32, s32 *, s32 *);

void func_80146E44(E * P32 e) {
    f32 t[3];
    V3 p;
    V3 d;
    f32 freq;
    s32 tmp;
    s32 a;
    s32 vol;
    s32 b;
    s32 i, j, s, lo, hi;
    f32 k;

    vol = 0;
    for (i = 0; i < D_8017C950; i++) {
        if (D_80090EA0[i].veh == 0) {
            continue;
        }
        if (e->type < 100) {
            j = 0;
            d.x = D_80090EA0[i].veh->pos.x - e->pos.x;
            d.y = D_80090EA0[i].veh->pos.y - e->pos.y;
            d.z = D_80090EA0[i].veh->pos.z - e->pos.z;
            for (; j < 3; j++) {
                t[j] = d.x * (&e->ax[j])->x + d.y * (&e->ax[j])->y + d.z * (&e->ax[j])->z;
                if (t[j] < 0.0f) {
                    break;
                }
                if (e->ext[j] < t[j]) {
                    break;
                }
            }
            if (j >= 3) {
                break;
            }
        } else {
            lo = 0;
            s = D_80090EA0[i].f1CE;
            hi = 0;
            switch (D_80182EA8.sub) {
            case 0:
            case 3:
                lo = 20800;
                hi = 33200;
                break;
            case 1:
            case 4:
                lo = 19000;
                hi = 35800;
                break;
            case 2:
            case 5:
                lo = 15000;
                hi = 28200;
                break;
            }
            if (s >= lo && s < hi) {
                if (s < lo + 500) {
                    vol = ((s - lo) << 16) / 500;
                } else if (hi - 500 < s) {
                    vol = ((hi - s) << 16) / 500;
                } else {
                    vol = 0x10000;
                }
                break;
            }
        }
    }
    if (i >= D_8017C950) {
        if (e->handle != 0) {
            func_8005CE14(e->handle);
            e->handle = 0;
        }
        return;
    }
    {
        if (e->type < 100) {
            p = e->pos;
            for (j = 0; j < 3; j++) {
                p.x += e->ax[j].x * e->ext[j] * 0.5f;
                p.y += e->ax[j].y * e->ext[j] * 0.5f;
                p.z += e->ax[j].z * e->ext[j] * 0.5f;
                t[j] = t[j] / e->ext[j] * 2.0f - 1.0f;
                if (t[j] < 0.0f) {
                    t[j] = -t[j];
                }
                t[j] = 1.0f - t[j];
                t[j] = t[j] * (e->f2C * 16.0f + 1.0f);
                if (1.0f < t[j]) {
                    t[j] = 1.0f;
                }
            }
            a = 64;
            b = 0;
            freq = 1.0f;
            vol = t[0] * (k = t[1] * 65536.0f) * t[2] * e->f28;
            if (e->f30 != 0) {
                func_8005D9BC(p.x, p.y, p.z, 0.0f, 0.0f, 0.0f, &freq, &tmp, &a, &tmp, 0);
                freq = freq * 0.2f + 0.8f;
            }
            func_8005E45C(p.x, p.y, p.z, &vol, &b);
        } else {
            a = 64;
            b = 48;
            freq = 1.0f;
            vol = vol * e->f28 * (1.0f - D_80090EA0[i].veh->f648);
        }
        if (e->handle == 0) {
            if (D_80092844 < 20) {
                e->handle = func_8005CCE0(e->type < 100 ? D_801604B0[e->type] : 87, freq, vol, a, b);
            }
        } else if (func_8005CE68(e->handle, 0, 0, 0) != 0) {
            func_8005CD90(e->handle, freq, vol, a, b);
        } else {
            e->handle = 0;
        }
    }
}
