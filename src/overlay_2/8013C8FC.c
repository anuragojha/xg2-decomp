typedef struct { u8 pad0[0x738]; s32 f738; s32 f73C; u8 pad740[4]; s32 f744, f748, f74C, f750, f754, f758; f32 f75C; } ES;
extern ES *P32 D_8016BE48;
s16 func_80058940(s32);
void func_8013C504(s32, f32, f32, s32, f32);
#define MIN(a, b) ((a) <= (b) ? (a) : (b))
#define MAX(a, b) ((a) <= (b) ? (b) : (a))

void func_8013C8FC(void) {
    s32 w, n, i;
    f32 spd, t;
    f32 *pf;

    D_8016BE48->f744 = 0;
    D_8016BE48->f748 = 0;
    D_8016BE48->f750 = 0;
    D_8016BE48->f74C = 1;
    w = D_8016BE48->f738 % 76;
    switch (w) {
    case 7:
    case 15:
    case 23:
        D_8016BE48->f754 = 1;
        D_8016BE48->f758 = 800;
        break;
    case 29:
    case 35:
    case 41:
    case 47:
        D_8016BE48->f754 = 1;
        D_8016BE48->f758 = 1200;
        break;
    case 51:
    case 55:
    case 59:
    case 63:
        D_8016BE48->f754 = 1;
        D_8016BE48->f758 = 2000;
        break;
    case 65:
    case 67:
    case 69:
    case 71:
        D_8016BE48->f754 = 1;
        D_8016BE48->f758 = 3000;
        break;
    case 72:
    case 73:
    case 74:
        D_8016BE48->f754 = 1;
        D_8016BE48->f758 = 5000;
        break;
    case 75:
        D_8016BE48->f754 = 3;
        D_8016BE48->f758 = 10000;
        break;
    default:
        D_8016BE48->f754 = 0;
        D_8016BE48->f758 = 0;
        break;
    }
    pf = &D_8016BE48->f75C;
    *pf = MAX(MIN(80.0f - w * 0.5f - D_8016BE48->f73C * 0.25f, 100.0f), 0.0f);
    spd = MAX(MIN(98.0f - D_8016BE48->f73C * 0.125f, 100.0f), 0.0f);
    n = (w * 9) / 76;
    t = D_8016BE48->f73C * 0.00390625f + 1.0f;
    for (i = 0; i < 3; i++) {
        if (func_80058940(2) != 0) {
            n++;
        }
        if (func_80058940(2) != 0) {
            n--;
        }
    }
    if (n < 0) {
        n = 0;
    }
    if (n >= 9) {
        n = 8;
    }
    switch (n) {
    case 0:
        func_8013C504(1, spd, -0.75f, -60, t);
        func_8013C504(1, spd, 0.75f, -300, t);
        func_8013C504(1, spd, -0.45f, -540, t);
        func_8013C504(1, spd, 0.45f, -780, t);
        func_8013C504(1, spd, 0.0f, -1020, t);
        D_8016BE48->f738++;
        break;
    case 1:
        func_8013C504(2, spd, 0.0f, -60, t);
        func_8013C504(2, spd, 0.2f, -240, t);
        func_8013C504(2, spd, 0.4f, -420, t);
        func_8013C504(2, spd, 0.6f, -600, t);
        func_8013C504(2, spd, 0.8f, -780, t);
        D_8016BE48->f738++;
        break;
    case 2:
        func_8013C504(3, spd, 0.0f, -60, t);
        func_8013C504(3, spd, 0.4f, -180, t);
        func_8013C504(3, spd, 0.8f, -300, t);
        func_8013C504(3, spd, 1.2f, -420, t);
        func_8013C504(3, spd, 1.6f, -540, t);
        D_8016BE48->f738++;
        break;
    case 3:
        func_8013C504(4, spd, -0.75f, -60, t);
        func_8013C504(4, spd, 0.75f, -60, t);
        func_8013C504(4, spd, 0.0f, -240, t);
        func_8013C504(4, spd, -0.75f, -420, t);
        func_8013C504(4, spd, 0.75f, -420, t);
        D_8016BE48->f738++;
        break;
    case 4:
        func_8013C504(5, spd, 0.0f, -60, t);
        func_8013C504(5, spd, 0.5f, -120, t);
        func_8013C504(5, spd, 1.0f, -180, t);
        func_8013C504(5, spd, 1.5f, -240, t);
        func_8013C504(5, spd, 2.0f, -300, t);
        D_8016BE48->f738++;
        break;
    case 5:
        func_8013C504(6, spd, 0.8f, -60, t);
        func_8013C504(6, spd, 0.4f, -120, t);
        func_8013C504(6, spd, 0.0f, -180, t);
        func_8013C504(6, spd, -0.4f, -240, t);
        func_8013C504(6, spd, -0.8f, -300, t);
        D_8016BE48->f738++;
        break;
    case 6:
        func_8013C504(7, spd, 0.0f, -60, t);
        func_8013C504(7, spd, 3.1415927f, -60, t);
        func_8013C504(7, spd, 0.7853982f, -180, t);
        func_8013C504(7, spd, 1.5707964f, -300, t);
        func_8013C504(7, spd, 4.712389f, -300, t);
        D_8016BE48->f738++;
        break;
    case 7:
        func_8013C504(8, spd, 0.0f, -60, t);
        func_8013C504(8, spd, 0.4f, -120, t);
        func_8013C504(8, spd, 0.8f, -180, t);
        func_8013C504(8, spd, 1.2f, -240, t);
        func_8013C504(8, spd, 1.6f, -300, t);
        D_8016BE48->f738++;
        break;
    case 8:
        func_8013C504(9, spd, 0.0f, -60, t);
        func_8013C504(9, spd, 0.6f, -90, t);
        func_8013C504(9, spd, 1.2f, -120, t);
        func_8013C504(9, spd, 1.8f, -150, t);
        func_8013C504(9, spd, 2.4f, -180, t);
        D_8016BE48->f738++;
        break;
    }
}
