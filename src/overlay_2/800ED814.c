typedef struct { u16 f0, f2, blk, nrm; u8 pad8[4]; } TR;
typedef struct { s32 base, ox, oy, oz; } BL;
typedef struct { Vec3f *P32 norms; BL *P32 blocks; TR *P32 tris; Vec3f p; } CS;

f32 func_800ED814(CS * P32 c, u16 i) {
    TR *t = &c->tris[i];
    s16 *v;
    Vec3f *n;
    BL *b;
    s32 a = c->blocks[t->blk].base;

    if (a < 0) {
        v = (s16 *)PC_ADDR((a + (t->f0 & 0x1F) * 6));
    } else {
        a |= 0x80000000;
        v = (s16 *)PC_ADDR((a + (t->f0 & 0x1F) * 16));
    }
    n = &c->norms[t->nrm];
    b = (BL *)((t->blk * sizeof(BL)) + (u32)c->blocks);
    return (c->p.x - (v[0] + b->ox)) * n->x + (c->p.y - (v[1] + b->oy)) * n->y + (c->p.z - (v[2] + b->oz)) * n->z;
}