typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[4][4]; } MT;
typedef struct { s16 f0; s16 idx; s16 h[2]; V3 p[2]; V3 q[2]; V3 n[2]; V3 t[2]; V3 r[2]; s32 f80; s32 f84; } PS;
typedef struct { s32 w[66]; } B264;
typedef struct { u8 pad0[0xAC]; s32 fAC; s32 fB0; } SN;
typedef struct {
    V3 f0; u8 padC[4]; V3 f10; V3 f1C; V3 f28; V3 f34; V3 f40; u8 pad4C[0xB8 - 0x4C];
    V3 fB8; V3 fC4; V3 fD0; V3 fDC; V3 fE8; V3 fF4; u8 pad100[0x10C - 0x100]; f32 f10C;
    u8 pad110[0x190 - 0x110]; B264 f190; V3 pos; u8 pad2A4[0x2A8 - 0x2A4]; s32 f2A8;
    u8 pad2AC[0x3B0 - 0x2AC]; PS ps; u8 pad438[0x43C - 0x438]; SN *P32 f43C;
    u8 pad440[0x518 - 0x440]; V3 f518; V3 f524; V3 f530; V3 f53C; u8 pad548[0x558 - 0x548]; s32 f558;
    u8 pad55C[0x568 - 0x55C]; void *P32 f568; s32 f56C; u8 pad570[0x588 - 0x570]; s32 f588; u8 pad58C[0x598 - 0x58C]; s32 f598;
} RC;
typedef struct { u8 pad0[0x298]; V3 pos; u8 pad2A4[0x2B0 - 0x2A4]; void *P32 f2B0; u8 pad2B4[0x2BC - 0x2B4]; s32 f2BC; } OB;
typedef struct { PS ps; B264 f88; V3 f190; MT f19C; u8 pad1DC[0x20C - 0x1DC]; V3 f20C[4]; RC *P32 f23C; f32 f240; f32 f244; s32 f248[4]; s32 f258; s32 f25C; s32 f260; } WP;
extern s32 D_8017CC58;
void func_800FFC78(OB *);
s32 func_800F1604(PS *, V3 *, V3 *);
void func_80056788(f32 *x, f32 *y, f32 *z);
void func_8005E004(u8 *a0, s32 a1);
void func_80097F10(void *, s32);
f32 func_80058A00(f32 a, f32 b, f32 t);
void func_800FFAFC(OB *);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056E5C(MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
s16 func_8007B768(PC_DECL_AS(u16, s32));
s16 func_80079F28(PC_DECL_AS(u16, s32));

void func_80127918(OB * P32 o) {
    V3 t;
    MT m;
    V3 A[4] = { { 0.0f, 1.0f, 0.0f }, { 0.577f, 0.577f, 0.577f }, { 1.0f, 0.0f, 0.0f }, { 0.577f, -0.577f, 0.577f } };
    V3 B[4] = { { 0.0f, 0.0f, 1.0f }, { 0.577f, 0.577f, -0.577f }, { 0.0f, 1.0f, 0.0f }, { 0.577f, -0.577f, -0.577f } };
    WP *w;
    RC *r;
    s32 i;
    s32 n;
    f32 c, s;

    do {
        do {
            w = (WP *)o;
        } while (0);
        r = w->f23C;
        func_800F1604(&w->ps, &o->pos, &t);
        o->pos = w->ps.p[w->ps.idx];
        w->f244 += D_8017CC58 * 68.26667f;
        r->f190 = w->f88;
        r->pos = w->f190;
        r->f2A8 -= (s32)((r->ps.f80 & 0xFFFF0000) - (w->ps.f80 & 0xFFFF0000)) >> 16;  /* signed shift (sra), as on the N64 */
        r->ps = w->ps;
        t.y = -w->ps.q[w->ps.idx].y;
        t.x = -w->ps.q[w->ps.idx].x;
        t.z = -w->ps.q[w->ps.idx].z;
        func_80056788(&t.x, &t.y, &t.z);
        do {
            r->f40 = t;
            r->f1C.x = w->ps.p[w->ps.idx].x + t.x * 100.0f - w->ps.n[w->ps.idx].x * r->f10C * 0.5f;
        } while (0);
        r->f1C.y = w->ps.p[w->ps.idx].y + t.y * 100.0f - w->ps.n[w->ps.idx].y * r->f10C * 0.5f;
        r->f1C.z = w->ps.p[w->ps.idx].z + t.z * 100.0f - w->ps.n[w->ps.idx].z * r->f10C * 0.5f;
        r->f10.x = r->f1C.x + w->ps.n[w->ps.idx].x * r->f10C;
        r->f10.y = r->f1C.y + w->ps.n[w->ps.idx].y * r->f10C;
        r->fB8.x = 0;
        r->fB8.y = 0;  /* the N64 code clears all three */
        r->f10.z = r->f1C.z + w->ps.n[w->ps.idx].z * r->f10C;
        r->fB8.z = 0;
        r->fF4.x = 0;
        r->fF4.y = 0;
        r->fF4.z = 0;
        r->fC4 = r->fB8;
        r->f518 = r->f10;
        r->f524 = r->f1C;
        r->f530 = r->f10;
        r->f53C = r->f1C;
        r->f28 = r->f10;
        r->fD0 = r->fB8;
        do {
            r->f34 = r->f1C;
            r->fDC = r->fC4;
        } while (0);
        r->fB8.y = 0;
        r->f56C = 1;
        r->fE8.x = 0;
        r->fE8.y = 0;
        r->fE8.z = 0;
        r->f0.x = r->f1C.x + (r->f10.x - r->f1C.x) * 0.5f;
        r->f0.y = r->f1C.y + (r->f10.y - r->f1C.y) * 0.5f;
        r->f0.z = r->f1C.z + (r->f10.z - r->f1C.z) * 0.5f;
        if (r->f43C != 0) {
            r->f43C->fB0 = D_8017CC58;
            r->f43C->fAC = 0;
        }
        if (w->f244 >= 4096.0f && o->f2B0 != func_800FFC78) {
            w->f244 = 4096.0f;
            func_8005E004(r, 9);
            r->f598 = 2;
            r->f558 = 0;
            if (r->f588 == 5 || r->f588 == 3) {
                r->f0.y += 1048576.0f;
                r->f10.y += 1048576.0f;
                r->f1C.y += 1048576.0f;
                r->f28.y += 1048576.0f;
                r->f34.y += 1048576.0f;
                r->f558 = 255;
            }
            if (r->f568 != 0) {
                func_80097F10(r->f568, 1);
            }
            o->f2B0 = func_800FFC78;
        }
        n = D_8017CC58;
        w->f25C += n * 2;
        w->f260 += n * 4;
        for (i = 0; i < 4; i++) {
            w->f248[i] += n * 1820;
        }
        w->f240 = func_80058A00(8.0f, 1.0f, w->f244);
        func_800FFAFC(o);
        if (o->f2BC == 0) {
            return;
        }
        func_80058294(&m, w->ps.n[w->ps.idx].x, w->ps.n[w->ps.idx].y, w->ps.n[w->ps.idx].z, w->ps.q[w->ps.idx].x, w->ps.q[w->ps.idx].y, w->ps.q[w->ps.idx].z);
        func_80056E5C(&w->f19C, w->f240, w->f240, w->f240);
        func_80056EA8(&w->f19C, &m, &w->f19C);
        t = w->ps.q[w->ps.idx];
        func_80056788(&t.x, &t.y, &t.z);
        t.x *= -100.0f;
        t.y *= -100.0f;
        t.z *= -100.0f;
        { __typeof__(&A[0]) _p2 = &A[0]; for (i = 0; i < 4; _p2++, i++) {
            c = func_8007B768(PC_NUM_AS(u16, w->f248[i])) * 0.0024414062f;
            s = func_80079F28(PC_NUM_AS(u16, w->f248[i])) * 0.0024414062f;
            w->f20C[i].x = _p2->x * c + B[i].x * s;
            w->f20C[i].y = _p2->y * c + B[i].y * s;
            w->f20C[i].z = _p2->z * c + B[i].z * s;
            w->f20C[i].x = w->f20C[i].x + (o->pos.x + t.x);
            w->f20C[i].y = w->f20C[i].y + (o->pos.y + t.y);
            w->f20C[i].z = w->f20C[i].z + (o->pos.z + t.z);
        } }
    } while (0);
}
