typedef struct Blk { u32 size; struct Blk *P32 next; } Blk;
extern Blk D_801823D8;

void *P32 func_80063800(u32 n) {
    Blk *prev = &D_801823D8;
    Blk *b;

    n = (n + 15) & ~15;
    for (b = prev->next; b != 0 && b->next != 0; b = b->next) {
        prev = b;
    }
    if (b == 0) {
        return 0;
    }
    if (b->size < n) {
        return 0;
    }
    if (b->size - 8 < n) {
        prev->next = 0;
        return b;
    }
    b->size -= n;
    return (u8 *)b + b->size;
}
