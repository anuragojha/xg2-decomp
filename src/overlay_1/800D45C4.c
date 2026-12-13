typedef struct { s32 val; u8 pad4[88]; } EN;
typedef struct { u8 pad[4372]; EN e[1]; } GS;
extern GS D_80182EA8;

void func_800D45C4(s32 * P32 count, s32 * P32 list, s32 thr) {
    s32 again;
    s32 i;
    s32 j;

    do {
        again = 1;
        for (i = 0; i < *count; i++) {
            if (D_80182EA8.e[list[i]].val < thr) {
                for (j = i; j < *count - 1; j++) {
                    list[j] = list[j + 1];
                }
                (*count)--;
                again = 0;
                break;
            }
        }
    } while (again == 0);
}