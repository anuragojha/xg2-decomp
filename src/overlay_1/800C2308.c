typedef struct { s16 ob[3]; u16 flag; s16 tc[2]; u8 cn[4]; } Vtx;
extern Vtx D_800E1FC8[];
extern Vtx D_800E3108[];

#define ABS(x) ((x) < 0 ? -(x) : (x))
#define MIN(a, b) ((a) <= (b) ? (a) : (b))
#define MAX(a, b) ((a) <= (b) ? (b) : (a))

void func_800C2308(void) {
    Vtx *v;

    for (v = D_800E1FC8; v < D_800E3108; v++) {
        { u8 *p = &v->cn[3]; *p = MAX(MIN(192.0f - ABS(v->ob[1] - 360) * 1.1f, 255.0f), 0.0f); }
    }
}