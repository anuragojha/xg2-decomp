/* CC_FLAGS: -fforce-addr */
typedef struct { f32 x, y, z; } V3;
typedef struct { s16 f0; s16 idx; u8 pad4[0x1C]; V3 arr[8]; u8 pad80[8]; } TS;
typedef struct {
    s32 x : 10;
    s32 y : 10;
    s32 z : 10;
    s32 : 2;
    s32 a : 5;
    s32 b : 5;
    s32 c : 5;
    s32 : 1;
    s32 d : 5;
    s32 e : 5;
    s32 f : 5;
    s32 : 1;
} GE;
typedef struct {
    s32 active;
    s32 count;
    s32 time;
    V3 start;
    V3 cur;
    V3 dir;
    V3 up;
    TS A;
    TS B;
} GS;
typedef struct {
    u8 f0, f1;
    u8 pad2[2];
    GS s;
    GE e[675];
} GH;
typedef struct {
    u8 pad0[0x2AC];
    s32 f2AC;
    u8 pad2B0[0x3B0 - 0x2B0];
    TS ts;
    u8 pad438[0x5A0 - 0x438];
    s32 f5A0;
} PL;

#ifdef TARGET_PC /* track and class are s32 (low byte first on PC) */
typedef struct { u8 pad0[0x16DC]; u8 f16DF; u8 pad16DD[3]; u8 f16E3; } GG;
#else
typedef struct { u8 pad0[0x16DF]; u8 f16DF; u8 pad16E0[3]; u8 f16E3; } GG;
#endif

typedef struct { s32 f0, f4, f8; } T8;
extern GH *P32 D_8018D880, *P32 D_8018D884;
extern GS D_8018D890;
extern s32 D_8018DB2C, D_8018DB30, D_8018DB34, D_8018DB38, D_8018DB3C, D_8018DB44, D_8018DB7C;
extern s32 D_8018DBB8, D_8018DBBC, D_8018DBC0, D_8018D9E0, D_80091E74;
typedef struct { s16 a, b; } SP;
extern SP *P32 D_8018DBB4;
extern T8 *P32 D_801845A0;
extern PL D_80170880[];
extern GG D_80182EA8;
u8 *P32 func_80061A9C(u8 *d, s32 c, u32 n);
void func_80056788(f32 *x, f32 *y, f32 *z);
void func_800567DC(f32 *x, f32 *y, f32 *z);
void func_80057B74(f32 *a, f32 *b, f32 *o);

#define MIN511(v) ((v) <= 511.0f ? (v) : 511.0f)
#define CLAMP511(v) (MIN511(v) <= -511.0f ? -511 : (s32)MIN511(v))

void func_800AC56C(s32 arg0, V3 * P32 arg1, V3 * P32 arg2, V3 * P32 arg3) {
    V3 s10;
    V3 s20;
    V3 s30;
    f32 d0, d1, d2, n0, n1, n2;
    GH *g;
    GH *b;
    f32 cx, cy, cz, t;
    s32 lap, tm;

    lap = arg0 >> 16;
    if (lap != D_8018DB2C) {
        if (D_8018D880->s.active != 0 && D_80170880[0].f5A0 != 0) {
            D_8018D880->s.time = D_80170880[0].f2AC;
            if (D_8018D884->s.active == 0 || D_8018D880->s.time < D_8018D884->s.time) {
                g = D_8018D880;
                D_8018D880 = D_8018D884;
                D_8018D884 = g;
                D_8018DB30 = D_8018DB2C;
                D_8018DB44 = 0;
                D_8018DB3C = D_801845A0->f8;
            }
        }
        b = D_8018D884;
        if ((b->s.active != 0 || D_8018DB7C != 0) && D_8018DB2C < lap) {
            D_8018DB7C = 0;
            b->s.cur = b->s.start;
            D_8018D884->s.A = D_8018D884->s.B;
            b = D_8018D884;
            b->s.dir.x = b->e[0].a;
            b->s.dir.y = b->e[0].b;
            b->s.dir.z = b->e[0].c;
            b->s.up.x = b->e[0].d;
            b->s.up.y = b->e[0].e;
            b->s.up.z = b->e[0].f;
            D_8018D890 = b->s;
            D_8018D884->s.active = 1;
        } else if (D_8018D884->s.active != 0) {
            D_8018DB7C = 1;
            D_8018D884->s.active = 0;
        }
        func_80061A9C(D_8018D880, 0, 0x1668);
        D_8018D880->f0 = D_80182EA8.f16DF;
        g = D_8018D880;
        D_8018D880->f1 = D_80182EA8.f16E3;
        D_8018D880->s.active = 1;
        D_8018D880->s.count = 0;
        D_8018D880->s.time = 0;
        D_8018D880->s.start.x = (arg1->x + arg2->x) * 0.5f;
        D_8018D880->s.start.y = (arg1->y + arg2->y) * 0.5f;
        D_8018D880->s.start.z = (arg1->z + arg2->z) * 0.5f;
        D_8018D880->s.cur = D_8018D880->s.start;
        D_8018D880->s.B = D_80170880[0].ts;
        D_8018DB2C = lap;
        D_8018DB34 = 0;
        D_8018DB38 = 8;
        D_8018DBBC = 0;
        D_8018DBC0 = 0;
        D_8018DBB8 = D_80091E74;
        D_8018DBB4->a = 0;
        D_8018DBB4->b = 0;
    }
    if (++D_8018DB38 >= 8) {
        D_8018DB38 = 0;
        if (D_8018D880->s.active != 0 && D_8018DB34 < 675) {
            cx = ((arg1->x + arg2->x) * 0.5f - D_8018D880->s.cur.x) * 0.125f;
            cy = ((arg1->y + arg2->y) * 0.5f - D_8018D880->s.cur.y) * 0.125f;
            cz = ((arg1->z + arg2->z) * 0.5f - D_8018D880->s.cur.z) * 0.125f;
            D_8018D880->e[D_8018DB34].x = CLAMP511(cx);
            D_8018D880->e[D_8018DB34].y = CLAMP511(cy);
            D_8018D880->e[D_8018DB34].z = CLAMP511(cz);
            D_8018D880->s.cur.x += D_8018D880->e[D_8018DB34].x * 8;
            D_8018D880->s.cur.y += D_8018D880->e[D_8018DB34].y * 8;
            D_8018D880->s.cur.z += D_8018D880->e[D_8018DB34].z * 8;
            d0 = arg2->x - arg1->x;
            d1 = arg2->y - arg1->y;
            d2 = arg2->z - arg1->z;
            func_80056788(&d0, &d1, &d2);
            D_8018D880->e[D_8018DB34].a = d0 * 15.0f;
            D_8018D880->e[D_8018DB34].b = d1 * 15.0f;
            D_8018D880->e[D_8018DB34].c = d2 * 15.0f;
            n0 = arg3->x;
            n1 = arg3->y;
            n2 = arg3->z;
            func_80056788(&n0, &n1, &n2);
            n0 *= 15.0f;
            D_8018D880->e[D_8018DB34].d = n0;
            D_8018D880->e[D_8018DB34].e = n1 * 15.0f;
            D_8018D880->e[D_8018DB34].f = n2 * 15.0f;
            D_8018D880->s.count = ++D_8018DB34;
        }
        b = D_8018D884;
        if (b->s.active != 0 && D_8018DB34 < b->s.count) {
            D_8018D890 = b->s;
            D_8018D884->s.cur.x += D_8018D884->e[D_8018DB34].x * 8;
            D_8018D884->s.cur.y += D_8018D884->e[D_8018DB34].y * 8;
            D_8018D884->s.cur.z += D_8018D884->e[D_8018DB34].z * 8;
            if (D_8018DB44 != 0) {
                s20 = D_8018D884->s.dir;
                func_800567DC(&s20.x, &s20.y, &s20.z);
                s10.x = D_8018D884->e[D_8018DB34].x;
                s10.y = D_8018D884->e[D_8018DB34].y;
                s10.z = D_8018D884->e[D_8018DB34].z;
                func_800567DC(&s10.x, &s10.y, &s10.z);
                D_8018D884->s.dir = s10;
                s30.x = -D_8018D884->s.A.arr[D_8018D884->s.A.idx].x;
                s30.y = -D_8018D884->s.A.arr[D_8018D884->s.A.idx].y;
                s30.z = -D_8018D884->s.A.arr[D_8018D884->s.A.idx].z;
                func_800567DC(&s30.x, &s30.y, &s30.z);
                t = s10.x * s20.x + s10.y * s20.y + s10.z * s20.z;
                s10.x += s20.x * t;
                s10.y += s20.y * t;
                s10.z += s20.z * t;
                s30.x -= s10.x * 2.5f;
                s30.y -= s10.y * 2.5f;
                s30.z -= s10.z * 2.5f;
                func_80057B74(&D_8018D884->s.dir, &s30, &s10);
                func_80057B74(&s10, &D_8018D884->s.dir, &s30);
                func_800567DC(&s30.x, &s30.y, &s30.z);
                D_8018D884->s.up = s30;
            } else {
                D_8018D884->s.dir.x = D_8018D884->e[D_8018DB34].a;
                D_8018D884->s.dir.y = D_8018D884->e[D_8018DB34].b;
                D_8018D884->s.dir.z = D_8018D884->e[D_8018DB34].c;
                D_8018D884->s.up.x = D_8018D884->e[D_8018DB34].d;
                D_8018D884->s.up.y = D_8018D884->e[D_8018DB34].e;
                D_8018D884->s.up.z = D_8018D884->e[D_8018DB34].f;
            }
            D_8018D9E0 = 1;
            return;
        }
        D_8018D9E0 = 0;
    }
}