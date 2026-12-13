/* port/include/data_types.h: the real types of globals the game C only declares loosely (e.g. as u8[]).
 * Read by port/gen_data.py, ahead of the game's own declarations, to convert their data from the ROM:
 * pointers relocated, numbers byte-swapped per field. One declaration per global; an array size limits the
 * conversion to that many elements (bytes after it are copied unconverted). Not compiled into anything. */

/* task descriptor run by the game's task manager (func_800625C0): callbacks + run period in frames */
typedef struct {
    void (*init)(void *);
    void (*kill)(void *);
    void (*update)(void *, s32);
    void (*draw)(void *, s32);
    u8 period;
} TaskDesc;

/* front-end attract scenes (overlay 1, driven by func_800BF7B8 through D_800E46C0): path asset, mode, speed,
 * ?, next step (or 0), flags */
typedef struct {
    s32 asset;
    s32 mode;
    f32 speed;
    f32 fC;
    void *next;
    u32 flags;
} SceneStep;
extern SceneStep D_800E1880[9];
/* the same table, through the labels other code uses for its later steps (each label starts a new run, so
 * without these the steps from 800E18B0 on stayed big-endian and the intro's third scene drew nothing) */
extern SceneStep D_800E18B0[4];
extern SceneStep D_800E1910[1];
extern SceneStep D_800E1928[1];
extern SceneStep D_800E1940[1];

/* front-end scene lights (overlay 1; registered by func_800C3A10, evaluated per vertex by func_800C2DA8):
 * type 0-3, position, direction, radius, cone, exponent, colour (56 bytes) */
typedef struct {
    s32 type;
    f32 pos[3];
    f32 dir[3];
    f32 rad;
    f32 cone;
    s32 exp;
    f32 r, g, b, a;
} LightDef;
extern LightDef D_800E1654[4];
extern LightDef D_800E1734[1];
extern LightDef D_800E36D8[5];
extern LightDef D_800E37F0[1];

/* static display lists in overlay 1 (800C249C draws them); 800C2308.c declares D_800E3108 as Vtx[] only to
 * mark the end of the vertex array D_800E1FC8, so give the real byte size here (its G_ENDDL is at 800E3640) */
extern u8 D_800E3108[0x540];
/* overlay 2: 8010AAC8 uses D_80158AD0 as a blank u16 row (8 zero bytes), but up to D_80159A38 follow unlabelled
 * vertices (80158AD8-801595D7) and display lists (801595D8-801599B7): bytes, so the static scan converts them */
extern u8 D_80158AD0[];
/* overlay 2: a display list (declared as 32-bit words) whose vertices (801525A0) are untyped bytes: as bytes it
 * goes through the static display-list scan, which converts the vertices it loads too */
extern u8 D_80152840[];

/* module table entry {rom address, ...} like the D_8004B7B0 entries (func_8004E5F0 passes it to
 * func_8004D7A0, which reads the ROM address from its first word); declared u8[] there */
extern s32 D_8004B8A0[4];

/* championship/contest race lists (func_800669F8 returns one per mode 6-9; func_800DEE78 reads them):
 * {track, ?, pad, AI speed factor (copied to D_80182EA8.fB74 -> D_80183A1C, the throttle multiplier), bytes},
 * ending with track 0xFF. Declared u8[] in 800669F8.c: as bytes the float stayed big-endian and every bike's
 * throttle became -4e8 (bikes thrown off the track) */
typedef struct {
    s8 track;
    u8 f1;
    u8 pad[2];
    f32 speed;
    s8 f8[4];
} RaceEntry;
extern RaceEntry D_80093120[5];
extern RaceEntry D_8009315C[9];
extern RaceEntry D_800931C8[13];
extern RaceEntry D_80093264[13];

/* button maps (11 N64 button masks each: gas, brake, ...; func_800F3F74 tests pad->btn & map[k]): players at
 * D_80091EA0[4], the AI's at D_80091F50. A struct elsewhere declares the AI's with padding over map[0..1], so
 * the gas and brake masks stayed big-endian and the AI never accelerated */
extern s32 D_80091F50[11];

/* cameras (stride 0x228; only drafts declare them): the first entry starts with floats 500, 1000 at +0/+8 and
 * 1.0 at +0x1C, everything else zero (found by tools/find_raw_floats.py) */
extern f32 D_80090EA0[8];

/* HUD bar colour ramps (overlay 2): func_80105D88 copies them as u16 into the speed/energy palettes, which
 * func_80102850 builds as u16 too, so the whole palette is PC-order halfwords (the renderer is told so by
 * xg2_is_native16 in romdata.cpp). As bytes they mixed N64-order colours into it */
extern u16 D_80158690[88];
extern u16 D_80158740[72];
extern u16 D_801587D0[72];

/* front-end effect templates (overlay 0): func_800A0AB0 copies D_80096880 for func_8009B928, func_800A07FC copies
 * D_800968A0 for func_800A92A8; both read r->flags (byte 1) and halfwords. Declared there as s32 words, so the
 * flags byte was wrong, the effect was never created, and the scene object took the last allocated object instead
 * (in the 5th intro scene a lens flare: its stale display-list field drew junk and crashed) */
typedef struct {
    u8 type, flags;
    s16 rx, ry, rz;
    s32 x, y, z, sx, sy;
    u8 f1C, r, g, b;
} FxTemplate32;
extern FxTemplate32 D_80096880[1];
typedef struct {
    u8 type, flags;
    s16 h2, h4, h6;
    s32 x8, xC, x10, x14, x18;
    u8 b[12];
} FxTemplate40;
extern FxTemplate40 D_800968A0[1];

/* overlay 2 track light flares (func_800EB0E8 / func_800EB768): D_8014CF88 is a display list (5 commands), and
 * right after it, unlabelled, come the s16 light programs that the pointer table D_8014D138 points into
 * (8014CFB0-8014D137). As bytes, a program's first value (an index into D_8014D5B8) read e.g. 0x1D00 for 29,
 * and the flare's palette came from far past its table (a crash once the track objects were converted) */
typedef struct {
    u8 dl[0x28];
    s16 prog[196];
} LightPrograms;
extern LightPrograms D_8014CF88[1];
/* D_8014D138: the 75 program pointers, then (unlabelled) the load lists that func_800EAFE8 walks: {s16 type, s16
 * slot, u32 resource} entries filling texture slots D_801747D0 / model slots D_8017CA50; D_8014D53C points to the
 * 31 lists. Typed as 288 pointer-sized words, type and slot came out swapped, every list ended at once, and the
 * track's flare textures and pickup models were never loaded (null model table: crash in func_80112FE8) */
typedef struct {
    s16 type, slot;
    u32 res;
} LoadEntry;
typedef struct {
    s16 *prog[75];
    LoadEntry list[91];
} LightTables;
extern LightTables D_8014D138[1];
extern LoadEntry *D_8014D53C[31];

/* full-screen viewport {s16 vscale[4], vtrans[4]} loaded by a display list built in func_8006D1EC */
extern s16 D_800933A0[8];

/* menu item (overlay 1: func_800D867C calls fn for each until fn == 0; h38 = selection flags,
 * f28 = text id, f4/f12 = position; see 800DBA14, 800D8620) */
typedef struct {
    void (*fn)(void *, s32, s32, s32, s32);
    s32 f4, f8, f12, f16, f20, f24, f28, f32;
    u16 h36, h38;
    s32 f40, f44, f48;
} MenuItem;
extern MenuItem D_800E4140[4];

/* passed to the task add/find/remove functions (80061FB4, 80062D98, 80062878, 8006216C, 800620CC) */
extern TaskDesc D_80092BA0[1];
extern TaskDesc D_80092CE0[1];
extern TaskDesc D_80092D20[1];
extern TaskDesc D_80093EE4[1];
extern TaskDesc D_800E1F30[1];
extern TaskDesc D_800E40F8[1];
extern TaskDesc D_800E4118[1];
extern TaskDesc D_800E412C[1];
extern TaskDesc D_800E4220[1];
