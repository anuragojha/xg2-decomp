typedef struct { s32 maxVVoices, maxPVoices, maxUpdates, maxFXbusses; void *P32 dmaproc; void *P32 heap; s32 outputRate; u8 fxType; s32 *P32 params; } SynCfg;
typedef struct { s32 maxVoices, maxEvents; u8 maxChannels, debugFlags; void *P32 heap; void *P32 initOsc, *P32 updateOsc, *P32 stopOsc; } SeqCfg;
typedef struct { s32 maxSounds, maxStates; void *P32 heap; } SndCfg;
typedef struct { s32 f0; s16 f4; u8 pad[14]; } SE;
typedef struct { u8 pad[0xAFC]; s32 fAFC, fB00, fB04; } GS;
typedef struct { u8 pad[4]; u8 *P32 f4; u8 pad8[4]; s32 fC; } BK;
extern u8 D_8017EFC8[], D_8017F008[], D_8017EFE8[], D_8017F328[], D_8017F378[], D_8017F338[], D_8017F388[];
extern void *P32 D_8017F434;
extern void *P32 D_8017F370[2];
extern void *P32 D_8017F438[3];
extern s32 D_8004B674, D_8004B670, D_8004B664, D_8004B660, D_8004B678, D_8004B668, D_8004B680;
extern BK *P32 D_801808F0, *P32 D_801808F4;
extern s32 *P32 D_801808EC;
extern void *P32 D_801808F8;
extern SynCfg D_8017F3D8;
extern SeqCfg D_8017F408;
extern SndCfg D_8017F428;
extern s32 D_801808E0, D_801808E4, D_801808DC;
extern s32 D_80092AB0[];
extern void *P32 D_800927E4, *P32 D_800927F0;
extern u8 *P32 D_800927EC;
extern BK *P32 D_800927F4;
extern s32 D_801839A8;
extern SE D_80180908[];
extern GS D_80182EA8;
void *P32 func_8004D4A8(s32);
void func_8007BCD8(u8 *, u8 *, s32);
void func_8007DAD8(u8 *, void *, s32);
void func_8007BCA8(void);
void func_8008E518(u8 *, s32, s32, s32, void *, s32, u8 *);
void func_8007CD08(u8 *, void *, s32);
s32 func_800866E8(s32);
void func_8005BF64();
void func_8007DAA4(u8 *, SynCfg *);
void func_8007FBD8(void *, SeqCfg *);
void func_8007D8CC(void *, s32);
void func_8007E9D8(void *, u8 *);
void func_8007EA18(void *, u8, u8);
void func_800822DC(void *, SndCfg *);
void func_8007BA98(void *, s32);
void func_8005C8D4(s32);
void func_8005C8EC(s32, s32);
void func_8005CF84(s32);
void func_8005CF9C(s32);

void func_8005C0BC(void) {
    s32 size;
    s32 i, n;
    f32 f;

    func_8007BCD8(D_8017EFC8, D_8017F008, 200);
    func_8007BCD8(D_8017EFE8, D_8017F328, 1);
    func_8007DAD8(D_8017F378, func_8004D4A8(0xB400), 0xB400);
    D_8017F434 = func_8004D4A8(20000);
    D_8017F370[0] = func_8004D4A8(64);
    D_8017F370[1] = func_8004D4A8(64);
    D_8017F438[0] = func_8004D4A8(2048);
    D_8017F438[1] = func_8004D4A8(2048);
    D_8017F438[2] = func_8004D4A8(2048);
    size = D_8004B674;
    D_801808F0 = func_8004D4A8(size);
    func_8007BCA8();
    func_8008E518(D_8017F338, 0, 0, D_8004B670, D_801808F0, size, D_8017EFC8);
    func_8007CD08(D_8017EFC8, 0, 1);
    size = D_8004B664;
    D_801808F4 = func_8004D4A8(size);
    func_8007BCA8();
    func_8008E518(D_8017F338, 0, 0, D_8004B660, D_801808F4, size, D_8017EFC8);
    func_8007CD08(D_8017EFC8, 0, 1);
    D_8017F3D8.outputRate = func_800866E8(22050);
    f = D_8017F3D8.outputRate * 0.016666668f;
    D_801808E0 = f;
    if (D_801808E0 < f) {
        D_801808E0++;
    }
    if (D_801808E0 & 0xF) {
        D_801808E0 = (D_801808E0 & ~0xF) + 16;
    }
    D_8017F3D8.maxVVoices = 44;
    D_8017F3D8.maxPVoices = 36;
    D_8017F3D8.maxUpdates = 256;
    D_8017F3D8.dmaproc = func_8005BF64;
    D_8017F3D8.fxType = 6;
    D_8017F3D8.params = D_80092AB0;
    D_8017F3D8.heap = D_8017F378;
    D_801808E4 = D_801808E0 - 16;
    func_8007DAA4(D_8017F388, &D_8017F3D8);
    D_8017F408.maxVoices = 16;
    D_8017F408.maxEvents = 256;
    D_8017F408.maxChannels = 16;
    D_8017F408.heap = D_8017F378;
    D_8017F408.initOsc = 0;
    D_8017F408.updateOsc = 0;
    D_8017F408.stopOsc = 0;
    func_8007FBD8(D_800927E4, &D_8017F408);
    func_8007D8CC(D_801808F0, D_8004B678);
    D_800927EC = D_801808F0->f4;
    func_8007E9D8(D_800927E4, D_800927EC);
    for (i = 0; i < 16; i++) {
        func_8007EA18(D_800927E4, i, 16 - i);
    }
    D_8017F428.maxSounds = 28;
    D_8017F428.maxStates = 256;
    D_8017F428.heap = D_8017F378;
    func_800822DC(D_800927F0, &D_8017F428);
    func_8007D8CC(D_801808F4, D_8004B668);
    D_800927F4 = (BK *)D_801808F4->f4;
    D_801808DC = D_800927F4->fC;
    D_801808EC = func_8004D4A8(14336);
    func_8007BCA8();
    func_8008E518(D_8017F338, 0, 0, D_8004B680, D_801808EC, 4, D_8017EFC8);
    func_8007CD08(D_8017EFC8, 0, 1);
    func_8007BA98(D_801808EC, 4);
    i = *D_801808EC;
    n = i * 16;
    D_801808F8 = func_8004D4A8(n);
    func_8008E518(D_8017F338, 0, 0, D_8004B680 + 8, D_801808F8, n, D_8017EFC8);
    func_8007CD08(D_8017EFC8, 0, 1);
    func_8007BA98(D_801808F8, n);
    func_8005C8D4(D_801839A8);
    func_8005C8EC(120, 0);
    for (i = 0; i < 28; i++) {
        D_80180908[i].f0 = 0;
        D_80180908[i].f4 = 0;
    }
    func_8005CF84(D_80182EA8.fAFC);
    func_8005CF9C(D_80182EA8.fB04);
}
