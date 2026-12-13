typedef struct N { u32 a; struct N *P32 next; } N;
extern s32 D_801823DC;
void func_80063954(u32 * P32 sum, u32 * P32 max, s32 * P32 cnt) { N *n = PC_ADDR(D_801823DC); *sum = 0; *max = 0; *cnt = 0; while (n != 0) { *sum += n->a; if (n->a > *max) *max = n->a; (*cnt)++; n = n->next; } }
