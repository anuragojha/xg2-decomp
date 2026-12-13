typedef struct { u8 pad[2]; u8 flags; u8 pad2[9]; } E12;
void func_8004F3B8(E12 * P32 arr, u16 * P32 node, u16 * P32 base) {
    if (!(*node & 0x8000)) {
        node = base + *node;
        { E12 *e = arr; e += *node; e->flags |= 0x10; }
        func_8004F3B8(arr, node + 1, base);
        func_8004F3B8(arr, node + 2, base);
    }
}
