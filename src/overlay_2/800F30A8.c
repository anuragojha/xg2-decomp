typedef struct { s32 f0, f4, f8; } PI;
typedef struct { u8 pad[0x16F8]; PI *P32 ptr[8]; } GS;
typedef struct {
    u8 pad[12];
    s32 *P32 fC;
    u8 pad10[264];
    Vec3f f118;
    u8 pad124[12];
    s32 f130;
    u8 pad134[28];
    Vec3f f150;
    u8 pad15C[12];
    s32 f168;
    u8 pad16C[788];
    s32 f480;
    u8 pad484[52];
    s32 f4B8;
    u8 pad4BC[40];
    s32 f4E4;
    u8 pad4E8[120];
    s32 f560;
} OB;
extern GS D_80182EA8;
extern s32 D_80091E74, D_80173C28;
extern u8 D_80092B38[];
f32 sqrtf(f32);
s16 func_80058940(s32);
void func_8005E04C(OB *, s32, f32, s32);
void func_800732D8(OB *, s32, s32);

#define MINF(a, b) ((a) <= (b) ? (a) : (b))
#define VOL(x) (MINF(x, 65536.0f) <= 0.0f ? 0 : MINF(x, 65536.0f))
#define RUM(x) (MINF(x, 32.0f) <= 1.0f ? 1 : MINF(x, 32.0f))

void func_800F30A8(OB * P32 o) {
    f32 s, t, pitch;
    s32 vol, snd;

    s = sqrtf(o->f150.x * o->f150.x + o->f150.y * o->f150.y + o->f150.z * o->f150.z);
    if (s > 64.0f) {
        s = 64.0f;
    }
    if (o->f168 == 0 && o->f480 == -1) {
        vol = VOL((s - 8.0f) * 8192.0f);
        pitch = func_80058940(256) * 0.00078125f + 0.9f;
        if (*o->fC == 0) {
            if (s > 16.0f && o->f4E4 < D_80091E74 - 20) {
                if (D_80092B38[D_80182EA8.ptr[o->f560]->f8 % 13]) {
                    func_8005E04C(o, 46, pitch, vol);
                } else {
                    func_8005E04C(o, 47, pitch, vol);
                }
                o->f4E4 = D_80091E74;
            }
        } else if (s > 40.0f) {
            func_8005E04C(o, 12, pitch, vol);
        } else if (s > 8.0f) {
            func_8005E04C(o, 13, pitch, vol);
        }
        if (o->f560 < D_80173C28 && s > 16.0f) {
            func_800732D8(o, RUM(s * 0.5f), 0);
        }
    }
    if ((o->f168 == 1 || o->f168 == 14) && o->f480 != 1 && o->f480 != 14) {
        if (o->f4E4 < D_80091E74 - 20) {
            vol = VOL((s - 8.0f) * 8192.0f);
            pitch = func_80058940(256) * 0.00078125f + 0.9f;
            if (*o->fC == 0) {
                if (s > 16.0f) {
                    if (D_80092B38[D_80182EA8.ptr[o->f560]->f8 % 13]) {
                        func_8005E04C(o, 42, pitch, vol);
                    } else {
                        func_8005E04C(o, 43, pitch, vol);
                    }
                }
            } else if (s > 40.0f) {
                func_8005E04C(o, 29, pitch, vol);
            } else if (s > 8.0f) {
                func_8005E04C(o, 30, pitch, vol);
            }
            o->f4E4 = D_80091E74;
        }
        if (o->f560 < D_80173C28 && s > 16.0f) {
            func_800732D8(o, RUM(s), 0);
        }
    }
    s = sqrtf(o->f118.x * o->f118.x + o->f118.y * o->f118.y + o->f118.z * o->f118.z);
    if (s > 64.0f) {
        s = 64.0f;
    }
    if (o->f130 == 0 && o->f4B8 == -1 && *o->fC != 0) {
        vol = VOL((s - 8.0f) * 8192.0f);
        pitch = func_80058940(256) * 0.00078125f + 0.9f;
        if (s > 40.0f) {
            func_8005E04C(o, 12, pitch, vol);
        } else if (s > 8.0f) {
            func_8005E04C(o, 13, pitch, vol);
        }
    }
}
