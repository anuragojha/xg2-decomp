typedef struct { s16 type; s16 slot; void *P32 data; } LE;
extern LE *P32 D_8014D53C[];
extern void *P32 D_801747D0[];
extern void *P32 D_8017CA50[];
void *P32 func_800ABD7C(void *);
void *P32 func_800ABE68(void *);

s32 func_800EAFE8(s32 n) {
    LE *e;
    s32 done;

    if (n < 0) {
        return 1;
    }
    if (n >= 31) {
        return 1;
    }
    e = D_8014D53C[n];
    done = 0;
    do {
        switch (e->type) {
        case 0:
            D_801747D0[e->slot] = func_800ABD7C(e->data);
            break;
        case 1:
            D_8017CA50[e->slot] = func_800ABE68(e->data);
            break;
        case 2:
            done = 1;
            break;
        default:
            done = 1;
            break;
        }
        e++;
    } while (done == 0);
    return 0;
}