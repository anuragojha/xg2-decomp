typedef struct { s16 x, y, z, w; } Qt;
typedef struct { s16 size; u16 base; u16 scale; u8 v[1]; } Key;
typedef struct { u8 pad0[0xC]; s32 f0C; s32 f10; s32 f14; s16 n; s16 pad1A; Qt q[1]; } Out;
extern Qt D_8018F318[];
void func_800AF3E8(void *, PC_DECL_AS(u16, s32), Qt *);
void func_800AF4A8(Qt *, Qt *, Qt *);

#define KV(k) ((u16)((k)->base + (((k)->v[sel] * (k)->scale) >> 8)) >> 4)
#define RAW(k) (((s16 *)(k))[sel + 1] << 6)
#define NEXT(k) ((k) = (Key *)((u8 *)(k) + (k)->size))

void func_800AF62C(u8 * P32 hdr, Key * P32 k, s32 sel, Out * P32 o, u16 spin) {
    s32 ab;
    s32 k25_9;
    s32 k23_11;
    s32 n;
    s32 i;
    u8 *node;

    s16 a;
    s32 m;
    Qt * p;
    n = *(u16 *)(hdr + 4);
    node = hdr;

    o->n = n + 1;
    k23_11 = 4096;
    k25_9 = 13;
    for (i = 0; i <= n; i++) {
        u8 *types;
        u8 *ra, *rb, *rc;
        u8 cnt;
        Qt *qp;
        s32 nq;

        if (i == 0) {
            types = hdr + 9;
            ra = hdr + 16;
            rb = hdr + 18;
            cnt = hdr[8];
            rc = hdr + 20;
        } else {
            rc = node + 12;
            types = node + 4;
            ra = node + 8;
            rb = node + 10;
            cnt = node[3];
        }
        qp = D_8018F318;
        nq = 0;
        if (i == k25_9 && spin != 0) {
            a = spin;
            ab = a;
            if (ab < 0) {
                ab = -ab;
            }
            func_800AF3E8(ra, PC_NUM_AS(u16, (KV(k) + (ab / 8 >> 4)) & 0x3FFF), D_8018F318);
            NEXT(k);
            qp++;
            func_800AF3E8(rb, PC_NUM_AS(u16, KV(k) + (spin >> 4)), qp);
            NEXT(k);
            qp++;
            func_800AF3E8(rc, PC_NUM_AS(u16, KV(k)), qp);
            nq = 3;
            NEXT(k);
        } else {
            for (; cnt != 0; cnt--, types++, NEXT(k)) {
                switch (*types) {
                case 1:
                    o->f10 = RAW(k);
                    break;
                case 7:
                    o->f0C = RAW(k);
                    NEXT(k);
                    o->f10 = RAW(k);
                    NEXT(k);
                case 2:
                    o->f14 = RAW(k);
                    break;
                case 8:
                    o->f14 = RAW(k);
                    NEXT(k);
                    o->f10 = RAW(k);
                    NEXT(k);
                case 0:
                    o->f0C = RAW(k);
                    break;
                case 4:
                    func_800AF3E8(rb, PC_NUM_AS(u16, KV(k)), qp++);
                    nq++;
                    break;
                case 9:
                    func_800AF3E8(ra, PC_NUM_AS(u16, KV(k)), qp++);
                    NEXT(k);
                    nq++;
                    func_800AF3E8(rb, PC_NUM_AS(u16, KV(k)), qp++);
                    NEXT(k);
                    nq++;
                case 5:
                    func_800AF3E8(rc, PC_NUM_AS(u16, KV(k)), qp++);
                    nq++;
                    break;
                case 10:
                    func_800AF3E8(rc, PC_NUM_AS(u16, KV(k)), qp++);
                    NEXT(k);
                    nq++;
                    func_800AF3E8(rb, PC_NUM_AS(u16, KV(k)), qp++);
                    NEXT(k);
                    nq++;
                case 3:
                    func_800AF3E8(ra, PC_NUM_AS(u16, KV(k)), qp++);
                    nq++;
                    break;
                }
            }
        }
        if (nq == 0) {
            o->q[i].w = k23_11;
            o->q[i].x = 0;
            o->q[i].y = 0;
            o->q[i].z = 0;
        } else {
            for (m = nq - 1, p = &D_8018F318[1]; m != 0; m--, p++) {
                func_800AF4A8(D_8018F318, p, D_8018F318);
            }
            o->q[i] = D_8018F318[0];
        }
        node += 80;
    }
}
