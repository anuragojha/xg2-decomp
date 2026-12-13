/* Shared struct layouts recovered while matching. Typedefs only (no globals),
   so including this everywhere cannot change code generation.
   Field names marked "?" are guesses; offsets are verified by matched functions. */

typedef struct { f32 x, y, z; } Vec3f;

/* ---- Menus (overlay_1) ---------------------------------------------------- */

/* One selectable option of a menu item (8 bytes). */
typedef struct {
    s32 value;      /* passed to func_800C9704 / compared to func_80061884() */
    s8 arg;         /* 0x04 */
    u8 pad5[3];
} MenuOpt;

/* Menu item passed as arg1 to the item callbacks (func_800C9DE8, func_800CA014,
   func_800CA29C, func_800CAF98, func_800D3E24 ...). */
typedef struct {
    u8 pad0[0x0C];
    MenuOpt *P32 opts;  /* 0x0C */
    s32 numOpts;    /* 0x10 */
    s32 sel[4];     /* 0x14, current option per player */
    u16 imgId;      /* 0x24 */
} MenuItem;

/* Menu entry, 0x34 bytes; arrays end with fn == NULL (func_800D91E4 draw passes,
   func_800D8D9C cursor move, func_800D8100). */
typedef struct {
    s32 (*P32 fn)();    /* item callback, called as fn(menu, i, msg, data, ...) */
    s32 x, y, w, h; /* 0x04 */
    u8 pad14[0x10];
    u16 f24;        /* 0x24 */
    u16 flags;      /* 0x26: 1 = cursor, 4 = hidden, 0x40 = second pass */
    u8 pad28[0x0C];
} MenuEntry;

/* arg3 of the item callbacks for msg 15 (box size). */
typedef struct {
    f32 w, h;       /* scaled by the callbacks */
    s32 f8, fC;     /* set to 4 */
} MenuBox;

/* ---- Notification list (func_800D7C84, func_800D8100), 32 bytes ------------ */
typedef struct {
    s32 idA, idB;   /* key pair matched by func_800D8100 */
    s32 count;      /* 0x08 */
    s32 state;      /* 0x0C, -1 = done */
    s32 f10;        /* 0x10 */
    s32 timer;      /* 0x14, counts down */
    s32 alpha;      /* 0x18, 0..255 fade */
    s32 fading;     /* 0x1C */
} ListRec;

/* ---- Cameras (func_800B7308) --------------------------------------------- */
typedef struct {                /* 40 bytes */
    s32 i0, i4, i8, iC, i10, i14;
    f32 f18, f1C, f20, f24;
} CamPreset;

typedef struct {                /* 0x78 bytes, array D_800E4448[4] */
    s32 active;                 /* 0x00 */
    s32 f4;
    s32 f8;                     /* 0x08, preset not applied when set */
    s32 fC;
    CamPreset cur;              /* 0x10 */
    CamPreset saved;            /* 0x38 */
    u8 pad60[0x18];
} Camera;

/* ---- Track nodes, 0x38 bytes (func_800F13E4, func_800F1B64) --------------- */
typedef struct {
    u8 pad0[0x18];
    u16 flags;                  /* 0x18, low 15 bits = node index */
    u8 pad1A[5];
    u8 col[3];                  /* 0x1F, ambient colour */
    u8 pad22[0x16];
} TrackNode;

/* ---- Controller state, 0x24 bytes (func_800DC2A4) ------------------------- */
typedef struct {
    u8 pad0[0x10];
    u32 held;                   /* 0x10 ? */
    u32 pressed;                /* 0x14 ? */
    u8 pad18[0x0C];
} Controller;
