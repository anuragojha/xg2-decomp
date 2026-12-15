typedef struct { s16 f0, idx, f4, f6; Vec3f a[2], b[2], c[2], d[2]; f32 len[2], t[2], f78, f7C;
#ifdef TARGET_PC /* the track-progress word (lap << 16 | progress, an s32 in func_800F1604) has its low half first on PC:
    f82 is the progress the N64 reads, not the lap (the update, 8012C390, rewrote it before any use, so no effect) */
    u16 f82; s16 f80;
#else
    s16 f80; u16 f82;
#endif
    u8 pad84[4]; } TP;
typedef struct { u8 pad0[0x10]; Vec3f pos; u8 pad1C[0x24]; Vec3f f40; u8 pad4C[0x2E8]; Vec3f dir; u8 pad340[0x70]; TP trk; u8 pad438[0x128]; s32 f560; } PR;
typedef struct {
    u8 pad0[0x180];
    Vec3f f180[6];
    Vec3f f1C8[6];
    Vec3f f210[6];
    Vec3f f258;
    Vec3f f264;
    u8 pad270[4];
    f32 f274;
    s32 f278;
    s32 f27C;
    s16 f280, f282, f284, f286, f288, f28A, f28C, f28E;
    u8 pad290[8];
    Vec3f f298;
    u8 pad2A4[4];
    u16 f2A8;
    u8 pad2AA[6];
    void *P32 f2B0;
    void *P32 f2B4;
} OB;
OB *P32 func_800FF954(s32);
void func_800F1604(TP *, Vec3f *, void *);
f32 func_80058A00(f32, f32, f32);
void func_8005E004(PR *, s32);
void func_8009B718(PR *, OB *, s32);
void func_8012C390();
void func_8012CA04();

void func_8012BFA8(PR * P32 a) {
    Vec3f p;
    u8 buf[16];
    TP tp;
    OB *o;
    OB *q;
    Vec3f *s, *v;
    s32 i;
    f32 *d, *c;

    o = func_800FF954(17);
    q = o;
    if (o == 0) {
        return;
    }
    o->f2B0 = func_8012C390;
    o->f2B4 = func_8012CA04;
    o->f2A8 |= 1;
    o->f298 = a->pos;
    o->f278 = a->f560;
    o->f28C = 600;
    o->f274 = 0.5f;
    o->f286 = 0;
    o->f288 = 0;
    o->f28A = 0;
    tp = a->trk;
    v = &tp.c[tp.idx];
    s = &tp.a[tp.idx];
    p.x = s->x + v->x * 100.0f;
    p.y = s->y + v->y * 100.0f;
    p.z = s->z + v->z * 100.0f;
    func_800F1604(&tp, &p, buf);
    q->f280 = tp.idx;
    q->f282 = tp.f4;
    q->f284 = tp.f6;
    q->f27C = tp.f82;
    q->f264 = tp.a[tp.idx];
    for (i = 0; i < 6; i++) {
        q->f180[i] = a->pos;
        q->f1C8[i] = a->dir;
        q->f210[i] = a->f40;
    }
    o->f298.x = func_80058A00(o->f298.x, s->x, 512.0f);
    o->f298.y = func_80058A00(o->f298.y, s->y, 512.0f);
    o->f298.z = func_80058A00(o->f298.z, s->z, 512.0f);
    q->f180[0] = o->f298;
    q->f1C8[0] = tp.c[tp.idx];
    q->f210[0] = tp.b[tp.idx];
    q->f258 = tp.c[tp.idx];
    d = &a->dir.x;
    c = (f32 *)PC_ADDR((a->trk.idx * 12 + (s32)a + 1000));
    if (d[0] * c[0] + d[1] * c[1] + d[2] * c[2] < 0.0f) {
        q->f28E = 1;
        q->f258.x = -q->f258.x;
        q->f258.y = -q->f258.y;
        q->f258.z = -q->f258.z;
        q->f1C8[0].x = -q->f1C8[0].x;
        q->f1C8[0].y = -q->f1C8[0].y;
        q->f1C8[0].z = -q->f1C8[0].z;
    } else {
        q->f28E = 0;
    }
    func_8005E004(a, 66);
    func_8009B718(a, o, 0);
}
