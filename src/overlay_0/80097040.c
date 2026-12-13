typedef struct { s32 f0, f4, f8; u8 padC[0xC]; s32 f18; s16 f1C, f1E; s32 f20; } LR;
extern s32 D_8017CA50[], D_801747D0[];
extern s32 D_800B29D0[];
extern s32 D_80091E68, D_80090D08, D_80090D00, D_80090CF8, D_8017C8A4, D_80184580, D_80091FD4, D_800B2D68, D_801748D8;
extern LR *P32 D_8018D328;
extern u8 D_80090000[];
void *P32 func_8004D4A8(s32);
u8 *P32 func_800ABE28(s32);
s32 func_800ABD7C(s32);
void func_80129DF8(void);
void func_800EC7E8(void);
void func_8009D9B0(void);
void func_800FF8E0(void);
void func_8010B8C8(void);
void func_800A87EC(void);
void func_800EAFE8(s32);
s32 func_800EB0E8(u8 *, s32, s32);
s32 func_8009B928(u8 *);
s32 func_800EFCC8(u8 *);
s32 func_8009C9D0(u8 *);
s32 func_800A6C8C(u8 *, s32, s32, s32);
s32 func_8012CE18(u8 *);
s32 func_800A89C8(u8 *);
s32 func_8012D5E0(u8 *);
s32 func_800A92A8(u8 *);
s32 func_8012F650(u8 *);
s32 func_801329C0(u8 *);
s32 func_800E9BB8(u8 *);
s32 func_800EA170(u8 *);
s32 func_80146A4C(u8 *);
#ifdef TARGET_PC
void xg2_test_weapon_load(void);
void xg2_refill_load(void);
#endif

void func_80097040(void) {
    s32 done = 0;
    s32 i;
    s32 *p;
    u8 *s;
    s32 m1, m0, m2;
    LR *r;

    i = 127;
    p = D_8017CA50 + i;
    for (; i >= 0; i--) {
        *p-- = 0;
    }
    i = 255;
    p = D_801747D0 + i;
    for (; i >= 0; i--) {
        *p-- = 0;
    }
    s = func_800ABE28(D_800B29D0[D_80091E68]);
    m0 = D_80090D08;
    m1 = D_80090D00;
    m2 = D_80090CF8;
    r = func_8004D4A8(36);
    if (r == 0) {
        D_8018D328 = 0;
        return;
    }
    D_8017C8A4 = 0;
    D_8018D328 = r;
    r->f0 = 0;
    r->f4 = 0;
    r->f8 = 0;
    r->f18 = 0;
    r->f1C = -0x8000;
    r->f1E = 0;
    if (s == 0) {
        return;
    }
    func_80129DF8();
    D_801748D8 = func_800ABD7C(0x10074);
    D_800B2D68 = 0;
    func_800EC7E8();
    while (!done) {
        switch (*s) {
        case 0:
            s += func_800EB0E8(s, 0, -1);
            break;
        case 1:
            s += func_8009B928(s);
            break;
        case 2:
            s += func_800EFCC8(s);
            break;
        case 3:
            s += func_8009C9D0(s);
            break;
        case 4:
        case 5:
            break;
        case 6:
            s += func_800A6C8C(s, 0, 0, 0);
            break;
        case 7:
            s += func_800A6C8C(s, 1, 0, 0);
            break;
        case 8:
            s += func_8012CE18(s);
            break;
        case 9:
            s += func_800A89C8(s);
            break;
        case 10:
        case 14:
            s += func_8012D5E0(s);
            break;
        case 13:
        case 15:
        case 18:
            break;
        case 16:
            s += func_800A92A8(s);
            break;
        case 21:
            s += func_8012F650(s);
            break;
        case 22:
            s += func_801329C0(s);
            break;
        case 23:
            s += func_800E9BB8(s);
            break;
        case 24:
            s += func_800EA170(s);
            break;
        case 25:
        case 26:
            s += func_80146A4C(s);
            break;
        case 255:
        default:
            done = 1;
            break;
        }
    }
    func_8009D9B0();
    func_800FF8E0();
    func_8010B8C8();
    func_800A87EC();
    if (D_80184580 == 1 && D_80091E68 == 11) {
        func_800EAFE8(26);
    }
#ifdef TARGET_PC
    xg2_test_weapon_load(); /* tests: XG2_FORCE_WEAPON=N loads weapon N's models, as a level with it does */
    xg2_refill_load();      /* Cheats > Weapon refill: every item's models, kept apart (port/src/menu.cpp) */
#endif
    D_80091FD4 = (D_80090D08 - m0) + (D_80090D00 - m1) + (D_80090CF8 - m2);
}
