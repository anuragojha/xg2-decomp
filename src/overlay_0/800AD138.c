/* CC_FLAGS: -fforce-addr */
typedef struct { u8 pad[16]; Vec3f v10; Vec3f v1C; u8 pad28[24]; Vec3f v40; u8 pad4C[0x3E4]; s32 f430; } GH;
typedef struct { s32 f0; u8 pad4[20]; Vec3f pos, dir, up; f32 f3C; } CS;
typedef struct { u8 pad[28]; Vec3f pos, dir, up; f32 f40; u8 pad44[0x7C]; s32 fC0; } CQ;
typedef struct { s32 next; u8 pad4[4]; u8 r, g, b; u8 padB; Vec3f pos; f32 f18; u8 pad1C[16]; s32 f2C; } SN;
typedef struct { u8 pad[4]; s32 f4; } CF;
extern s32 D_80184580, D_8017CC58, D_8018DB48, D_8018DB38, D_8018DB2C, D_8018DB30;
extern s32 D_8018DBB8, D_8018DBBC, D_8018DBC0, D_80091E74;
extern s16 (*P32 D_8018DBB4)[2];
extern Vec3f D_8018DB50, D_8018DB60, D_8018DB70;
extern GH D_80170880;
extern CS D_8018D9E0, D_8018D890;
extern CQ *P32 D_8018D884;
extern CF *P32 D_8018D880;
extern SN D_8018DB80;
void func_800AC56C(s32, Vec3f *, Vec3f *, Vec3f *);
void func_800EED20(SN *);
s32 func_800F3840(f32 *, Vec3f *, void *, Vec3f *);

#define LERP(f) D_8018D9E0.f = D_8018D890.f * (8 - D_8018DB38) * 0.125f + D_8018D884->f * D_8018DB38 * 0.125f

void func_800AD138(void) {
    s32 t;
    Vec3f *gp41;
    Vec3f a, b, c;
    u8 buf[16];
    s32 i, k, n, v, w, lim;

    if (D_80184580 != 1) {
        return;
    }
    for (i = 0; i < D_8017CC58; i++) {
        t = (D_8018DB48 * (D_8017CC58 - i - 1) + D_80170880.f430 * (i + 1)) / D_8017CC58;
        k = D_8017CC58 - i - 1;
        a.x = (D_8018DB50.x * k + D_80170880.v1C.x * (i + 1)) / D_8017CC58;
        a.y = (D_8018DB50.y * k + D_80170880.v1C.y * (i + 1)) / D_8017CC58;
        a.z = (D_8018DB50.z * k + D_80170880.v1C.z * (i + 1)) / D_8017CC58;
        b.x = (D_8018DB60.x * k + D_80170880.v10.x * (i + 1)) / D_8017CC58;
        b.y = (D_8018DB60.y * k + D_80170880.v10.y * (i + 1)) / D_8017CC58;
        b.z = (D_8018DB60.z * k + D_80170880.v10.z * (i + 1)) / D_8017CC58;
        c.x = (D_8018DB70.x * k + D_80170880.v40.x * (i + 1)) / D_8017CC58;
        c.y = (D_8018DB70.y * k + D_80170880.v40.y * (i + 1)) / D_8017CC58;
        c.z = (D_8018DB70.z * k + D_80170880.v40.z * (i + 1)) / D_8017CC58;
        func_800AC56C(t, &a, &b, &c);
    }
    D_8018DB48 = D_80170880.f430;
    D_8018DB50 = D_80170880.v1C;
    D_8018DB60 = D_80170880.v10;
    D_8018DB70 = D_80170880.v40;
    if (D_8018D9E0.f0 != 0) {
        LERP(pos.x);
        LERP(pos.y);
        LERP(pos.z);
        LERP(dir.x);
        LERP(dir.y);
        LERP(dir.z);
        LERP(up.x);
        LERP(up.y);
        LERP(up.z);
        D_8018DB80.r = 100;
        D_8018DB80.g = 200;
        D_8018DB80.b = 255;
        D_8018DB80.pos = D_8018D9E0.pos;
        D_8018DB80.f18 = 1000000.0f;
        D_8018DB80.f2C = 0;
        func_800EED20(&D_8018DB80);
        func_800F3840(&D_8018D884->f40, &D_8018D9E0.pos, buf, &D_8018D9E0.dir);
    }
    if (D_8018D880->f4 != 0) {
        v = D_80170880.f430;
        lim = (v & 0xFFFF) / 4;
        i = D_8018DBBC;
        if (i < lim) {
            if ((v >> 16) == D_8018DB2C) {
                for (i++; i <= lim; i++) {
                    k = D_80091E74 - D_8018DBB8;
                    if (k > 32767) {
                        k = 32767;
                    }
                    D_8018DBB4[i][0] = k;
                }
                D_8018DBBC = lim;
            }
        }
    }
    if (D_8018D9E0.f0 != 0) {
        v = D_8018D884->fC0;
        lim = (v & 0xFFFF) / 4;
        i = D_8018DBC0;
        if (i < lim) {
            if ((v >> 16) == D_8018DB30) {
                for (i++; i <= lim; i++) {
                    k = D_80091E74 - D_8018DBB8;
                    if (k > 32767) {
                        k = 32767;
                    }
                    D_8018DBB4[i][1] = k;
                }
                D_8018DBC0 = lim;
            }
        }
    }
}
