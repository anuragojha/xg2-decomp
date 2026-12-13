typedef struct { f32 x, y, z; } V3;
typedef struct { s32 x, y, z; s16 nx, ny, nz; u16 f12; u8 pad14[0x38 - 0x14]; } ND;
typedef struct { u8 pad0[8]; ND *P32 f38_unused; } TR;
typedef struct { u8 pad0[8]; struct { u8 pad0[0x38]; ND *P32 nodes; } *P32 f8; } TK;
typedef struct { u8 pad0[0xC]; s32 *P32 fC; u8 pad10[0x560 - 0x10]; s32 f560; u8 pad564[0x668 - 0x564]; } RC;
typedef struct { s16 f0; s16 idx; s16 f4; s16 f6; V3 v[10]; s32 f80; s16 f84[2]; } PS;  /* (f84: 800F0600 writes it) */
typedef struct { u8 pad[0x1718]; s32 order[8]; } GS;
extern s32 D_80184580, D_80091968, D_80091FCC;
extern TK *P32 D_8017CCB8;
extern V3 D_8016B6F0, D_8016B700, D_8016B710, D_8016B720;
extern V3 D_8016B7D0[];
extern RC D_80170880[];
extern GS D_80182EA8;
s16 func_8004EF5C(f32, f32, f32);
void func_800567DC(f32 *, f32 *, f32 *);
void func_80056788(f32 *, f32 *, f32 *);
void func_80057B74(V3 *, V3 *, V3 *);
void func_800F1604(PS *, V3 *, V3 *);
void func_800FDA98(V3 *, V3 *, s32, void *);
void func_8005252C(RC *, V3 *, V3 *, s32);

void func_801343BC(void) {
    PS s;
    u8 buf[56];
    V3 pos;
    V3 tmp;
    s32 cnt;
    ND *nodes;
    ND *n;
    s32 i;
    s32 r;
    f32 f;

    if (D_80184580 != 2) {
        cnt = D_80091968;
    } else {
        cnt = 1;
    }
    nodes = D_8017CCB8->f8->nodes;
    i = 1;
    if (nodes[1].f12 != 0) {
        do {
            i++;
        } while (nodes[i].f12 != 0);
    }
    D_8016B6F0.x = (n = (ND *)PC_ADDR((i * 56 + (s32)nodes)))->x;
    D_8016B6F0.y = n->y;
    D_8016B6F0.z = n->z;
    D_8016B700.x = n[1].x - n->x;
    D_8016B700.y = n[1].y - n->y;
    D_8016B700.z = n[1].z - n->z;
    func_800567DC(&D_8016B700.x, &D_8016B700.y, &D_8016B700.z);
    pos.x = D_8016B6F0.x - D_8016B700.x * 3900.0f;
    pos.y = D_8016B6F0.y - D_8016B700.y * 3900.0f;
    pos.z = D_8016B6F0.z - D_8016B700.z * 3900.0f;
    s.f4 = func_8004EF5C(pos.x, pos.y, pos.z);
    s.f6 = -1;
    s.idx = 0;
    s.f80 = 0;
    func_800F1604(&s, &pos, &tmp);
    pos = s.v[s.idx];
    D_8016B700.x = D_8016B6F0.x - pos.x;
    D_8016B700.y = D_8016B6F0.y - pos.y;
    D_8016B700.z = D_8016B6F0.z - pos.z;
    func_800567DC(&D_8016B700.x, &D_8016B700.y, &D_8016B700.z);
    D_8016B720.x = -n->nx;
    D_8016B720.y = -n->ny;
    D_8016B720.z = -n->nz;
    func_800567DC(&D_8016B720.x, &D_8016B720.y, &D_8016B720.z);
    func_80057B74(&D_8016B700, &D_8016B720, &D_8016B710);
    func_80056788(&D_8016B710.x, &D_8016B710.y, &D_8016B710.z);
    func_80057B74(&D_8016B710, &D_8016B700, &D_8016B720);
    func_80056788(&D_8016B720.x, &D_8016B720.y, &D_8016B720.z);
    for (i = 0; i < cnt; i++) {
        f = (i / 2) * 978 + 1300;
        r = D_80182EA8.order[i];
        pos = D_8016B6F0;
        if (i & 1) {
            f += 485.0f;
        }
        pos.x -= D_8016B700.x * f;
        pos.y -= D_8016B700.y * f;
        pos.z -= D_8016B700.z * f;
        if (D_80091FCC != 0) {
            if (i & 1) {
                goto sub;
            }
            goto add;
        }
        if (i & 1) {
        add:
            pos.x += D_8016B710.x * 240.0f;
            pos.y += D_8016B710.y * 240.0f;
            pos.z += D_8016B710.z * 240.0f;
        } else {
        sub:
            pos.x -= D_8016B710.x * 240.0f;
            pos.y -= D_8016B710.y * 240.0f;
            pos.z -= D_8016B710.z * 240.0f;
        }
        if (*D_80170880[r].fC == 0) {
            tmp.x = pos.x + D_8016B720.x * 64.0f;
            tmp.y = pos.y + D_8016B720.y * 64.0f;
            tmp.z = pos.z + D_8016B720.z * 64.0f;
            func_800FDA98(&tmp, &pos, 16, buf);
        } else {
            pos.x += D_8016B720.x * 48.0f;
            pos.y += D_8016B720.y * 48.0f;
            pos.z += D_8016B720.z * 48.0f;
        }
        func_8005252C(&D_80170880[r], &D_8016B700, &pos, 1);
        D_80170880[r].f560 = r;
        if (*D_80170880[r].fC == 0) {
            D_8016B7D0[i].x = pos.x + D_8016B700.x * 120.0f + D_8016B720.x * 88.0f;
            D_8016B7D0[i].y = pos.y + D_8016B700.y * 120.0f + D_8016B720.y * 88.0f;
            D_8016B7D0[i].z = pos.z + D_8016B700.z * 120.0f + D_8016B720.z * 88.0f;
        } else {
            D_8016B7D0[i].x = pos.x + D_8016B700.x * 48.0f + D_8016B720.x * 48.0f;
            D_8016B7D0[i].y = pos.y + D_8016B700.y * 48.0f + D_8016B720.y * 48.0f;
            D_8016B7D0[i].z = pos.z + D_8016B700.z * 48.0f + D_8016B720.z * 48.0f;
        }
    }
}
