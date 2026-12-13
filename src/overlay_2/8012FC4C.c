typedef struct { f32 x, y, z; } V3;
typedef struct { s16 f0; s16 idx; s16 h[2]; V3 p[2]; V3 q[2]; V3 n[2]; V3 t[2]; V3 r0; f32 f74; f32 f78; f32 f7C; s32 f80; s32 f84; } PS;
typedef struct {
    u8 pad0[0xC]; V3 fC; u8 pad18[0x24 - 0x18]; s32 f24[2]; u8 f2C[4]; V3 f30; u8 pad3C[0x40 - 0x3C]; V3 f40;
    u8 pad4C[0x58 - 0x4C]; PS ps; V3 fE0; V3 fEC; V3 fF8; f32 f104; f32 f108; f32 f10C; s32 f110; s32 f114;
    s32 f118; s32 f11C; s32 f120; s32 f124; s32 f128; s32 f12C; u8 pad130[0x134 - 0x130]; f32 f134; s32 f138;
    u8 pad13C[0x140 - 0x13C]; u8 f140[4]; u8 f144[4]; f32 f148; f32 f14C; s32 f150; s32 f154; s32 f158;
} TL;
extern s32 D_8017CC58;
void func_800F1604(PS *, V3 *, V3 *);
s16 func_80058940(s32);
s16 func_8007B768(PC_DECL_AS(u16, s32));
s16 func_80079F28(PC_DECL_AS(u16, s32));
void func_80056788(f32 *, f32 *, f32 *);
f32 func_80058A00(f32, f32, f32);
void func_800EED20(s32 *);

void func_8012FC4C(TL * P32 o) {
    V3 a;
    V3 b;
    V3 v;
    s32 flag, k;
    f32 s, c, sp, t;
    u8 *pc;

    flag = 1;
    if (o->f114 != 0) {
        o->f114--;
        flag = 0;
    } else if (o->f110 != 0) {
        o->f114 = o->f110;
    }
    if (o->f108 != 0.0f && o->f10C != 0.0f) {
        sp = o->f10C * o->f138;
        o->fC.x += o->ps.n[o->ps.idx].x * sp;
        o->fC.y += o->ps.n[o->ps.idx].y * sp;
        o->fC.z += o->ps.n[o->ps.idx].z * sp;
        o->f134 += o->f10C;
        if (o->f108 <= o->f134) {
            if (o->f158 & 0x20) {
                if (o->f138 == -1) {
                    o->f134 = 0.0f;
                    o->fC.x = o->fE0.x;
                    o->fC.y = o->fE0.y;
                    o->fC.z = o->fE0.z;
                } else {
                    o->f134 = o->f108 - o->f134;
                }
                o->f138 = -o->f138;
            } else {
                o->f134 = 0.0f;
                o->fC.x = o->fE0.x;
                o->fC.y = o->fE0.y;
                o->fC.z = o->fE0.z;
            }
        }
        func_800F1604(&o->ps, &o->fC, &a);
    }
    o->f128 = (o->f128 + o->f12C * D_8017CC58) & 0xFFFF;
    if (o->f158 & 1) {
        if (o->f11C > 0) {
            o->f11C -= D_8017CC58;
        } else if (o->f118 == 1) {
            if (o->f158 & 2) {
                o->f11C = func_80058940(30) + 4;
            } else {
                o->f11C = o->f120;
            }
            o->f118 = 0;
        } else {
            if (o->f158 & 2) {
                o->f11C = func_80058940(30) + 4;
            } else {
                o->f11C = o->f124;
            }
            o->f118 = 1;
        }
    }
    if (o->f12C != 0) {
        s = func_8007B768(PC_NUM_AS(u16, o->f128));
        c = func_80079F28(PC_NUM_AS(u16, o->f128));
        v.x = (o->fEC.x * c + o->fF8.x * s) * 3.0517578e-05f;
        v.y = (o->fEC.y * c + o->fF8.y * s) * 3.0517578e-05f;
        v.z = (o->fEC.z * c + o->fF8.z * s) * 3.0517578e-05f;
        func_80056788(&v.x, &v.y, &v.z);
        if (o->f158 & 0x80) {
            v.x *= o->f104;
            v.y *= o->f104;
            v.z *= o->f104;
        }
        o->f40.x = -v.x;
        o->f40.y = -v.y;
        o->f40.z = -v.z;
    }
    if (o->f10C != 0.0f && flag != 0) {
        a.x = -o->ps.q[o->ps.idx].x;
        a.y = -o->ps.q[o->ps.idx].y;
        a.z = -o->ps.q[o->ps.idx].z;
        func_80056788(&a.x, &a.y, &a.z);
        b.x = a.x * o->f104;
        b.y = a.y * o->f104;
        b.z = a.z * o->f104;
        s = func_8007B768(PC_NUM_AS(u16, o->f128));
        c = func_80079F28(PC_NUM_AS(u16, o->f128));
        v.x = (o->ps.t[o->ps.idx].x * s + a.x * c) * 3.0517578e-05f;
        v.y = (o->ps.t[o->ps.idx].y * s + a.y * c) * 3.0517578e-05f;
        v.z = (o->ps.t[o->ps.idx].z * s + a.z * c) * 3.0517578e-05f;
        func_80056788(&v.x, &v.y, &v.z);
        v.x *= o->f104;
        v.y *= o->f104;
        v.z *= o->f104;
        o->f40.x = -v.x;
        o->f40.y = -v.y;
        o->f40.z = -v.z;
        o->fC.x = o->ps.p[o->ps.idx].x + b.x + v.x;
        o->fC.y = o->ps.p[o->ps.idx].y + b.y + v.y;
        o->fC.z = o->ps.p[o->ps.idx].z + b.z + v.z;
        o->f30.x = o->fC.x;
        o->f30.y = o->fC.y;
        o->f30.z = o->fC.z;
    }
    if (o->f158 & 4) {
        if (o->f150 == 0) {
            o->f154 = o->f154 + o->f148 * D_8017CC58;
            if (o->f154 > 4096) {
                o->f154 = 4096;
                o->f150 = 1;
                if (o->f158 & 8) {
                    o->f148 = func_80058940(200) * 68 + 2;
                }
            }
        } else {
            o->f154 = o->f154 - o->f14C * D_8017CC58;
            if (o->f154 < 0) {
                o->f154 = 0;
                o->f150 = 0;
                if (o->f158 & 8) {
                    o->f14C = func_80058940(200) * 68 + 2;
                }
            }
        }
        t = func_80058A00(o->f140[0], o->f144[0], o->f154);
        pc = &o->f2C[0];
        *pc = t;
        t = func_80058A00(o->f140[1], o->f144[1], o->f154);
        pc = &o->f2C[1];
        *pc = t;
        t = func_80058A00(o->f140[2], o->f144[2], o->f154);
        pc = &o->f2C[2];
        *pc = t;
    }
    if (o->f118 != 1) {
        func_800EED20(o->f24);
    }
}
