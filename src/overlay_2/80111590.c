typedef struct { f32 x, y, z; } V3;
typedef struct { f32 a, b; } F2;
extern s32 D_8017CC58;
extern F2 D_8015BD50[], D_8015BDF8[];
extern s32 D_8015BEA0[];
void func_8005E004(void *, s32);
void func_80118600(void); void func_80118BE8(void);
void func_8011FE6C(void); void func_801206E0(void);
void func_801126FC(void); void func_80112FE8(void);
void func_801213C8(void); void func_80121D90(void);
void func_801234E0(void); void func_801239CC(void);
void func_8011B944(void); void func_8011C100(void);
void func_80119FDC(void); void func_8011A400(void);
void func_8011AAF0(void); void func_8011B2F0(void);
void func_8011D57C(void); void func_8011DE68(void);
void func_801229D8(void); void func_80122EA0(void);
void func_8011F344(void); void func_8011F850(void);
void func_8011363C(void); void func_80113F74(void);
void func_8011471C(void); void func_80115120(void);
void func_801159A4(void); void func_801161AC(void);
void func_80116940(void); void func_80117060(void);
void func_80117750(void); void func_80117F64(void);
void func_80119260(void); void func_801198FC(void);
void func_8011C930(void); void func_8011CEE0(void);
void func_8011E4C0(void); void func_8011EC50(void);
void func_80123FE4(void); void func_80124B7C(void);

#define I(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define F(p, off) (*(f32 *)((u8 *)(p) + (off)))
#define B(p, off) (*(u8 *)((u8 *)(p) + (off)))
#define VV(p, off) (*(V3 *)((u8 *)(p) + (off)))
#define FN(p, off) (*(void *P32 *)((u8 *)(p) + (off)))
#define K(s1) (*(s32 *)(*(u8 *P32 *)((u8 *)(s1) + 0x114) + 0x20))

void func_80111590(u8 * P32 o) {
    u8 *s1;
    s32 n, i;
    f32 f;

    s1 = *(u8 *P32 *)(o + 0x4F0);
    VV(o, 0xC) = VV(s1, 0x1C);
    if (I(s1, 0x5BC) > 0) {
        I(s1, 0x5BC) -= D_8017CC58;
    }
    if (I(s1, 0x5BC) < 0) {
        I(s1, 0x5BC) = 0;
    }
    if (I(o, 0x544) != 0) {
        I(o, 0x544) -= D_8017CC58;
        if (I(o, 0x544) < 0) {
            I(o, 0x544) = 0;
        }
        if (I(o, 0x544) < 64 && I(s1, 0x588) != 4) {
            if (I(s1, 0x558) == 255) {
                func_8005E004(s1, 70);
            }
            I(s1, 0x558) = I(o, 0x544) * 4;
        }
    }
    if (I(s1, 0x34C) != -1) {
        I(o, 0x534) = I(s1, 0x34C);
        I(o, 0x530) = 1;
        F(o, 0x4F4) = F(s1, 0x40) * 128.0f - F(s1, 0x334) * 512.0f;
        F(o, 0x4F8) = F(s1, 0x44) * 128.0f - F(s1, 0x338) * 512.0f;
        F(o, 0x4FC) = F(s1, 0x48) * 128.0f - F(s1, 0x33C) * 512.0f;
        I(o, 0x538) = 0;
        VV(o, 0xC) = VV(s1, 0x10);
        I(s1, 0x34C) = -1;
        n = 0;
        switch (I(o, 0x534)) {
        case 18:
            FN(o, 0) = func_80118600;
            FN(o, 4) = func_80118BE8;
            I(o, 0x568) = 0;
            F(o, 0x56C) = 0.0f;
            I(o, 0x578) = 0;
            I(o, 0x574) = 5;
            F(o, 0x570) = -90.0f;
            break;
        case 27:
            FN(o, 0) = func_8011FE6C;
            FN(o, 4) = func_801206E0;
            I(o, 0x59C) = 0;
            I(o, 0x5A0) = 0;
            F(o, 0x5A4) = 0.0f;
            I(o, 0x5A8) = 0;
            B(o, 0x558) = 255;
            B(o, 0x559) = 255;
            B(o, 0x55A) = 255;
            F(o, 0x56C) = 0.0f;
            I(o, 0x574) = 0;
            F(o, 0x57C) = 0.0f;
            F(o, 0x55C) = F(o, 0xC);
            F(o, 0x560) = F(o, 0x10);
            F(o, 0x564) = F(o, 0x14);
            F(o, 0x570) = 1.0f;
            F(o, 0x568) = 2250000.0f;
            F(o, 0x578) = 0.7f;
            break;
        case 3:
            n += 2;
        case 2:
            n += 2;
        case 1:
            n += 2;
        case 0:
            n += 2;
            FN(o, 0) = func_801126FC;
            FN(o, 4) = func_80112FE8;
            I(o, 0x5DC) = 30;
            I(o, 0x5D8) = 0;
            I(o, 0x5C8) = 0;
            I(o, 0x5B8) = 0;
            I(o, 0x5BC) = 0;
            I(o, 0x5C0) = 0;
            I(o, 0x5C4) = 0;
            I(o, 0x5CC) = n;
            I(o, 0x5D0) = 0;
            B(o, 0x558) = 0;
            B(o, 0x559) = 255;
            B(o, 0x55A) = 0;
            F(o, 0x56C) = 0.0f;
            I(o, 0x574) = 0;
            F(o, 0x57C) = 0.0f;
            B(o, 0x58C) = 0;
            B(o, 0x58D) = 255;
            B(o, 0x58E) = 0;
            F(o, 0x55C) = F(o, 0xC);
            F(o, 0x560) = F(o, 0x10);
            F(o, 0x564) = F(o, 0x14);
            F(o, 0x570) = 1.0f;
            F(o, 0x568) = 5625.0f;
            F(o, 0x578) = 0.7f;
            F(o, 0x590) = F(o, 0xC);
            F(o, 0x594) = F(o, 0x10);
            F(o, 0x598) = F(o, 0x14);
            I(o, 0x5A0) = 0;
            F(o, 0x5A4) = 1.0f;
            I(o, 0x5A8) = 0;
            F(o, 0x59C) = 5625.0f;
            F(o, 0x5AC) = 0.7f;
            F(o, 0x5B0) = 0.0f;
            break;
        case 19:
            FN(o, 0) = func_801213C8;
            FN(o, 4) = func_80121D90;
            I(o, 0x598) = 0;
            I(o, 0x59C) = 0;
            break;
        case 21:
            FN(o, 0) = func_801234E0;
            FN(o, 4) = func_801239CC;
            I(o, 0x584) = 2;
            I(o, 0x580) = 0;
            I(o, 0x588) = 16;
            break;
        case 14:
            FN(o, 0) = func_8011B944;
            FN(o, 4) = func_8011C100;
            I(o, 0x554) = 0;
            I(o, 0x558) = 0;
            F(o, 0x55C) = 0.0f;
            F(o, 0x560) = 0.0f;
            I(o, 0x564) = 0;
            I(o, 0x568) = 0;
            F(o, 0x550) = 20.0f;
            break;
        case 15:
            FN(o, 0) = func_80119FDC;
            FN(o, 4) = func_8011A400;
            I(o, 0x598) = 0;
            I(o, 0x59C) = 0;
            break;
        case 20:
            FN(o, 0) = func_8011AAF0;
            FN(o, 4) = func_8011B2F0;
            F(o, 0x568) = D_8015BD50[K(s1)].a;
            F(o, 0x56C) = D_8015BD50[K(s1)].b;
            F(o, 0x570) = D_8015BDF8[K(s1)].a;
            F(o, 0x574) = D_8015BDF8[K(s1)].b;
            F(o, 0x578) = F(o, 0x568);
            F(o, 0x57C) = F(o, 0x56C);
            F(o, 0x580) = 0.0f;
            break;
        case 22:
            FN(o, 0) = func_8011D57C;
            FN(o, 4) = func_8011DE68;
            F(o, 0x580) = D_8015BD50[K(s1)].a;
            F(o, 0x584) = D_8015BD50[K(s1)].b;
            F(o, 0x588) = D_8015BDF8[K(s1)].a;
            F(o, 0x58C) = D_8015BDF8[K(s1)].b;
            F(o, 0x590) = F(o, 0x580);
            F(o, 0x594) = F(o, 0x584);
            I(o, 0x598) = 0;
            break;
        case 17:
            FN(o, 0) = func_801229D8;
            FN(o, 4) = func_80122EA0;
            F(o, 0x58C) = 60.0f;
            F(o, 0x590) = 60.0f;
            break;
        case 28:
            FN(o, 0) = func_8011F344;
            FN(o, 4) = func_8011F850;
            F(o, 0x55C) = 0.0f;
            F(o, 0x560) = 0.0f;
            I(o, 0x564) = 32;
            f = 100.0f;
            for (i = 0; i < 10; i++) {
                I(o, 0x568 + i * 4) = 0;
                F(o, 0x590 + i * 4) = f;
                I(o, 0x5B8 + i * 4) = i * 8;
                f = -f;
            }
            break;
        case 25:
            FN(o, 0) = func_8011363C;
            FN(o, 4) = func_80113F74;
            I(o, 0x5AC) = 0;
            F(o, 0x5B0) = 0.0f;
            B(o, 0x558) = 255;
            B(o, 0x559) = 0;
            B(o, 0x55A) = 255;
            F(o, 0x56C) = 0.0f;
            I(o, 0x574) = 0;
            F(o, 0x57C) = 0.0f;
            F(o, 0x5A8) = -90.0f;
            F(o, 0x5B4) = 1.0f;
            F(o, 0x584) = 0.05f;
            F(o, 0x588) = 0.05f;
            F(o, 0x58C) = 0.05f;
            F(o, 0x55C) = F(o, 0xC);
            F(o, 0x560) = F(o, 0x10);
            F(o, 0x564) = F(o, 0x14);
            F(o, 0x570) = 1.0f;
            F(o, 0x568) = 22500.0f;
            F(o, 0x578) = 0.7f;
            break;
        case 4:
        case 5:
        case 6:
            FN(o, 0) = func_8011471C;
            FN(o, 4) = func_80115120;
            I(o, 0x5BC) = 0;
            I(o, 0x5C0) = 0;
            F(o, 0x5B4) = -25.0f;
            F(o, 0x5B0) = -25.0f;
            break;
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            FN(o, 0) = func_801159A4;
            FN(o, 4) = func_801161AC;
            I(o, 0x568) = 0;
            F(o, 0x56C) = 0.0f;
            F(o, 0x570) = 0.0f;
            I(o, 0x574) = 0;
            F(o, 0x578) = -20.0f;
            I(o, 0x584) = D_8015BEA0[I(o, 0x534) - 7];
            I(o, 0x588) = D_8015BEA0[I(o, 0x534) - 7];
            F(o, 0x57C) = 0.0f;
            F(o, 0x580) = 0.0f;
            break;
        case 12:
        case 13:
            FN(o, 0) = func_80116940;
            FN(o, 4) = func_80117060;
            I(o, 0x598) = 0;
            I(o, 0x59C) = 0;
            I(o, 0x5A0) = 0;
            F(o, 0x5A4) = 0.0f;
            I(o, 0x5A8) = 0;
            I(o, 0x5AC) = I(o, 0x534);
            break;
        case 23:
            FN(o, 0) = func_80117750;
            FN(o, 4) = func_80117F64;
            I(o, 0x568) = 0;
            F(o, 0x56C) = 0.0f;
            F(o, 0x570) = 0.0f;
            I(o, 0x574) = 0;
            I(o, 0x578) = 0;
            F(o, 0x57C) = 0.0f;
            F(o, 0x580) = 0.0f;
            break;
        case 24:
            FN(o, 0) = func_80119260;
            FN(o, 4) = func_801198FC;
            F(o, 0x590) = 0.0f;
            F(o, 0x594) = 26.0f;
            F(o, 0x598) = -110.0f;
            break;
        case 29:
            FN(o, 0) = func_8011C930;
            FN(o, 4) = func_8011CEE0;
            I(o, 0x574) = 9;
            F(o, 0x570) = 0.0f;
            I(o, 0x578) = 10;
            F(o, 0x568) = -30.0f;
            F(o, 0x56C) = 20.0f;
            break;
        case 26:
            FN(o, 0) = func_8011E4C0;
            FN(o, 4) = func_8011EC50;
            B(o, 0x558) = 255;
            B(o, 0x559) = 255;
            B(o, 0x55A) = 255;
            I(o, 0x5C4) = 0;
            I(o, 0x5D0) = 0;
            F(o, 0x56C) = 0.0f;
            I(o, 0x574) = 0;
            I(o, 0x57C) = 1;
            F(o, 0x5C0) = 90.0f;
            F(o, 0x55C) = F(o, 0xC);
            F(o, 0x560) = F(o, 0x10);
            F(o, 0x564) = F(o, 0x14);
            F(o, 0x570) = 1.0f;
            F(o, 0x568) = 1000000.0f;
            F(o, 0x578) = 0.7f;
            break;
        case 30:
            FN(o, 0) = func_80123FE4;
            FN(o, 4) = func_80124B7C;
            I(o, 0x598) = 0;
            VV(o, 0x568) = VV(s1, 0x334);
            VV(o, 0x580) = VV(s1, 0x334);
            I(o, 0x59C) = 0;
            I(o, 0x5A0) = 0;
            I(o, 0x5A4) = -1;
            break;
        }
    }
}
