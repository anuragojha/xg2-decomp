typedef struct { s32 v; s8 f4; char name[11]; } T16;
typedef struct { s32 f0[6]; T16 t[2][6]; } RC;
typedef struct { s32 f0; RC rec[13]; u8 padAFC[0x16D8 - 0xAFC]; s32 f16D8, f16DC, f16E0; } GS;
typedef struct { s32 id; u8 flag; u8 pad[3]; } ME;
typedef struct { u8 pad0[0xC]; ME *P32 e; s32 f10; s32 f14[4]; } MN;
typedef struct { f32 f0, f4; s32 f8, fC; } SP;
extern GS D_80182EA8;
extern s32 D_80184588, D_800E3C70;
extern u32 D_80184584;
extern s32 D_800E4AA0[];
extern u8 D_800E3F10[], D_800E1794[], D_800E3D28[];
s32 func_8005CCE0(s32, f32, s32, s32, s32);
void func_800C9138(u8 *, s32);
u16 *P32 func_80061894(s32);
s32 func_80065670(u16 *);
void func_800C92DC();

s32 func_800CBF60(s32 arg0, MN * P32 m, s32 ev, s32 arg3, s32 idx) {
    u16 buf[64];
    s32 v, i, n, k;
    u16 *s;
    u8 *p;

    switch (ev) {
    case 0:
        if (D_80182EA8.rec[D_80182EA8.f16DC].f0[3] != 0) {
            m->f10 = 6;
            m->f14[idx] = D_80182EA8.f16E0;
        } else {
            m->f10 = 3;
            m->f14[idx] = D_80182EA8.f16E0 < 3 ? D_80182EA8.f16E0 : 2;
        }
        if (D_80182EA8.rec[D_80182EA8.f16DC].f0[m->f14[idx]] == 0) {
            m->f14[idx] = 0;
        }
        break;
    case 15:
        ((SP *)PC_ADDR(arg3))->f8 = 4;
        ((SP *)PC_ADDR(arg3))->fC = 4;
        ((SP *)PC_ADDR(arg3))->f0 *= 1.4f;
        *(volatile f32 *)&((SP *)PC_ADDR(arg3))->f4;
        break;
    case 13:
        func_8005CCE0(25, 1.0f, 0x10000, 64, 32);
        D_80184588 = m->e[m->f14[idx]].id;
        if (D_800E3C70 != 0) {
            D_800E3C70 = 0;
            func_800C9138(D_800E3F10, 0);
        } else {
            func_800C9138(D_800E1794, 0);
        }
        return 0;
    case 2:
        for (v = 0; v < 3; v++) {
            if (D_80182EA8.rec[D_80182EA8.f16DC].f0[v] != 0) {
                if (v == 0) {
                    m->e[0].flag = 1;
                } else if (v == 1) {
                    m->e[1].flag = 2;
                } else {
                    m->e[v].flag = 3;
                }
            } else {
                m->e[v].flag = 0;
            }
        }
    case 24:
        if (D_80182EA8.rec[D_80182EA8.f16DC].f0[arg3] == 0) {
            return 1;
        }
        break;
    case 14:
        func_800C9138(D_800E3D28, 1);
        return 0;
    case 8:
        switch (D_80184584) {
        case 0: v = 239; break;
        case 1: v = 243; break;
        case 2: v = 267; break;
        case 3: v = 271; break;
        case 4: v = 275; break;
        case 5: v = 279; break;
        case 6: v = 251; break;
        case 7: v = 255; break;
        case 8: v = 259; break;
        case 9: v = 263; break;
        case 10: v = 283; break;
        case 11: v = 287; break;
        case 12: v = 247; break;
        default: return 0;
        }
        i = v + 1;
        v = i + D_800E4AA0[idx] % 3;
        if (D_800E4AA0[idx] >= 3) {
            s = func_80061894(v);
            n = func_80065670(s) & 0xFFFF;
            for (v = 0; v < n; v++) {
                buf[v] = s[n - v - 1];
            }
            buf[v] = 0;
            func_800C92DC(buf);
            return 0;
        }
        func_800C92DC(v);
        return 0;
    case 3:
        switch (D_80184584) {
        case 0: return 15;
        case 1: return 16;
        case 2: return 34;
        case 3: return 35;
        case 4: return 37;
        case 5: return 38;
        case 6: return 25;
        case 7: return 26;
        case 8: return 31;
        case 9: return 32;
        case 10: return 63;
        case 11: return 64;
        case 12: return 19;
        }
        break;
    }
    return 0;
}
