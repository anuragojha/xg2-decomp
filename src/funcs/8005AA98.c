typedef struct { s32 x0, x4, x8, xC, x10, x14; } T;
extern s32 D_8017CDF8; extern u8 D_8016DF70[];
s32 func_8007CD08(void *, void *, s32); void func_8005A978(T *);
void func_8005AA98(T * P32 t) {
    s32 msg;
    if (t->x14 != 0) {
        if (D_8017CDF8 != 0) {
            func_8007CD08(D_8016DF70, &msg, 1);
            D_8017CDF8--;
        }
        t->xC = 0;
        t->x8 = 1 - t->x8;
        t->x10 = t->x14;
        if (t->x4 == 0) {
            t->x14 = 0;
        } else {
            func_8005A978(t);
        }
    }
}
