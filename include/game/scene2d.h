/* game/scene2d.h: what the 2D scenes share: registers, sprites, backgrounds, texts, the saved game,
 * and the functions of main for them. Overlays 3 (who begins a duel), 7 (attack effects), 8 (buying
 * packs), 9 (passwords), 10 (tutorial and duel puzzles), 12 (the player's room), 13 (Duel Academy),
 * 14 (character creation), 15 (mail), 18 (title), 21 (credits), 22 (game over) and 23 (the player's
 * name) use it, and through pda_screen.h also 16 (friend menu), 17 (closet) and 19 (list of
 * duelists).
 *
 * The functions without a name have a note beside them that says what they do. */
#ifndef GAME_SCENE2D_H_
#define GAME_SCENE2D_H_

#include "types.h"
#include "memory.h"
#include "deck_cards.h"
#include "system_work.h"
#include <nitro/g2.h>
#include <nitro/gx.h>
#include <nitro/gx_load.h>
#include <nitro/mi.h>
#include <nitro/os_format.h>
#include <nnsys/fnd.h>
#include <nnsys/g2d.h>
#include <nnsys/g2d_load.h>
#include <runtime/stdio.h>
#include <runtime/string.h>

/* Registers. REG_DB_ is the sub engine. */
#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_BG0CNT (*(volatile u16 *)0x04000008)
#define REG_BG1CNT (*(volatile u16 *)0x0400000a)
#define REG_BG2CNT (*(volatile u16 *)0x0400000c)
#define REG_BG3CNT (*(volatile u16 *)0x0400000e)
#define REG_BG0OFS (*(volatile u32 *)0x04000010)
#define REG_BG1OFS (*(volatile u32 *)0x04000014)
#define REG_BG2OFS (*(volatile u32 *)0x04000018)
#define REG_BG3OFS (*(volatile u32 *)0x0400001c)
#define REG_WIN0H (*(volatile u16 *)0x04000040)
#define REG_WIN0V (*(volatile u16 *)0x04000044)
#define REG_WININ (*(volatile u16 *)0x04000048)
#define REG_WINOUT (*(volatile u16 *)0x0400004a)
/* The size of the mosaic in both directions: the lower four bits across, the upper ones down. */
#define REG_MOSAIC_BG (*(volatile u8 *)0x0400004c)
#define REG_MOSAIC_OBJ (*(volatile u8 *)0x0400004d)
#define REG_BLDCNT (*(volatile u16 *)0x04000050)
#define REG_MASTER_BRIGHT ((u16 *)0x0400006c)
#define REG_POWCNT1 (*(volatile u16 *)0x04000304)
#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)
#define REG_DB_BG0CNT (*(volatile u16 *)0x04001008)
#define REG_DB_BG1CNT (*(volatile u16 *)0x0400100a)
#define REG_DB_BG2CNT (*(volatile u16 *)0x0400100c)
#define REG_DB_BG3CNT (*(volatile u16 *)0x0400100e)
#define REG_DB_BG0OFS (*(volatile u32 *)0x04001010)
#define REG_DB_BG1OFS (*(volatile u32 *)0x04001014)
#define REG_DB_BG2OFS (*(volatile u32 *)0x04001018)
#define REG_DB_BG3OFS (*(volatile u32 *)0x0400101c)
#define REG_DB_WIN0H (*(volatile u16 *)0x04001040)
#define REG_DB_WIN0V (*(volatile u16 *)0x04001044)
#define REG_DB_WININ (*(volatile u16 *)0x04001048)
#define REG_DB_WINOUT (*(volatile u16 *)0x0400104a)
#define REG_DB_MOSAIC_BG (*(volatile u8 *)0x0400104c)
#define REG_DB_MOSAIC_OBJ (*(volatile u8 *)0x0400104d)
#define REG_DB_BLDCNT (*(volatile u16 *)0x04001050)
#define REG_DB_MASTER_BRIGHT ((u16 *)0x0400106c)

#define PLANES_MASK 0x1f00                  /* of DISPCNT */
#define PLANES(planes) ((planes) << 8)
enum { PLANE_BG0 = 1, PLANE_BG1 = 2, PLANE_BG2 = 4, PLANE_BG3 = 8, PLANE_OBJ = 16 };
#define ALL_PLANES (PLANE_BG0 | PLANE_BG1 | PLANE_BG2 | PLANE_BG3 | PLANE_OBJ)

#define SPRITE_MAPPING_MASK 0x300010        /* of DISPCNT */
#define SPRITE_MAPPING_1D_128K 0x200010
#define DISPLAY_ON 0x10000                  /* of DISPCNT */
#define WINDOWS_MASK 0xe000                 /* of DISPCNT */
#define WINDOW_0_ON 0x2000
#define WINDOW_0_MASK 0x3f                  /* of WININ and WINOUT: planes, and the effects */
#define WINDOW_EFFECTS 0x20
#define WINDOW_LIMITS(from, to) ((from) << 8 | (to))        /* of WIN0H and WIN0V, in pixels */
#define WINDOW_OBJ 0x8000                   /* of DISPCNT: the shape of sprites is a window */
#define WINOUT_OUTSIDE_MASK 0x3f            /* outside all windows, and inside that shape */
#define WINOUT_OBJ_MASK 0x3f00

#define LCD_SWAP 0x8000                     /* of POWCNT1: the main engine has the upper screen */

/* BGCNT: where the tiles (steps of 0x4000) and the map (steps of 0x800) of a layer are. */
#define BGCNT_PRIORITY 3
#define BGCNT_MOSAIC 0x40
#define BGCNT_KEEP 0x43                     /* the priority and the mosaic bit */
#define BG_TILES(n) ((n) << 2)
#define BG_MAP(n) ((n) << 8)
#define BG_256_COLOURS 0x80
#define BG_SLOT_PLUS_2 0x2000               /* extended palette slot 2 or 3 for BG0 and BG1 */
#define BG_WIDTH_512 0x4000
#define BG_HEIGHT_512 0x8000

/* The scroll register of a layer, from a number of pixels. */
#define SCROLL_X(x) ((x) & 0x1ff)
#define SCROLL_Y(y) (((y) << 16) & 0x01ff0000)

/* Memory */
enum {
    VRAM_A = 1, VRAM_B = 2, VRAM_C = 4, VRAM_D = 8, VRAM_E = 0x10, VRAM_F = 0x20, VRAM_G = 0x40,
    VRAM_H = 0x80, VRAM_I = 0x100,
    VRAM_ALL_BANKS = 0x1ff
};
#define ALL_VRAM ((void *)0x06800000)
#define ALL_VRAM_SIZE 0xa4000
#define OBJ_TILES 0x06400000
#define SUB_OBJ_TILES 0x06600000

#define MAIN_OAM ((void *)0x07000000)
#define SUB_OAM ((void *)0x07000400)
#define OAM_SIZE 0x400
/* Two values that fill a whole table: every sprite is below the screen, or off. */
#define OAM_HIDDEN 0xc0
#define ATTR0_HIDDEN 0x200

#define PALETTE_SIZE 0x20                   /* 16 colours */
#define PALETTES_SIZE 0x400                 /* all of one engine */
#define EXTENDED_PALETTE_SIZE 0x200
#define BG_PALETTE(n) ((u16 *)(0x05000000 + (n) * PALETTE_SIZE))
#define OBJ_PALETTE(n) ((u16 *)(0x05000200 + (n) * PALETTE_SIZE))
#define DB_BG_PALETTE(n) ((u16 *)(0x05000400 + (n) * PALETTE_SIZE))
#define DB_OBJ_PALETTE(n) ((u16 *)(0x05000600 + (n) * PALETTE_SIZE))

/* A tile map has 32 columns of 16-bit entries: the tile and its palette. */
#define MAP_COLUMNS 32
#define MAP_AT(x, y) ((y) * MAP_COLUMNS + (x))
#define MAP_PALETTE(n) ((n) << 12)
#define MAP_SIZE 0x800
#define TILE_SIZE 0x20

/* Positions, speeds and times have 12 fraction bits. */
#define FX(n) ((n) << 12)
#define ONE_FRAME FX(1)
#define FRAMES(n) FX(n)

/* A step of a scene runs once a frame and returns 1 when it is finished. */
typedef int (*SceneStep)(void);
typedef struct {
    int step;
    int unk4;                       /* 0 at the start of each step */
} SceneState;

/* gKeys is the same storage as gSharedState.keys, at offset 0xb00. */
typedef struct {
    char pad00[0x50];
    u16 previous, held, pressed, repeated;
    u16 repeatedFast;
    u16 repeatFrames, fastFrames;
    u8 fastDelay, fastInterval;
} Keys;
extern Keys gKeys;

/* The state that all scenes share; Main_Init clears it in one call. */
typedef struct {
    SceneStep scene;
    void (*vblank)(void);
    void (*wirelessCallback)(void);
    void (*soundCallback)(void);
    int (*poll)(void);
    u32 interruptFlags;
    int resetEnabled;
    int unk01c;                     /* 1 after a page of overlay 6 has drawn its texts again */
    int unk020;
    int creditsByPassword;          /* the password scene started the credits, they return to it */
    int searchPlace;                /* 0x28: where Array_FindSorted stopped, or what it found */
    union {
        int vblanks;                /* 0x2c: since the main loop last woke */
        int unk2c;
    };
    int extraFrames;                /* 0x30: to catch up after a slow frame */
    int version;                    /* of the game; 0 is the Japanese one */
    int frame;                      /* 0x38: counts all the time */
    int result;                     /* of a scene: what the next one has to know */
    int choice;                     /* 0x40: more of the same */
    int unk044;                     /* saved with result and choice by Scene_Push */
    int goalDuelist;                /* 0x48: the map takes the player there */
    char pad04c[0xab4];
    Keys keys;                      /* 0xb00 */
    char padb60[4];
    int mode;                       /* 0xb64: index in the scene table */
    int unkb68;
    int step;                       /* 0xb6c: of the scene that runs */
    int part;                       /* of a step that takes more than one frame */
    int unkb74, unkb78;             /* cleared when the scene changes */
    int music, lastMusic;           /* 0xb7c */
    u32 unkb84;                     /* 0 to 17, at random for a duel of two consoles */
    int duelType;                   /* 0xb88: 0 a single duel, 1 a match */
    int puzzle;                     /* 0xb8c: the duel puzzle that was started last */
    u32 gameNumber;                 /* 0xb90: in a match, from 0 */
    int gamesWon[2];                /* 0xb94: in a match, by place in tables of two */
    int duelResult;                 /* 0xb9c: 0 before a duel ends; with 1 a puzzle is solved */
    int duelStep;                   /* 0xba0: of main's duel scene, Duel_RunScene */
    int opponentLevel;              /* 0xba4 */
    u32 opponentLooks;              /* 0xba8: LOOKS_... */
    int opponentFriend;             /* 0xbac: the record of a Wi-Fi friend, or -1 */
    int timedDuel;                  /* 0xbb0: the duel has a clock */
    int timeLimit;                  /* 0xbb4: of the duel, in frames; -1: none */
    /* 0xbb8: cleared when a duel starts; Ov002_StartScreenCommand sets it for the opponent's
     * Uria, Hamon or Raviel */
    int unkbb8;
    union {
        int duelists[2];
        int unkbbc[2];              /* same pair in the wireless scenes */
    };
    union {
        int deckIds[2];
        int unkbc4[2];
    };
    s8 nameLanguages[2];            /* 0xbcc: the two players, for a duel */
    char names[2][26];
    s8 deckNameLanguages[2];        /* 0xc02 */
    char deckNames[2][26];
    u32 random;                     /* 0xc38: the same on both consoles */
    int player;                     /* 0xc3c: 0 or 1, the place of this player in tables of two */
    int controls[2];                /* 0xc40: 0 this player, 1 the computer, 2 another console */
    int firstPlayer;                /* 0xc48: who begins the duel; from 2 on overlay 3 finds out */
    union {
        DeckCards decks[2];         /* 0xc4c: one per player in a duel */
        struct {
            char padc4c[0x108];
            int newCards;           /* 0xd54: copies received in a trade */
        };
    };
    int gameResult;             /* 0xe5c: of one game: 1 won, 2 lost, 3 drawn */
    char pade60[8];
    u16 wifiExperience, experience, points;     /* 0xe68: before a duel, they come back after it */
    u16 pade6e;
} SharedState;                      /* 0xe70 bytes */
extern SharedState gSharedState;

extern void Keys_SetFastRepeat(int delay, int interval);         /* frames, for repeatedFast */
enum {
    KEY_A = 0x1, KEY_B = 0x2, KEY_SELECT = 0x4, KEY_START = 0x8, KEY_RIGHT = 0x10,
    KEY_LEFT = 0x20, KEY_UP = 0x40, KEY_DOWN = 0x80, KEY_R = 0x100, KEY_L = 0x200, KEY_X = 0x400,
    KEY_Y = 0x800
};

/* Scene_Push saves the caller. Scene_RecordCurrent saves the current scene at the next
 * free position without increasing the depth. */
typedef struct {
    int mode, result, choice, unk0c;
} SavedScene;
typedef struct {
    SavedScene scenes[8];
    int depth;
} SceneStack;

enum { SAVED_MAIL_COUNT = 80 };
typedef struct {
    u16 id : 8, unk0 : 8;
    u16 day;
    union {
        u16 flags;
        struct {
            u16 today : 1, read : 1, announced : 1, value : 7, : 6;
        };
    };
} SavedMail;                        /* 6 bytes */

/* The saved game; only what these scenes use. Texts are saved with their language. */
typedef struct {
    u16 level;                      /* shown from 1, saved from 0 */
    u16 rest;                       /* not 0: the spirit cannot be chosen */
    int points;
} SavedSpirit;
typedef struct {
    u8 state;                       /* 0: not on sale yet */
    u8 stock;
    u8 delivery;
    u8 luck;                        /* Pack.luck in ov008_core.h */
    u32 rarities[4];                /* two bits for each copy in stock */
    int firstDay;                   /* on sale */
    u8 percent;                     /* of its cards that the player has */
    union {
        u8 unk19;
        u8 newMark;                 /* 1: came on sale marked as new, not yet taken */
    };
    u16 pad1a;
} SavedPack;                        /* 0x1c bytes */
typedef struct {
    u32 playTime;                   /* frames */
    /* duelLayout: bit 0 the phase bar at the right edge; bit 1 field and phase bar 16 pixels
     * higher, the card name at the bottom */
    u32 language : 3, duelLayout : 2, : 27;
    char pad008[4];
    union {
        SavedSystem system;
        struct {                    /* shortcuts used in the scenes */
            char pad00c[0x900];
            u32 : 24, staysUp : 1, : 7;     /* the same bit as in SavedSystem */
            char pad910[0x18];
            u32 chapter, part;      /* 0x928 */
        };
    };
    int spiritDuelPending;          /* 0x938, set on a successful Spirit_GetEffect(4) roll */
    char pad93c[0x7c];
    SceneStack sceneStack;          /* 0x9b8: also addressed as gSave_SceneStack */
    u8 nameLanguage : 3, : 5;       /* 0xa3c */
    char name[0x15];
    u16 level;                      /* 0xa52: "School Lv." */
    u32 experience;
    u16 wifiLevel;
    u16 padA5a;
    u32 wifiExperience;
    u32 points;                     /* "DP" */
    u32 looks;                      /* 0xa64: LOOKS_... */
    union {                         /* one bit for each kind the player has, the same below */
        struct {
            u32 clothes : 16, disks : 16;
        };
        u32 clothesAndDisks;
    };
    u32 titles[2];                  /* 0xa6c */
    union {
        u32 spirits : 16;
        u32 anySpirit;
    };
    int newTitle;                   /* a title came since the last visit to the closet */
    u32 unkA7c : 10, wins : 10, losses : 8, draws : 4;  /* added to those of the duelists */
    SavedSpirit spiritStates[16];   /* 0xa80: spirit 1 is the first one */
    u8 deckNameLanguage;            /* 0xb00 */
    char deckName[25];
    char padb1a[2];
    DeckCards deck;                 /* 0xb1c */
    char padc24[0x40];
    u32 recipes[2][2];              /* 0xc64: one bit per recipe */
    u8 cardCounts[0x2f8];           /* 0xc74: two counts per byte, low half first */
    u8 cardMarks[0x600];            /* 0xf6c: space up to packs, one byte per card index */
    SavedPack packs[26];            /* 0x156c: of cards, in the shop */
    int unk1844;
    int shopDay, shopTime;          /* 0x1848: when the player was last there */
    u16 timesSoldOut;               /* 0x1850: no pack was left */
    u16 pad1852;
    u32 spentAtTome, spentElsewhere;        /* 0x1854: points for packs */
    u16 shopFlags;                  /* 0x185c: SHOP_FLAG_ in ov008_core.h */
    u16 pad185e;
    int unk1860, unk1864;
    /* One bit for each item of the tutorial's tree, then for each duel puzzle. */
    u32 tutorialShown[8];           /* 0x1868: it is in the list */
    u32 tutorialRead[8];
    u32 puzzlesShown[2];            /* 0x18a8 */
    u32 puzzlesPlayed[2];
    u32 puzzlesSolved[2];
    /* 0x18c0: one bit for each part, and one that Tutorial_TakeCompleted sets when it has said so. */
    u16 tutorialComplete : 4, tutorialCompleteSaid : 4, : 8;
    /* The same for the three difficulties, with Puzzle_TakeCompleted; the fourth bit is always set. */
    u16 puzzlesComplete : 4, puzzlesCompleteSaid : 4, : 8;
    SavedMail mail[SAVED_MAIL_COUNT];   /* 0x18c4: oldest overwritten first */
    u16 mailCount, nextMail;
    u32 openMail[4];                /* 0x1aa8: IDs which can still be added */
    char pad1ab8[0x54];
} Save;                             /* 0x1b0c bytes */
extern Save gSave;

extern void PlayerTitle_Unlock(int title);      /* sets its bit in Save.titles */

/* Save.looks: hair, face, clothes, disk and title count from 1; spirit 0 is none. */
#define LOOKS_HAIR 0x1f
#define LOOKS_FACE 0x3e0
#define LOOKS_CLOTHES 0x7c00
#define LOOKS_DISK 0xf8000
#define LOOKS_SPIRIT 0x1f00000
#define LOOKS_TITLE 0x7e000000
enum {
    LOOKS_FACE_SHIFT = 5,
    LOOKS_CLOTHES_SHIFT = 10,
    LOOKS_DISK_SHIFT = 15,
    LOOKS_SPIRIT_SHIFT = 20,
    LOOKS_TITLE_SHIFT = 25
};

enum {
    LANGUAGE_JAPANESE, LANGUAGE_ENGLISH, LANGUAGE_GERMAN, LANGUAGE_FRENCH, LANGUAGE_ITALIAN,
    LANGUAGE_SPANISH, LANGUAGES
};

/* Memory and files. In spite of their names Task_Invoke and Task_InvokeLocked are part of the
 * allocator: they free. */
extern void Os_WaitForVBlank(void);                /* waits a moment */
extern void Task_Invoke(void *block);
extern void *File_Load(const char *path, int alignment, int group);

typedef struct {
    const void *functions;
    int heap;
    int alignment;
    int unk0c;
} Allocator;

/* Sound */
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);   /* plays a sound effect */
#define PLAY_SOUND(sound) Sound_PlayEffect(sound, -1, 0, 1)
/* Sound effects: 49 + the number of the archive of that name in sound_data.sdat. */
enum { SOUND_CURSOR = 0x38, SOUND_DECIDE = 0x3a, SOUND_RETURN = 0x42, SOUND_UNABLE = 0x43 };
extern struct SoundEntry *Sound_PlayMusic(int music, int flags, int value, int fade);   /* starts music */
extern int Sound_FadeOut(u32 id, int frames);            /* fades a group of sounds out */
#define SOUND_GROUP(n) (0x8f00000 + (n))

/* Touch screen */
extern void Touch_Init(void);                /* starts reading it */
extern void Touch_GetPoint(int *x, int *y);      /* the touched point */
extern void Touch_GetReleasePoint(int *x, int *y);      /* where it was let go */
extern u32 Touch_IsHeld(void);                 /* touched now */
extern int Touch_IsHeldRaw(void);                 /* the same; the others may be a frame late */
extern u32 Touch_IsPressed(void);                 /* touched since the last frame */
extern u32 Touch_IsReleased(void);                 /* let go since the last frame */

/* An engine is 1 (main) or 2 (sub). */
enum { ENGINE_MAIN = 1, ENGINE_SUB = 2 };

/* Layers */
enum {
    LAYER_BG0, LAYER_BG1, LAYER_BG2, LAYER_BG3, LAYER_OBJ,
    LAYER_DB_BG0, LAYER_DB_BG1, LAYER_DB_BG2, LAYER_DB_BG3, LAYER_DB_OBJ
};

/* A background to load. */
typedef struct BackgroundLoad {
    void *file;
    char *spriteData;
    int map;                        /* 0: that of the layer; -1: none */
    int tileOffset;                 /* in the memory of the layer */
    short paletteOffset;            /* -1: no palette */
    u16 spriteCount;
    u16 layer : 4;
    u16 useExtendedPalette : 1;
    u16 format : 2, subformat : 2;
    u16 largePalette : 1, : 2, unk14 : 4;
    u16 mapWidth : 7, mapHeight : 7;
    u16 useArea : 1;                /* only the part of the map given below */
    u16 keepTiles : 1;              /* they are there already */
    union {
        int placement;
        struct {
            u32 x : 7, y : 7;       /* tiles */
            u32 extendedSlot : 3;
            u32 unk18 : 7, : 2, packedMap : 1, : 5;
        };
    };
    u32 width : 8;                  /* 32, set by GraphicsLoad_Init */
    u32 height : 8;
    u32 : 16;
    int unk20;                      /* palette bytes, zero uses the whole palette */
    u16 left : 8;
    u16 top : 8;
    u16 right : 8;
    u16 bottom : 8;
} BackgroundLoad;                   /* 0x28 bytes */
extern int GraphicsLoad_Init(BackgroundLoad *load);             /* clears a request */
extern int GraphicsLoad_Run(BackgroundLoad *load);             /* does what it says */
extern void Layer_SetSpriteMapping(int layer, int mapping);  /* the sprite mapping of LAYER_OBJ or DB_OBJ */

/* Where the tiles and the map of a layer are, by its registers: G2_GetBG0CharPtr and its kind, in
 * <nitro/g2.h>. */

/* A sprite as the hardware wants it; the size to copy is SPRITE_SIZE. */
typedef struct {
    union {
        u32 attr01;
        struct {
            u32 y : 8, affineMode : 2, mode : 2, mosaic : 1, : 3;
            u32 x : 9, : 7;
        };
    };
    union {
        struct {
            u16 attr2;
            u16 affine;
        };
        struct {
            u32 tile : 10, priority : 2, palette : 4, : 16;
        };
    };
} Sprite;
#define SPRITE_SIZE 6
#define ATTR01_X(x) (((x) & 0x1ff) << 16)
#define ATTR01_Y(y) ((y) & 0xff)
#define ATTR01_MODE_MASK 0xc00      /* 0 is an ordinary sprite */
#define ATTR01_256_COLOURS 0x2000
#define ATTR01_16X16 0x40000000
#define ATTR01_32X8 0x40004000
#define ATTR01_32X16 0x80004000
#define ATTR01_32X32 0x80000000
#define ATTR01_64X32 0xc0004000
#define ATTR01_64X64 0xc0000000
#define ATTR01_32X64 0xc0008000
#define ATTR01_FLIP_Y 0x20000000
#define ATTR01_CORNER_MASK 0x3e000300       /* the flips, and what turned sprites have there */
#define ATTR2_PRIORITY(n) ((n) << 10)
#define ATTR2_PALETTE_MASK 0xf000
#define ATTR2_PALETTE(n) ((n) << 12)

/* Hands out sprite numbers while a frame is being built. */
typedef struct SpriteManager {
    int screen;
    u16 first, last, next;
    u16 firstAffine, lastAffine, nextAffine;
    u16 id;
    int copyWhole;
    int unk18;
} SpriteManager;                    /* 0x1c bytes */

typedef struct {
    SpriteManager manager;
    Sprite sprites[128];
} SpriteList;                       /* 0x41c bytes */
extern int G2d_ReserveSpriteSlots(SpriteManager *manager, u16 first, u16 count, int screen); /* sets up */

/* The bank and sequence members below are the prefixes used by the game. */
typedef struct AnimationBank {
    u16 count;
} AnimationBank;
typedef struct {
    u16 frameCount, loopStart;
    u32 type;
} SpriteSequence;
typedef struct {
    u16 attr0, attr1, attr2;
} CellPart;
typedef struct {
    u16 count, flags;
    CellPart *parts;
} SpriteCell;
typedef int CellBank;

/* Plays the frames of an animation. */
typedef struct AnimationControl {
    void *frame;
    int backwards;
    int active;
    int time;
    int speed;
    int mode;
    SpriteSequence *sequence;
    int callback[4];
} AnimationControl;                 /* 0x2c bytes */

typedef struct CellAnimation {
    AnimationControl control;
    union {
        char *cell;                 /* byte address, some scenes add multiples of CELL_SIZE */
        SpriteCell *currentCell;
    };
    CellBank *cellBank;
    int unk34;
    int transform;
    int unk3c, unk40;
    short x, y;                     /* 0x44 */
    int unk48[3];
} CellAnimation;                    /* 0x54 bytes */
#define CELL_SIZE 8


/* Animations with the functions of the sprite library. */
enum { VRAM_2D_MAIN = 1, VRAM_2D_SUB = 2 };                 /* where a picture or palette goes */
extern void *SpriteFile_LoadPicture(void **picture, char *path);     /* loads an ncgr file */
extern void *SpriteFile_LoadPalette(void **colours, char *path);     /* loads an nclr file */
extern void *SpriteFile_LoadAnimations(AnimationBank **bank, char *path);   /* loads an nanr file */
extern void *SpriteFile_LoadCells(CellBank **bank, char *path);        /* loads an ncer file */
extern void NNS_G2dInitAnimCtrl(AnimationControl *self); /* initialises */
extern u32 NNS_G2dMakeCellToOams(Sprite *out, u32 count, const void *cell, void *matrix,
        int *offset,
    u16 idx, int dbl);

/* The other way: whole sprite sets, and one list of sprites for each engine. */
typedef struct SpriteFiles {
    char *ncer, *nanr, *ncgr, *nclr;
} SpriteFiles;
extern void SpriteList_Create(int engines);                     /* lists of sprites for the engines */
extern void SpriteList_Free(int engine);                       /* frees the list */
extern void SpriteList_Send(int engine);                      /* sends the list to the hardware */
extern void SpriteList_Clear(int engine);                      /* empties the list */
extern Sprite *SpriteList_Add(int engine, int order);        /* a new sprite in the list */
extern void Sprite_DoNothing(void);                            /* before the next function */
/* Loads a sprite set: pictures and colours to video memory, and one CellAnimation for each
 * animation. Without paletteSize the colours stay away. */
extern void SpriteSet_Load(AnimationBank **animations, CellBank **cells, CellAnimation **sprites,
    int pictureOffset, int paletteOffset, int engine, SpriteFiles *files, int extendedPalette,
    int paletteSize, void **loaded);
/* Frees what that function loaded. */
extern void SpriteSet_Free(AnimationBank *animations, CellAnimation **sprites, void **loaded);
extern void CellAnimation_SetActive(CellAnimation *sprite, int active);
extern void CellAnimation_SetFrame(CellAnimation *sprite, u16 frame);        /* goes to a frame */
/* Adds the sprites of a cell to the list of an engine. */
extern Sprite *SpriteList_AddCell(int engine, const void *cell, int *position, u16 affine, int doubleSize,
    void *matrix, int order, int priority, int pictureOffset, int paletteOffset, int mode,
    int mosaic);

/* Texts. A text is drawn into tiles, and the map of the layer shows them. */
typedef struct TextState TextState;
typedef void (*TextDraw)(TextState *text, char *string, char *tiles, int x, int y, int size);
struct TextState {
    u32 width, height;              /* tiles */
    int x, y;                       /* pixels: where the last text ended */
    int advance, lineHeight;        /* 0: the size of the letters */
    int space;
    /* For a text that Text_UpdateTyping draws letter by letter. */
    u32 delay : 8;                  /* frames between two letters; 255: all in one call */
    u32 timer : 8;
    u32 startX : 9, : 7;
    union {
        u32 flags;                  /* 0x20: TEXT_... */
        struct {
            u32 cursor : 9;         /* pixels from startX to the next letter */
            u32 startY : 9;
            u32 size : 4;
            u32 full : 1;           /* there was no room for the next line */
            u32 oneLine : 1;
            u32 useSpaceWidth : 1, : 7;
        };
    };
    union {
        u32 style;
        struct {                    /* margins: pixels that stay free at the edges of the area */
            u32 margin : 8;         /* the left one */
            u32 marginRight : 4, marginBottom : 4, fixed : 1;
            u32 colour : 4, shadow : 4, : 7;
        };
    };
    char *rest;                     /* 0x28: what is still to be drawn */
    char *tiles;
    TextDraw draw;                  /* 0x30 */
};                                  /* 0x34 bytes */
#define TEXT_ONE_LINE 0x800000              /* each call draws one line of the text */
extern TextState gTextState;
extern void Text_LoadHalfWidthFonts(int mask);           /* loads fonts, one bit for each */
extern void Text_FreeFonts(void);                /* frees them */
extern void Palette_MakeGradient(u16 *palette, u16 to, u16 from);  /* 16 steps between two colours */
extern void Text_SetColours(u32 colour, u32 shadow);
extern void Text_InitArea(TextState *text, int width, int height);  /* starts an area of tiles */
extern void Text_SetLanguage(int language);        /* 0 for Japanese letters */
extern void Text_GetEndPoint(TextState *text, int *x, int *y);         /* where the text ended */
extern int Text_IsFinished(TextState *text);      /* nothing is left to draw */
/* Writes the map for a text: its tiles in order, from the given one. */
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern int Text_GetWidth(char *string, int size);                   /* the width in pixels */
/* The outline uses the shadow colour. */
extern void Text_Draw(TextState *text, char *string, char *tiles, int x, int y, int size);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
/* These draw with the colours of the text itself, set by the first one: with a shadow, and with an
 * outline in the colour of the shadow. */
extern void Text_SetOwnColours(TextState *text, u32 colour, u32 shadow);
extern void Text_DrawOwnWithDropShadow(TextState *text, char *string, char *tiles, int x, int y, int size);
extern void Text_DrawOwnWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
/* A text that is drawn letter by letter: preparing it, its delay, and one frame of it. */
extern void Text_StartTyping(TextState *text, char *string, char *tiles, int x, int y, int size,
    TextDraw draw);
extern void Text_SetDelay(TextState *text, u32 delay);
extern int Text_UpdateTyping(TextState *text);
extern u32 Text_IsFull(TextState *text);                  /* is it full? */
extern void Text_SetSpacing(TextState *text, int advance, int lineHeight);
extern u16 gTextPalette[16];                   /* a palette for texts: sixteen greys */
extern u16 data_020b4748[16];                   /* one with colours; 15 is white */

extern int CardData_SetWork(int *files);        /* gives the texts of the game a place to live */
extern void GameText_Load(int language);        /* loads the texts of the game */
extern void GameText_Free(void);                /* frees them */
extern char *GameText_Get(int id);             /* a text of the game */
extern void CardData_Load(int language);        /* loads the names of the cards and more */
extern void CardData_Free(void);                /* frees them */

/* Screens and video memory */
extern void VBlank_SetCallback(void (*callback)(void));  /* called at each vertical blank */
extern void VBlank_ClearCallback(void);                /* no longer */
extern void Screen_Reset(void);                /* resets the video memory and the scrolling */
/* Here and for G2x_SetBlendAlpha_, reg is &REG_BLDCNT or &REG_DB_BLDCNT. Fades some layers, -16
 * (black) to 16 (white). */
extern void G2x_SetPlaneBrightness(volatile u16 *reg, int planes, int brightness);
extern int GX_DisableBankForLCDC(void);                 /* undoes GX_SetBankForLCDC */
extern void Vram_EndSpritePaletteLoad(void);                /* ends what GX_BeginLoadOBJExtPltt began */

#endif /* GAME_SCENE2D_H_ */
