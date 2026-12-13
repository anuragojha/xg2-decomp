typedef struct { u8 pad[5912]; s32 ids[4]; } GS;
typedef struct { u8 pad0[1376]; s32 f560; u8 pad564[260]; } PL;
typedef struct { u8 pad0[36]; Vec3f pos; Vec3f dir; s32 slot; } SP;
extern GS D_80182EA8;
extern PL D_80170880[];
extern s32 D_8017C958;
void func_8005252C(PL *, Vec3f *, Vec3f *, s32);
void func_80144840(s32, PL *);
void func_80097944();

void func_800EFE48(SP * P32 a, s32 b) {
    s32 id;
    PL *p;

    id = D_80182EA8.ids[a->slot];
    { PL *t = D_80170880; p = &t[id]; }
    func_8005252C(p, &a->dir, &a->pos, 1);
    p->f560 = id;
    if (D_8017C958 != 0) {
        func_80144840(id, p);
    }
    func_80097944(a, b);
}