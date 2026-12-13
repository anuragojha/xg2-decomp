typedef struct { u8 pad0[0x298]; Vec3f f298; u8 pad2A4[0x2F4]; s32 f598; } PR; typedef struct { u8 pad0[0xC]; Vec3f pos; u8 pad18[0xC]; PR *P32 p; u8 pad28[4]; Vec3f pt[10]; Vec3f v[10]; s16 life[10]; s16 head, on; } TR; extern s32 D_8017CC58; s32 func_8012EC2C(TR *, PR *, Vec3f *); void func_8012EF5C(TR * P32 t) {
    Vec3f hit, nv, cur, st;
    PR *p = t->p;
    s32 i, j;
    s32 k;
    if (p->f598 == 1) {
        for (j = 9; j >= 0; j--) t->life[j] = 0;
        t->head = 0;
        t->on = 0;
    }
    for (i = 0; i < D_8017CC58; i++) {
        for (j = 0; j < 10; j++) {
            if (t->life[j] != 0) {
                t->life[j]--;
                t->pt[j].x += t->v[j].x * D_8017CC58;
                t->pt[j].y += t->v[j].y * D_8017CC58;
                t->pt[j].z += t->v[j].z * D_8017CC58;
            }
        }
    }
    if (func_8012EC2C(t, p, &hit) != 0) {
    nv.x = -p->f298.x;
    nv.y = -p->f298.y;
    nv.z = -p->f298.z;
    t->pos = hit;
    if (t->on == 0 || D_8017CC58 == 1) {
        if (--t->head < 0) t->head = 9;
        t->pt[t->head] = hit;
        t->life[t->head] = 10;
        t->v[t->head] = nv;
        t->on = 1;
        return;
    }
    cur = t->pt[t->head];
    st.x = (hit.x - cur.x) / D_8017CC58;
    st.y = (hit.y - cur.y) / D_8017CC58;
    st.z = (hit.z - cur.z) / D_8017CC58;
    k = 11 - D_8017CC58;
    for (i = 0; i < D_8017CC58; i++) {
        cur.x += st.x;
        cur.y += st.y;
        cur.z += st.z;
        if (--t->head < 0) t->head = 9;
        t->pt[t->head] = hit;
        t->v[t->head] = nv;
        t->life[t->head] = k++;
    }
    } else {
        t->on = 0;
    }
}
