/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z; } V3;
typedef struct { u8 a[8]; u8 l[7][16]; } L7;
typedef struct { L7 lt[4]; u8 pad1E0[0x668 - 0x1E0]; } LS;
typedef struct { s32 type; u8 pad4[8]; f32 fC; u8 pad10[8]; s32 f18; u8 pad1C[0xA4 - 0x1C]; V3 pos; V3 dir; V3 up; u8 padC8[0x108 - 0xC8]; } EN;
typedef struct { EN e[7]; s32 f738; u8 pad73C[0x760 - 0x73C]; Gfx *P32 dl[4]; } ES;
typedef struct { f32 x, y, z; f32 ax, ay, az; u8 pad18[0xB0 - 0x18]; s32 r; } CAM;
extern Gfx *P32 D_80173CC0;
extern ES *P32 D_8016BE48;
extern LS D_80171078[];
extern s32 D_8017C118, D_80091E70, D_80091E74;
extern u8 *P32 D_8017C7F0;
extern u8 D_80093A98[], D_8015BCA8[], D_8015BBB0[];
extern u8 D_801602A8[];
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056ADC(f32 *a, f32 *b, f32 x, f32 y, f32 z);
void func_80057884(f32 *mf, s32 *m);
void func_80056E5C(MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
f32 func_8007B5A8(f32);
void func_8013EDDC(CAM *, EN *);
#define RAW(w0_, w1_) { Gfx *_g = D_80173CC0++; _g->w0 = (w0_); _g->w1 = (w1_); }

void func_8013F3BC(CAM * P32 cam) {
    s32 *gp140;
    u8 *gp131;
    LS *g40_3;
    MT m1;
    MT m2;
    MT m3;
    V3 p;
    EN *e;
    L7 *l;
    s32 i, k, a;
    u8 r, g, b;
    f32 s;
    f32 c32, c8th, c64, c191;

    RAW(0xE7000000, 0);
    RAW(0xE200001C, 0xC8103078);
    RAW(0xD9FFFFFF, 0x00020000);
    g40_3 = D_80171078;
    for (i = 0; i < 7; i++) {
        e = &D_8016BE48->e[i];
        if (e->type != 0 && !(e->fC <= 0.0f) && e->f18 == 0) {
            p.x = e->pos.x - cam->x;
            p.y = e->pos.y - cam->y;
            p.z = e->pos.z - cam->z;
            if (p.x * p.x + p.y * p.y + p.z * p.z < cam->r * cam->r) {
                func_80058294(&m1, e->dir.x, e->dir.y, e->dir.z, e->up.x, e->up.y, e->up.z);
                func_80056ADC(&m1, &m2, p.x, p.y, p.z);
                func_80057884(&m2, D_8017C7F0 + D_8017C118 * 128 + D_80091E70 * 64);
                RAW(0xDA380003, (u32)(D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64));
                RAW(0xDB020000, 168);
                l = &g40_3[i].lt[D_80091E70];
                RAW(0xDC08060A, (u32)l->l[0]);
                RAW(0xDC08090A, (u32)l->l[1]);
                RAW(0xDC080C0A, (u32)l->l[2]);
                RAW(0xDC080F0A, (u32)l->l[3]);
                RAW(0xDC08120A, (u32)l->l[4]);
                RAW(0xDC08150A, (u32)l->l[5]);
                RAW(0xDC08180A, (u32)l->l[6]);
                RAW(0xDC081B0A, (u32)l->a);
                switch (e->type) {
                case 1:
                case 2:
                case 3:
                    RAW(0xDE000000, (u32)D_8016BE48->dl[1]);
                    break;
                case 4:
                case 5:
                case 6:
                    RAW(0xDE000000, (u32)D_8016BE48->dl[2]);
                    break;
                case 7:
                case 8:
                case 9:
                    RAW(0xDE000000, (u32)D_8016BE48->dl[3]);
                    break;
                case 10:
                    RAW(0xDE000000, (u32)D_8016BE48->dl[0]);
                    break;
                case 11:
                case 12:
                    break;
                }
            }
        }
    }
    c32 = 32.0f;
    c64 = 64.0f;
    c8th = 0.125f;
    c191 = 191.0f;
    RAW(0xE7000000, 0);
    RAW(0xDE000000, (u32)D_80093A98);
    RAW(0xDE000000, (u32)D_8015BCA8);
    for (i = 0; i < 7; i++) {
        gp131 = D_801602A8;
        e = &D_8016BE48->e[i];
        if (e->fC <= 0.0f || e->f18 != 0) {
            continue;
        }
        k = D_8016BE48->f738 * 3;
        r = gp131[k % 18];
        g = gp131[(k + 1) % 18];
        b = gp131[(k + 2) % 18];
        do {
            a = 255;
        } while (0);
        switch (e->type) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            gp140 = &D_80091E74;
            p.x = e->pos.x - e->up.x * c32;
            p.y = e->pos.y - e->up.y * c32;
            p.z = e->pos.z - e->up.z * c32;
            a = func_8007B5A8((*gp140) * c8th + i) * c64 + c191;
            s = 3.0f;
            break;
        case 10:
            s = 8.0f;
            r = 0;
            p.x = e->pos.x;
            g = 96;
            p.y = e->pos.y;
            b = 255;
            p.z = e->pos.z;
            break;
        case 11:
        case 12:
            func_8013EDDC(cam, e);
            continue;
        case 0:
        default:
            continue;
        }
        p.x -= cam->x;
        p.y -= cam->y;
        p.z -= cam->z;
        if (p.x * p.x + p.y * p.y + p.z * p.z < cam->r * cam->r) {
            do {
                func_80056E5C(&m1, s, s, s);
                func_80058294(&m2, cam->x - cam->ax, cam->y - cam->ay, cam->z - cam->az, p.x, p.y, p.z);
            } while (0);
            func_80056EA8(&m1, &m2, &m3);
            func_80056ADC(&m3, &m1, p.x, p.y, p.z);
            func_80057884(&m1, D_8017C7F0 + D_8017C118 * 128 + D_80091E70 * 64);
            RAW(0xDA380003, (u32)(D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64));
            RAW(0xFA000000, (r << 24) | (g << 16) | (b << 8) | (a & 0xFF));
            RAW(0xDE000000, (u32)D_8015BBB0);
            RAW(0xE7000000, 0);
        }
    }
}
