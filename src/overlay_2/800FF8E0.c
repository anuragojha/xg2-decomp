typedef struct O { u8 pad[676]; s32 f676; s16 h680; s16 h682; struct O *P32 next; void *P32 fn688, *P32 fn692; s32 f696, f700, f704, f708; } O;
extern O D_80164920[25];
extern O *P32 D_80168EB0;
extern O *P32 D_80164918;
extern s32 D_80168EA8;
extern s32 D_80168EAC;

void func_800FF8E0(void) {
    s32 i;
    O *p;

    p = D_80164920;
    for (i = 0; i < 25; i++) {
        p->next = p + 1;
        p->fn688 = 0;
        p->fn692 = 0;
        p->h680 = 0;
        p->h682 = -1;
        p->f676 = 0;
        p = p->next;
    }
    D_80164920[24].next = 0;
    D_80164918 = 0;
    D_80168EB0 = D_80164920;
    D_80168EAC = 0;
    D_80168EA8 = 25;
}