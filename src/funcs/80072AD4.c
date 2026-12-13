typedef struct { s32 f0;
u8 pad[32]; } T36;
typedef struct { u8 b[104]; } PFS;
typedef struct { u32 size; s32 game;
u16 company;
u8 ext[4];
u8 name[16];
u8 pad[2]; } ST;
typedef struct { u8 pad[0x160]; s32 n; s32 f164; s32 f168; s32 f16C; s32 f170;
u8 pad2[0x17C - 0x174]; PFS pfs[4]; s32 v[4]; s32 w[4]; s32 x[4]; s32 y[4]; } Q2;
extern Q2 D_801887D0;
extern u16 D_80093EC0;
extern s32 D_80093EC4;
extern u8 D_80093ECC[], D_80093EC8[];
u32 func_800705D0();
u16 func_80063730();
u8 *P32 func_800639B0();
void func_80061AC8();
s32 func_80070560();
void func_800716E4();
s32 func_8008B088();
s32 func_8008AD98();
s32 func_80072340();
s32 func_8008A288();
s32 func_800884E8();
s32 func_8008A994();
s32 func_80070F50();
void func_80063878();

void func_80072AD4(T36 * P32 a0, s32 chan, s32 len, void (* P32 fill)(u8 *)) {
    u32 size;
    u16 h;
    u8 *buf;
    u8 *end;
    s32 fno, r;
    ST st;
    PFS *p;

    size = func_800705D0(len);
    h = func_80063730(size);
#ifdef TARGET_PC
    /* the save is the N64's bytes (port/src/ultra.cpp keeps it as an N64 .mpk): padding words and the
       checksum big-endian, as the N64 stores them */
    func_80061AC8(func_800639B0(h), 0xEFBEADDE, size >> 2);
#else
    func_80061AC8(func_800639B0(h), 0xDEADBEEF, size >> 2);
#endif
    buf = func_800639B0(h);
    end = func_800639B0(h) + size;
    PC_FN(fill)(buf);
#ifdef TARGET_PC
    {
        u32 c = func_80070560(buf, size - 4);
        end[-4] = c >> 24;
        end[-3] = c >> 16;
        end[-2] = c >> 8;
        end[-1] = c;
    }
#else
    ((s32 *)end)[-1] = func_80070560(buf, size - 4);
#endif
    D_801887D0.f170 = 0;
retry:
    D_801887D0.f168 = 1;
    if (D_801887D0.v[chan] != 2 || D_801887D0.y[chan] != 0) {
        func_800716E4(a0, chan, 2);
        if (D_801887D0.v[chan] != 2) {
            D_801887D0.f168 = 0;
        }
    }
    if (D_801887D0.f168 == 0) {
        goto fail;
    }
    p = &D_801887D0.pfs[chan];
    r = func_8008B088(p, D_80093EC0, D_80093EC4, D_80093ECC, D_80093EC8, &fno);
    switch (r) {
    case 0:
        if (func_80072340(func_8008AD98(p, fno, &st), chan, size) != 0) {
            goto retry;
        }
        if (D_801887D0.f168 == 0) {
            goto fail;
        }
        if (st.size == size) {
            goto write;
        }
        if (func_80072340(func_8008A288(p, D_80093EC0, D_80093EC4, D_80093ECC, D_80093EC8), chan, size) != 0) {
            goto retry;
        }
        if (D_801887D0.f168 == 0) {
            goto fail;
        }
        if (func_80072340(func_800884E8(p, D_80093EC0, D_80093EC4, D_80093ECC, D_80093EC8, size, &fno), chan, size) != 0) {
            goto retry;
        }
        break;
    case 5:
        if (func_80072340(func_800884E8(p, D_80093EC0, D_80093EC4, D_80093ECC, D_80093EC8, size, &fno), chan, size) != 0) {
            goto retry;
        }
        break;
    default:
        if (func_80072340(r, chan, size) != 0) {
            goto retry;
        }
        D_801887D0.f168 = 0;
        break;
    }
write:
    if (D_801887D0.f168 == 0) {
        goto fail;
    }
    if (func_80072340(func_8008A994(&D_801887D0.pfs[chan], fno, 1, 0, size, func_800639B0(h)), chan, size) != 0) {
        goto retry;
    }
    if (D_801887D0.f168 != 0) {
        goto done;
    }
fail:
    func_80070F50(86, chan, 0, 0, 0, 0, 0);
done:
    func_80063878(h);
    D_801887D0.n--;
}
