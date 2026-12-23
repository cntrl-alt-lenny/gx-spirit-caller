/* game/ov004_core.h: overlay 4, wireless and Wi-Fi screens. */
#ifndef GAME_OV004_CORE_H_
#define GAME_OV004_CORE_H_

#include "game/types.h"
#include "game/ov000_curve.h"

/* Overlay 004 screen state. The first 0x30 bytes are the task node that
 * func_02031cb8 releases. A handler runs its entry code once when `entered` is
 * set, and moves on by writing the next state, setting `entered` and clearing
 * `step`. Partial: the object goes on past 0x264, to 0x448 at least (the five
 * widgets func_ov004_021d4d2c keeps from 0x27c). */
typedef struct {
    char node[0x30];
    int state;          /* 0x30 */
    int unk34;
    int entered;        /* 0x38 */
    u32 step;           /* 0x3c */
    int waitState;      /* 0x40: func_ov004_021d561c moves here ... */
    u32 waitTime;       /* 0x44: ... after this many steps */
    int unk48;
    int unk4c;
    char text[0x200];   /* 0x50 */
    char unk250[8];
    int message;        /* 0x258 */
    int unk25c;
    s8 unk260;
} Ov004State;

/* A loaded sprite sheet. func_ov004_021c9eec fills it, func_ov004_021c9fc4
 * draws a sprite from it and func_ov004_021c9eb4 releases the two handles. */
typedef struct {
    int scale;
    int mode;
    int unk8[2];
    void *entry;            /* 0x10 */
    void *unk14;
    void *unk18;
    char unk1c[0x74];
    void *handles[2];       /* 0x90 */
} Ov004SpriteSheet;         /* 0x98 bytes */

typedef struct { int a, b, c; } Ov004RecordKey;

/* One known opponent, with the player's results against them. */
typedef struct {
    Ov004RecordKey key;
    u32 time;               /* 0x0c: from func_02007218; the lowest is replaced */
    u8 id;                  /* 0x10 */
    char name[47];
    u16 unk40;
    u16 unk42;
    int value;              /* 0x44 */
    int active;             /* 0x48 */
    u32 unk4c;
    u8 wins, losses, draws, unk53;
} Ov004Record;              /* 0x54 bytes */

/* One row of the opponent list. */
typedef struct {
    u32 kind;
    union {
        u32 packed;
        struct { s8 lang; s8 pad; u8 text[2]; } s;
    } word;
    s8 lang;
    struct { u8 chars[21]; } name;
} Ov004ListEntry;           /* 0x20 bytes */

/* The deck-choice overlay's whole state, data_ov004_0220b2a0. This is NOT the
 * task node above. It is one object: func_ov004_021caa64, 021db7f4 and 021d5cdc
 * each clear all 0x609c bytes of it with one call.
 *
 * Proven: the size, and the offset and width of every named member (each is read
 * or written there by matched code). Guessed: the names. A member called unkNN
 * is used, but its meaning is not known. A char padNN[] is not used by any code
 * written with this type yet, so its real contents are open. The screens take
 * turns, and some reuse a word for another purpose. */
typedef struct {
    int frame;
    int text[15];                   /* 0x0004 */
    int unk40;                      /* 0x0040 */
    int unk44;
    int nextScreen;                 /* 0x0048 */
    int screen;
    int lastScreen;                 /* 0x0050 */
    int step;                       /* 0x0054 */
    int transition;                 /* 0x0058 */
    int fade;                       /* 0x005c */
    int busy;                       /* 0x0060 */
    int unk64;
    int panelTimer[2];              /* 0x0068: one per player */
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int messageId;                  /* 0x0084 */
    int selectedRow;                /* 0x0088 */
    int slide;                      /* 0x008c */
    int selection;                  /* 0x0090 */
    int unk94;
    int unk98;
    int unk9c;
    int unka0;
    int scroll;                     /* 0x00a4 */
    int unka8;
    int unkac;
    int action;                     /* 0x00b0 */
    int unkb4;
    Ov004ListEntry list[5];         /* 0x00b8 */
    Ov004ListEntry drawn[5];        /* 0x0158: what is on screen now */
    Ov000Curve scrollBar;           /* 0x01f8 */
    int showAlias[5];               /* 0x020c: one per row: the name comes from word, not from name */
    int unk220;
    int unk224;
    int unk228;
    int unk22c;
    int unk230;
    int unk234;
    int unk238;
    char pad23c[0x399c];
    int unk3bd8;
    char pad3bdc[0x30];
    int cardCount[2];               /* 0x3c0c: one per player */
    int cards[2][10];               /* 0x3c14 */
    int selectedCard[2];            /* 0x3c64 */
    int unk3c6c[2];
    int unk3c74[2];
    int unk3c7c;
    int cursor;                     /* 0x3c80 */
    int cursorRow;                  /* 0x3c84 */
    int unk3c88;
    int unk3c8c;
    int unk3c90;
    int choices[4];                 /* 0x3c94 */
    union {
        int textWidths[10];         /* 0x3ca4: widths of the drawn texts */
        struct {
            char pad3ca4[0x24];
            int unk3cc8;            /* the rating screen keeps a value here */
        };
    };
    int unk3ccc;
    int recordsChanged;             /* 0x3cd0 */
    Ov004Record opponent;           /* 0x3cd4 */
    Ov004Record records[60];        /* 0x3d28 */
    u16 panelTiles[0xc0];           /* 0x50d8 */
    u16 cardTiles[2][0x80];         /* 0x5258 */
    char pad5458[0x80];
    u16 tiles[0x500];               /* 0x54d8: tile maps; unk40 picks the layout */
    u16 palette[16];                /* 0x5ed8 */
    Ov004SpriteSheet background;    /* 0x5ef8 */
    Ov004SpriteSheet sprites;       /* 0x5f90 */
    struct { void *vtable; int unk4, unk8, state; } heap;   /* 0x6028 */
    void *model;                    /* 0x6038 */
    char pad603c[8];
    void *modelData;                /* 0x6044 */
    char modelState[0x54];          /* 0x6048 */
} Ov004Scene;                       /* 0x609c bytes */

extern Ov004Scene data_ov004_0220b2a0;

#endif /* GAME_OV004_CORE_H_ */
