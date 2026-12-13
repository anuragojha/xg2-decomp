typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[4][4]; } MT;
typedef struct { s16 f0; s16 idx; s16 h[2]; V3 p[2]; V3 q[2]; V3 n[2]; V3 t[2]; V3 r0; f32 f74; f32 f78; f32 f7C; s32 f80; s32 f84; } PS;
typedef struct { V3 n; u8 padC[0x18 - 0xC]; s32 f18; u8 pad1C[0x38 - 0x1C]; } CL;
typedef struct RC { u8 pad0[0x654]; struct RC *P32 f654; } RC;
typedef struct { u8 pad0[0x298]; V3 pos; u8 pad2A4[0x2B0 - 0x2A4]; void *P32 f2B0; u8 pad2B4[0x2BC - 0x2B4]; s32 f2BC; } OB;
typedef struct {
    u8 pad0[0x108];
    s32 f108[2];
    u8 f110[4];
    V3 f114;
    u8 pad120[4];
    V3 f124;
    u8 pad130[0x13C - 0x130];
    PS ps;
    MT f1C4;
    V3 f204;
    f32 f210[3];
    V3 f21C;
    f32 f228;
    f32 f22C;
    f32 f230;
    f32 f234;
    f32 f238;
    f32 f23C;
    f32 f240;
    s32 f244;
    s32 f248;
    s32 f24C;
    s32 f250;
} WP;
extern s32 D_8017CC58, D_80091E74, D_8014D7F8;
void func_800FFC78(OB *);
void func_80100DD8(s32, V3 *, V3 *, V3 *);
void func_80056788(f32 *, f32 *, f32 *);
void func_800F1604(PS *, V3 *, V3 *);
void func_800FDA98(V3 *, V3 *, s32, CL *);
s16 func_80058940(s32);
void func_8005DF20(f32, f32, f32, f32, f32, f32, s32, s32, f32, s32);
RC *P32 func_800F7FA8(PC_DECL_AS(u16, s32));
RC *P32 func_800F7FC8(PC_DECL_AS(u16, s32));
s32 func_8010DE08(RC *, V3 *, f32, f32);
void func_800EED20(s32 *);
void func_800FFAFC(OB *);
void func_80056E5C(MT *, f32, f32, f32);
void func_80056A18(MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);

void func_800FFCB8(WP * P32 w) {
    CL col;
    V3 old;
    V3 d;
    V3 e;
    MT ms;
    MT mr;
    OB *o;
    RC *p;
    s32 i, n, flag;
    f32 dt;
    f32 rs, rz;
    f32 *np;

    o = (OB *)w;
    if (w->f244 <= 0) {
        func_80100DD8(0, &o->pos, &w->f21C, &w->ps.q[w->ps.idx]);
        o->f2B0 = func_800FFC78;
        return;
    }
    w->f244 -= D_8017CC58;
    old = o->pos;
    d = w->ps.q[w->ps.idx];
    func_80056788(&d.x, &d.y, &d.z);
    d.x *= 0.5f;
    d.y *= 0.5f;
    d.z *= 0.5f;
    for (i = 0; i < D_8017CC58; i++) {
        o->pos.x += w->f21C.x;
        o->pos.y += w->f21C.y;
        o->pos.z += w->f21C.z;
        w->f21C.x += d.x;
        w->f21C.y += d.y;
        w->f21C.z += d.z;
    }
    func_800F1604(&w->ps, &o->pos, &d);
    func_800FDA98(&old, &o->pos, w->f240 * 9.0f, &col);
    if (col.n.x != 0.0f || col.n.y != 0.0f || col.n.z != 0.0f) {
        w->f248 = 0;
        switch (col.f18) {
        case 0:
            d.x = -d.x;
            d.y = -d.y;
            d.z = -d.z;
            func_80056788(&d.x, &d.y, &d.z);
            e.x = o->pos.x - w->f204.x;
            e.y = o->pos.y - w->f204.y;
            e.z = o->pos.z - w->f204.z;
            np = w->f210;
            dt = e.x * np[0] + e.y * np[1] + e.z * np[2];
            if (dt > 384.0f) {
                rs = -0.5f;
            } else if (dt < -384.0f) {
                rs = 0.5f;
            } else {
                rs = func_80058940(100) - 50;
                rs *= 0.01f;
            }
            rz = func_80058940(100) - 50;
            rz *= 0.02f;
            d.x += w->ps.n[w->ps.idx].x * rs + w->ps.t[w->ps.idx].x * rz;
            d.y += w->ps.n[w->ps.idx].y * rs + w->ps.t[w->ps.idx].y * rz;
            d.z += w->ps.n[w->ps.idx].z * rs + w->ps.t[w->ps.idx].z * rz;
            w->f234 = rz * 20.0f;
            w->f23C = rs * 20.0f;
            break;
        case 15:
            w->f244 = 0;
            break;
        default:
            d = col.n;
            break;
        }
        func_80056788(&d.x, &d.y, &d.z);
        w->f21C.x = d.x * 10.0f;
        w->f21C.y = d.y * 10.0f;
        w->f21C.z = d.z * 10.0f;
        w->f24C = 15;
        w->f110[0] = 255;
        w->f110[1] = 255;
        w->f110[2] = 255;
        w->f114.x = o->pos.x;
        w->f114.y = o->pos.y;
        w->f114.z = o->pos.z;
        w->f124.x = -d.x;
        w->f124.y = -d.y;
        w->f124.z = -d.z;
        if (D_8014D7F8 > D_80091E74 || D_8014D7F8 < D_80091E74 - 7) {
            func_8005DF20(o->pos.x, o->pos.y, o->pos.z, w->f21C.x, w->f21C.y, w->f21C.z, 53, 0, func_80058940(256) * 0.00039062500f + 1.25f, 0x10000);
            D_8014D7F8 = D_80091E74;
        }
    } else {
        if (w->f248 != 0) {
            w->f204 = w->ps.p[w->ps.idx];
        } else {
            e.x = o->pos.x - w->f204.x;
            e.y = o->pos.y - w->f204.y;
            e.z = o->pos.z - w->f204.z;
            dt = e.x * e.x + e.y * e.y + e.z * e.z;
            if (dt > 4194304.0f) {
                w->f244 = 0;
            }
        }
    }
    w->f228 += w->f234;
    w->f230 += w->f23C;
    if (w->f240 < 4.0f) {
        w->f240 = w->f240 + D_8017CC58 * 0.05f;
    }
    if (w->f250 == 0) {
        flag = 1;
        p = func_800F7FA8(PC_NUM_AS(u16, w->ps.f80));
        if (p == 0) {
            flag = 0;
            p = func_800F7FC8(PC_NUM_AS(u16, w->ps.f80));
            if (p == 0) {
                goto skip;
            }
        }
        while (p != 0) {
                if (func_8010DE08(p, &o->pos, 40.0f, 10.0f) != 0) {
                    func_80100DD8(0, &o->pos, &w->f21C, &w->ps.q[w->ps.idx]);
                    o->f2B0 = func_800FFC78;
                    return;
                }
            p = p->f654;
            if (p == 0 && flag != 0) {
                flag--;
                p = func_800F7FC8(PC_NUM_AS(u16, w->ps.f80));
            }
        }
    } else {
        w->f250 -= D_8017CC58;
        if (w->f250 < 0) {
            w->f250 = 0;
        }
    }
skip:
    if (w->f24C > 0) {
        w->f24C -= D_8017CC58;
        w->f110[0] -= 16;
        w->f110[1] -= 16;
        w->f110[2] -= 16;
        func_800EED20(w->f108);
    }
    func_800FFAFC(o);
    if (o->f2BC == 0) {
        return;
    }
    func_80056E5C(&ms, w->f240, w->f240, w->f240);
    func_80056A18(&mr, w->f228, 0.0f, w->f230);
    func_80056EA8(&ms, &mr, &w->f1C4);
}
