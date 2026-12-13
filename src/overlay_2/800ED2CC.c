f32 sqrtf(f32);

s32 func_800ED2CC(Vec3f * P32 o, Vec3f * P32 c, Vec3f * P32 d, f32 r) {
    Vec3f e;
    Vec3f pad;
    f32 a, b, cc, disc, t;

    e.x = c->x - o->x;
    e.y = c->y - o->y;
    e.z = c->z - o->z;
    a = d->x * d->x + d->y * d->y + d->z * d->z;
    b = 2.0f * d->x * e.x + 2.0f * d->y * e.y + 2.0f * d->z * e.z;
    cc = e.x * e.x + e.y * e.y + e.z * e.z - r * r;
    disc = b * b - 4.0f * a * cc;
    if (disc <= 0.01f) {
        return 0;
    }
    disc = sqrtf(disc);
    t = (-b - disc) / (a + a);
    if (t < 0.0f || 1.0f < t) {
        return 0;
    }
    return 1;
}