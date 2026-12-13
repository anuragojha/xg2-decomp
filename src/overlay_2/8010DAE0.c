typedef struct { Vec3f d; f32 pad; } PD; typedef struct { u8 pad0[0x2328]; PD dir[50]; s16 used[50]; s16 cnt; } POOL; typedef struct { u8 pad0[0x64]; Vec3f p64, p70; f32 f7C, f80, f84; u8 pad88[0xC]; s16 slot[5]; s16 f9E; u8 padA0[4]; s16 type; } OB; extern POOL D_80168FC0; extern s16 D_8016B66C; s16 func_8007B768(s32); s16 func_80079F28(s32); void func_80056788(f32 *, f32 *, f32 *); void func_8010DAE0(OB * P32 o) {
    f32 d[3];
    f32 step, spread, a, aa, bb;
    s32 i, n, k, cnt;
    s16 *sl;
    { s16 m = -1; for (i = 4; i >= 0; i--) o->slot[i] = m; }
    if (D_8016B66C == 50) return;
    spread = 0.0f;
    step = 0.0f;
    switch (o->type) {
        case 4: step = 13107.2f;
        spread = 42.0f;
        o->f7C = 250.0f;
        o->f84 = 12.0f;
        n = 5;
        break;
        case 3: step = 21845.334f;
        spread = 40.0f;
        o->f7C = 200.0f;
        o->f84 = 15.0f;
        n = 3;
        break;
        case 0: case 6: o->f7C = 150.0f;
        o->f84 = 12.0f;
        n = 1;
        break;
        case 5: case 9: o->f7C = 500.0f;
        o->f84 = 12.0f;
        n = 1;
        break;
        default: o->f7C = 150.0f;
        o->f84 = 20.0f;
        n = 1;
        break;
    }
    cnt = 0;
    sl = o->slot;
    o->p70 = o->p64;
    o->f80 = 10.0f;
    for (i = 0; i < 50; i++) {
        if (D_80168FC0.used[i] == 0) {
            D_80168FC0.cnt++;
            D_80168FC0.used[i] = 1;
            o->slot[cnt] = i;
            cnt++;
            if (spread != 0.0f) {
                k = (u16)(s32)(i * step);
                a = func_8007B768(k);
                d[0] = func_80079F28(k);
                d[2] = 0.0f;
                d[1] = a * 3.0517578e-05f;
                func_80056788(&d[0], &d[1], &d[2]);
                d[0] *= spread;
                d[1] *= spread;
                d[2] *= spread;
                D_80168FC0.dir[i].d.x = d[0];
                D_80168FC0.dir[i].d.y = d[1];
                D_80168FC0.dir[i].d.z = d[2];
            }  else {
                D_80168FC0.dir[i].d.x = 0.0f;
                D_80168FC0.dir[i].d.y = 0.0f;
                D_80168FC0.dir[i].d.z = 0.0f;
            }
            if (--n == 0) break;
        }
    }
    o->f9E = cnt;
}
