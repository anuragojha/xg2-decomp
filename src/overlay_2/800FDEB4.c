s32 func_800FDEB4(s16 * P32 v0, s16 * P32 v1, s16 * P32 v2, Vec3f * P32 p, u16 fl) {
    f32 ax, bx, cx, ay, by, cy;

    if (fl & 0x80) {
        ax = v0[1] - p->y;
        bx = v1[1] - p->y;
        cx = v2[1] - p->y;
    } else {
        ax = v0[0] - p->x;
        bx = v1[0] - p->x;
        cx = v2[0] - p->x;
    }
    if (fl & 0x40) {
        ay = v0[1] - p->y;
        by = v1[1] - p->y;
        cy = v2[1] - p->y;
    } else {
        ay = v0[2] - p->z;
        by = v1[2] - p->z;
        cy = v2[2] - p->z;
    }
    if (ax * (by - ay) > (bx - ax) * ay) {
        return 1;
    }
    if (bx * (cy - by) > (cx - bx) * by) {
        return 2;
    }
    if (cx * (ay - cy) > (ax - cx) * cy) {
        return 3;
    }
    return 0;
}