typedef struct { s32 x, y, w, h; } RCT;
extern u8 D_80173CC0[], D_800E7BF8[], D_80182258[];
void func_80065224();
void func_80063F18(s32);
void func_80066574();
void func_80065274();

void func_80109988(RCT * P32 r) {
    s32 x0, x1, y0, y1;
    u8 *g; s32 cx, cy;

    x0 = r->x;
    if (x0 < 16) {
        x0 = 16;
    }
    x1 = r->x + r->w;
    if (x1 > 304) {
        x1 = 304;
    }
    y0 = r->y;
    if (y0 < 12) {
        y0 = 12;
    }
    y1 = r->y + r->h;
    if (y1 > 228) {
        y1 = 228;
    }
    cx = (x0 + x1) / 2;
    cy = (y0 + y1) / 2;
    g = D_80173CC0;
    func_80065224(g);
    func_80063F18(0);
    func_80066574(g, D_800E7BF8, 0, 16, 0xFFFFFF, cx, cy, 1, 1, D_80182258);
    func_80065274(g);
}