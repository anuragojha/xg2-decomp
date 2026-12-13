typedef struct { s16 x, y, z, flag; s16 s, t; u8 r, g, b, a; } VT; typedef struct { u8 pad[36]; VT *P32 vtx[2]; } O; extern f32 D_8015C648[10], D_8015C670[10], D_8015C698[10]; void func_80126C40(O * P32 o, s32 mode) {
    s32 k, i, j;
    f32 f;
    for (k = 0; k < 2; k++) {
        for (j = 0; j < 10; j++) {
            for (i = 0; i < 10; i++) {
                if (mode == 1) {
                    do {
                        o->vtx[k][j * 10 + i].x = (i * 20 - 90) * D_8015C670[j];
                    } while (0);
                    f = D_8015C698[9 - j];
                }  else {
                    f = D_8015C648[9 - j];
                    do {
                        o->vtx[k][j * 10 + i].x = (i * 20 - 90) * D_8015C648[j];
                    } while (0);
                }
                o->vtx[k][j * 10 + i].y = f * 180.0f;
                o->vtx[k][j * 10 + i].z = 0;
                o->vtx[k][j * 10 + i].flag = 0;
                if (i == 0 || j == 0 || i == 9 || j == 9) o->vtx[k][j * 10 + i].a = 0;
                else if (i == 1 || j == 1 || i == 8 || j == 8) o->vtx[k][j * 10 + i].a = 128;
                else o->vtx[k][j * 10 + i].a = 255;
            }
        }
    }
}
