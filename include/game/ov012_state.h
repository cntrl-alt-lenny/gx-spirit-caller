/* The state of the overlay 012 menu, data_ov012_021cc6dc (0x510 bytes: func_ov012_021c9f48 clears exactly
 * that). Offsets, sizes and bit widths come from the original code. The names are guesses from the use;
 * "unk" and "pad" members are not used by any C yet. */
#ifndef GAME_OV012_STATE_H_
#define GAME_OV012_STATE_H_

typedef unsigned int u32;
typedef struct Ov012Path Ov012Path;
typedef struct { void *vtable; int a, b, state; } Ov012Heap;
typedef struct { int unk0, unk4; } Ov012Size;
typedef struct { unsigned char x, y; } Ov012Pair;
typedef struct { char pad0[0x2c]; int unk2c; } Ov012SpriteSheet;

typedef struct Ov012Button {
    u32 active:1, enabled:1, unused2:1, kind:4, x:9, y:9, unused25:7;
    u32 a:8, b:8, sprite:8;
    signed int palette:8;
    u32 id:8, unused8:24;
    u32 unkc;
    void (*callback)(struct Ov012Button *);
} Ov012Button;

typedef struct {
    char pad0[0x70];
    Ov012Heap heap;                 /* 0x070 */
    void *file3;                    /* 0x080 */
    int palette3;
    Ov012SpriteSheet *sprites3[7];
    Ov012Size size3;                /* 0x0a4 */
    void *files[3];                 /* 0x0ac */
    int palettes[3];
    Ov012SpriteSheet *sprites0[10]; /* 0x0c4 */
    Ov012SpriteSheet *sprites1[3];
    Ov012SpriteSheet *sprites2[8];
    Ov012Size size0, size1, size2;  /* 0x118 */
    Ov012Button buttons[1];         /* 0x130 */
    Ov012Button *buttonList[1];
    int x, y;                       /* 0x148 */
    char pad150[4];
    Ov012Path *path154;
    char pad158[4];
    int mode;                       /* 0x15c */
    u32 selection:4, choice:4, unk160:16, unused160:8;
    u32 active:8, timer:8, unused164:16;
    u32 unused168:16, step:8, unused168b:8;
    u32 shown:8, unused16c:8, redraw:2, delay:8, sound:1, unused16cb:5;
    char pad170[4];
    Ov012Pair coords[4];            /* 0x174 */
    unsigned char *tiles;           /* 0x17c */
    void *task;
    void *picture;                  /* 0x184 */
    char pad188[8];
    char scroll[0xc8];              /* 0x190 */
    char view[0x148];
    char view2[0x148];              /* 0x3a0 */
    Ov012Path *route;               /* 0x4e8 */
    char pad4ec[0x24];
} Ov012State;

extern Ov012State data_ov012_021cc6dc;

#endif /* GAME_OV012_STATE_H_ */
