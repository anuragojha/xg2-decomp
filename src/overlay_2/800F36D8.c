/* CC_FLAGS: -fforce-addr */
typedef struct { u8 pad0[1256]; s32 snd; s32 vol; f32 pitch; } PL;
s16 func_80058940(s32);
void func_8005E09C(PL *, s32, f32, s32, s32 *);
void func_8005CE14(s32);
f32 fabsf(f32);

#define MIN(a, b) ((a) <= (b) ? (a) : (b))
#define MAX(a, b) ((a) >= (b) ? (a) : (b))

void func_800F36D8(PL * P32 p, f32 v) {
    s32 tgt;
    s32 d;
    s32 *pv;
    f32 x;
    s32 nv;

    x = fabsf(v) - 10.0f;
    if (0.0f < x) {
        tgt = MAX(0.0f, MIN(x * 4096.0f, 49154.0f));
    } else {
        tgt = 0;
        p->pitch = func_80058940(256) * 0.001171875f + 0.75f;
    }
    if (p->vol < tgt) {
        p->vol = (tgt - p->vol < 8192) ? p->vol + (tgt - p->vol) : p->vol + 8192;
    } else {
        p->vol = (p->vol - tgt < 8192) ? p->vol - (p->vol - tgt) : p->vol - 8192;
    }
    if (p->vol > 0) {
        func_8005E09C(p, 23, p->pitch, p->vol, &p->snd);
    } else if (p->snd != 0) {
        func_8005CE14(p->snd);
        p->snd = 0;
    }
}