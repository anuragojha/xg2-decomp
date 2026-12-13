typedef struct { s32 a : 10; u32 b : 22; s32 c : 5; u32 d : 11; s32 e : 5; u32 f : 11; } GE;
typedef struct { u8 trk, cls; u8 pad2[2]; s32 f4, n, fC; f32 f10; u8 pad14[0x134]; s32 f148; u8 pad14C[4]; GE e[1]; } GH;
typedef struct { s32 off, f4, size, fC; } GI;
typedef struct { u8 pad[0x16D8]; s32 mode; u32 trk; s32 cls; } GS;
typedef struct { u8 pad[4]; s8 f4; } GT;
typedef struct { s8 trk, cls; } GK;
typedef struct { s32 a, b, c; } G3;
extern GS D_80182EA8;
extern GH *P32 D_8018D880, *P32 D_8018D884;
extern s32 D_8018DB2C, D_8018DB30, D_8018DB34, D_8018DB38, D_8018DB3C, D_8018DB40, D_8018DB44, D_8018DB48;
extern G3 D_8018DB50, D_8018DB60, D_8018DB70;
extern s32 D_8018DB7C, D_8018D9E0[], D_8018DBB8, D_8018DBBC, D_8018DBC0;
extern void *P32 D_8018DBB4;
extern GK D_8018DBC8;
extern s32 D_8009334C, D_80091FCC;
extern GT *P32 D_80093350;
extern u8 *P32 D_8004B658;
void *P32 func_8004D4A8(s32);
s32 func_8004E6C8(s32);
void func_8005AB80(u8 *, s32, GI *);
void func_8005B224(u8 *, GH *, s32);
void func_800619B0(void *, void *, s32);
void func_80061A9C(void *, s32, s32);
s32 func_80066FD0(u32, s32);

void func_800AC1E8(void) {
    GI inf;
    GH *g;
    s32 i;

    if (D_80182EA8.mode == 1) {
        D_8018D880 = func_8004D4A8(5736);
        D_8018D884 = func_8004D4A8(5736);
        func_80061A9C(D_8018D880, 0, 5736);
        func_80061A9C(D_8018D884, 0, 5736);
        D_8018D880->trk = D_8018D884->trk = D_80182EA8.trk;
        D_8018D880->cls = D_8018D884->cls = D_80182EA8.cls;
        D_8018DB2C = 0;
        D_8018DB30 = 0;
        D_8018DB34 = 0;
        D_8018DB38 = 0;
        D_8018D880->f4 = 0;
        D_8018D880->n = 0;
        D_8018D880->fC = 0;
        D_8018D884->f4 = 0;
        D_8018D884->fC = 0;
        D_8018D9E0[0] = 0;
        D_8018DBB4 = func_8004D4A8(0x10000);
        D_8018DBB8 = 0;
        D_8018DBBC = 0;
        D_8018DBC0 = 0;
        D_8018DB44 = 0;
        if (D_8009334C != 0) {
            func_8005AB80(D_8004B658 + (func_80066FD0(D_80182EA8.trk, D_80182EA8.cls) * 16 + 8), 16, &inf);
            func_8005B224(D_8004B658 + inf.off, D_8018D884, inf.size);
            PC_HOOK(xg2_convert_ghost((u8 *)D_8018D884, 5736));
            if (D_80091FCC != 0) {
                D_8018D884->f10 = -D_8018D884->f10;
                for (i = 0; i < D_8018D884->n; i++) {
                    D_8018D884->e[i].a = -D_8018D884->e[i].a;
                    D_8018D884->e[i].c = -D_8018D884->e[i].c;
                    D_8018D884->e[i].e = -D_8018D884->e[i].e;
                }
            }
            D_8018DB40 = func_8004E6C8(14);
            D_8018DB3C = -1;
            D_8018D884->f4 = 0;
            D_8018D884->f148 = (u16)D_8018D884->f148;
            D_8018DB7C = 1;
            if (D_80182EA8.trk < 2 || D_80182EA8.trk == 4 || (D_80182EA8.trk == 7 && D_80182EA8.cls % 3 == 0)) {
                D_8018DB44 = 1;
            }
        } else {
            if (D_8018DBC8.trk == D_80182EA8.trk && D_8018DBC8.cls == D_80182EA8.cls) {
                func_800619B0(D_8018D884, &D_8018DBC8, 5800);
                D_8018D884->f4 = 0;
                D_8018D884->f148 = (u16)D_8018D884->f148;
                D_8018DB3C = D_80093350->f4;
                D_8018DB7C = 1;
            } else {
                D_8018DB3C = D_80093350->f4;
                D_8018DB7C = 0;
            }
        }
        D_8018DB48 = 0;
        D_8018DB50.a = 0;
        D_8018DB50.b = 0;
        D_8018DB50.c = 0;
        D_8018DB60.a = 0;
        D_8018DB60.b = 0;
        D_8018DB60.c = 0;
        D_8018DB70.a = 0;
        D_8018DB70.b = 0;
        D_8018DB70.c = 0;
    }
}
