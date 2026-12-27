#ifndef OV004_SETUP_UI_H
#define OV004_SETUP_UI_H

/* Toolkit shared by the screens of Nintendo's Wi-Fi settings program, the ARM
 * code of overlay 004: buttons, stylus, sprites, text, sounds, tasks and the
 * switch from one screen to the next. */

#include "game/types.h"
#include "ov004_setup_messages.h"
#include "ov004_setup_regs.h"

typedef short s16;
typedef unsigned long long u64;

#define FALSE 0
#define TRUE 1

/* A corner, or the width and height of something. */
typedef struct {
    u16 x;
    u16 y;
} UiPoint;

/* Stylus tests include both limits. The whole screen uses (0, 0) to (256, 192). */
typedef struct {
    u16 left;
    u16 top;
    u16 right;
    u16 bottom;
} UiRect;

/* Corner and size. */
typedef struct {
    u16 x;
    u16 y;
    u16 width;
    u16 height;
} UiArea;

/* One member of a table of points or rectangles: entry i is [i][0]. For tables
 * whose members dsd gave symbols of their own: the table's name and an offset
 * link to the same bytes, but tools/check_references.py accepts only the
 * symbol the original names, unless the table is a proven object. */
typedef u16 UiPointColumn[2];
typedef u16 UiRectColumn[4];

/* One hardware sprite entry. */
typedef struct {
    u32 attr01;
    union {
        u16 attr2;
        struct {
            u16 charNo : 10;
            u16 priority : 2;
            u16 palette : 4;
        };
    };
    u16 affine;
} UiOam;

#define UI_OAM_Y_MASK 0xff
#define UI_OAM_X_MASK 0x1ff0000
#define UI_OAM_X_SHIFT 16
#define UI_OAM_MODE_MASK 0x3e000300
#define UI_OAM_HIDDEN 0x200
#define UI_OAM_BLEND_MASK 0xc00
#define UI_OAM_PALETTE_MASK 0xf000
#define UI_OAM_PRIORITY_MASK 0xc00
#define UI_OAM_PRIORITY_SHIFT 10

/* Where a hardware entry is. The hardware's fields are unsigned; screens that slide things past
 * the upper edge keep signed coordinates. */
static inline void UiOam_GetPosition(const UiOam *oam, u32 *x, u32 *y) {
    *x = (oam->attr01 & UI_OAM_X_MASK) >> UI_OAM_X_SHIFT;
    *y = oam->attr01 & UI_OAM_Y_MASK;
}

static inline void UiOam_SetPosition(UiOam *oam, int x, int y) {
    oam->attr01 = (oam->attr01 & ~(UI_OAM_X_MASK | UI_OAM_Y_MASK)) | (y & UI_OAM_Y_MASK) |
                  ((x & 0x1ff) << UI_OAM_X_SHIFT);
}

/* 0 is in front of everything, 3 behind. */
static inline void UiOam_SetPriority(UiOam *oam, int priority) {
    oam->attr2 = (oam->attr2 & ~UI_OAM_PRIORITY_MASK) | (priority << UI_OAM_PRIORITY_SHIFT);
}

/* The way an entry is mixed (0: not at all) and its palette. */
static inline void UiOam_SetPalette(UiOam *oam, int mode, int palette) {
    oam->attr01 = (oam->attr01 & ~UI_OAM_BLEND_MASK) | (mode << 10);
    oam->attr2 = (oam->attr2 & ~UI_OAM_PALETTE_MASK) | (palette << 12);
}

static inline void UiOam_Show(UiOam *oam) {
    oam->attr01 &= ~UI_OAM_MODE_MASK;
}

static inline void UiOam_Hide(UiOam *oam) {
    oam->attr01 = (oam->attr01 & ~UI_OAM_MODE_MASK) | UI_OAM_HIDDEN;
}

/* A sprite made of `count` hardware entries, in a list by priority. */
typedef struct UiSprite {
    struct UiSprite *prev;
    struct UiSprite *next;
    UiOam *oam;
    u8 count;
} UiSprite;

/* The tools' lists of objects start like this. */
typedef struct UiNode {
    struct UiNode *prev;
    struct UiNode *next;
} UiNode;

/* A run of tiles in the sprites' part of video memory. */
typedef struct UiTiles {
    struct UiTiles *prev;
    struct UiTiles *next;
    u16 tile;
    u16 count;
} UiTiles;

/* The main program's drawing surface, and the pair of surface and font that
 * its text functions take. */
typedef struct TileSurface {
    u8 *unk00;
    int unk04;
    int unk08;
    u32 unk0c;
    u32 unk10;
    void *unk14;
    void (*fill)(struct TileSurface *canvas, int color);
    void *unk1c;
} TileSurface;

typedef struct {
    void *resource;
    u32 unk_04;
    u16 unk_08;
} Font;

typedef struct {
    TileSurface *canvas;
    Font *font;
    int letterGap;
    int lineGap;
} TextLayout;

/* A canvas text is drawn on: BG0 of a display, with a copy of its tiles in
 * memory and a task that sends it to the screen, or a sprite's tiles. */
typedef struct UiCanvas {
    TileSurface canvas;
    TextLayout text;
    union {
        void *chars;
        UiTiles *tiles;
    };
    union {
        struct UiTask *task;
        struct {
            u16 tile;
            u8 width;
            u8 height;
        };
    };
} UiCanvas;

/* A function called once per frame until it is removed. It gets the task and
 * the argument it was added with. */
typedef struct UiTask UiTask;
typedef void (*UiTaskFunc)(UiTask *task, void *arg);

struct UiTask {
    UiTask *prev;
    UiTask *next;
    UiTaskFunc func;
    void *arg;
    u8 priority;
    u8 ownsArg;     /* the argument is freed with the task */
};

typedef void (*UiScreenFunc)(void);

enum {
    UI_KEY_A = 0x1,
    UI_KEY_B = 0x2,
    UI_KEY_RIGHT = 0x10,
    UI_KEY_LEFT = 0x20,
    UI_KEY_UP = 0x40,
    UI_KEY_DOWN = 0x80,
    UI_KEY_R = 0x100,
    UI_KEY_L = 0x200,
    UI_KEY_X = 0x400,
    UI_KEY_Y = 0x800
};

#define UI_SCREEN_WIDTH 256
#define UI_SCREEN_HEIGHT 192

/* Cells of the lower screen's sprites; buttons are followed by the same button pressed. */
enum {
    UI_CELL_BAR = 0x01,
    UI_CELL_CURSOR_CORNERS = 0x06,
    UI_CELL_WAIT = 0x47         /* 8 pictures */
};

/* The two displays. The main engine has the bottom one. */
enum {
    UI_BOTTOM,
    UI_TOP
};

/* The layers of a display. */
enum {
    UI_BG0 = 0x1,               /* text */
    UI_BG1 = 0x2,               /* title or picture */
    UI_BG2 = 0x4,
    UI_BG3 = 0x8,
    UI_OBJ = 0x10,
    UI_SCREEN_LAYERS = UI_BG0 | UI_BG2 | UI_OBJ,    /* what a screen draws on the bottom display */
    UI_ALL_PLANES = 0x3f        /* and the backdrop */
};

/* The two lists of tasks: run by the main loop, and in the vertical blank. */
enum {
    UI_TASKS_FRAME,
    UI_TASKS_VBLANK
};

/* Most tasks have this priority; lower ones run first. */
#define UI_TASK_PRIORITY 120

/* In place of the number of one entry of a sprite. */
#define UI_WHOLE_SPRITE (-1)

/* Place text at a point or centre it in a box. */
enum {
    UI_TEXT_AT_POINT = 0x209,
    UI_TEXT_CENTRED = 0x480
};

enum {
    UI_FONT_M,                  /* "msg/lc_m.NFTR.l" */
    UI_FONT_S                   /* "msg/lc_s.NFTR.l" */
};

/* The program begins with its own menu or with the menu of the connections. */
enum {
    START_MENU,
    START_CONNECTIONS
};

/* The program's options. They have to fit the language. */
enum {
    OPTION_JAPANESE = 1,
    OPTION_USA = 2              /* the English texts of the USA */
};

enum {
    LANGUAGE_JAPANESE,
    LANGUAGE_ENGLISH,
    LANGUAGE_FRENCH,
    LANGUAGE_GERMAN,
    LANGUAGE_ITALIAN,
    LANGUAGE_SPANISH
};

/* What a screen does with the steps on the upper screen when it opens ... */
enum {
    UI_STEPS_KEEP,
    UI_STEPS_OPEN,
    UI_STEPS_CHANGE
};

enum {
    UI_STEP_1,
    UI_STEP_2,
    UI_STEP_3
};

/* ... and with the button bar. */
enum {
    UI_BAR_KEEP,
    UI_BAR_OPEN
};

/* The buttons on the bar. In the European languages the last two look like others. */
enum {
    UI_BAR_BACK_OK,
    UI_BAR_CANCEL,
    UI_BAR_BACK,
    UI_BAR_NO_YES,
    UI_BAR_OK,
    UI_BAR_OK_2,
    UI_BAR_BACK_OK_2
};

/* The bar's answers. */
enum {
    UI_BAR_SLIDING = -2,
    UI_BAR_NONE,
    UI_BAR_LEFT,                /* back, cancel, no */
    UI_BAR_RIGHT                /* OK, yes */
};

/* Titles of the lower screen. */
enum {
    UI_TITLE_WIFI,
    UI_TITLE_CONNECTION,
    UI_TITLE_SLOT_1,
    UI_TITLE_SLOT_2,
    UI_TITLE_SLOT_3,
    UI_TITLE_SETTINGS_1,
    UI_TITLE_SETTINGS_2,
    UI_TITLE_SETTINGS_3,
    UI_TITLE_USB,
    UI_TITLE_SSID,
    UI_TITLE_WEP_KEY,
    UI_TITLE_IP_ADDRESS,
    UI_TITLE_SUBNET_MASK,
    UI_TITLE_GATEWAY,
    UI_TITLE_PRIMARY_DNS,
    UI_TITLE_SECONDARY_DNS,
    UI_TITLE_OPTIONS,
    UI_TITLE_INFO,
    UI_TITLE_ERASE,
    UI_TITLE_MOVE
};

/* Pictures of the upper screen; the first three go with the steps. */
enum {
    UI_PICTURE_STEP_1,
    UI_PICTURE_STEP_2,
    UI_PICTURE_STEP_3,
    UI_PICTURE_OPTIONS,
    UI_PICTURE_TOP
};

/* Sounds, named after what they are played for. */
enum {
    UI_SOUND_KEY = 0,           /* a key of the keyboard or the number pad */
    UI_SOUND_TYPE = 1,          /* a character is there; another layout of the keyboard */
    UI_SOUND_DELETE = 3,
    UI_SOUND_DECIDE = 6,
    UI_SOUND_BACK = 7,
    UI_SOUND_CURSOR = 8,
    UI_SOUND_REFUSED = 9,
    UI_SOUND_SEARCH = 10,       /* this one and the next two go on until they are stopped */
    UI_SOUND_WAIT = 11,
    UI_SOUND_TEST = 12,
    UI_SOUND_STEPS = 13,
    UI_SOUND_CONFIRM = 14,
    UI_SOUND_SAVE = 15,
    UI_SOUND_SUCCESS = 16,
    UI_SOUND_TEST_SUCCESS = 17,
    UI_SOUND_FAILURE = 18,
    UI_SOUND_SCROLL = 19,
    UI_SOUND_KEYS_OPEN = 20,
    UI_SOUND_KEYS_CLOSE = 21,
    UI_SOUND_DRAG = 22          /* goes on while the scroll bar is dragged */
};

/* The screen function called from the next frame on. */
extern void Ov004_SetScreen(UiScreenFunc screen);
/* Values handed from screen to screen: read the pair (either may be 0) ... */
extern void Ov004_GetScreenArgs(int *first, int *second);
/* ... and write it. */
extern void Ov004_SetScreenArgs(int first, int second);
/* What the next screen does with the steps and the button bar. */
extern void Ov004_SetScreenEntry(int steps, int bar);

/* Plays a sound effect. */
extern void Ov004_PlaySound(int sound);

/* Buttons: pressed now, pressed or repeating, released. */
extern BOOL Ov004_IsKeyPressed(int keys);
extern BOOL Ov004_IsKeyRepeated(int keys);
extern BOOL Ov004_IsKeyReleased(int keys);

/* Stylus: touched inside now, held inside; the same for a corner and size. */
extern BOOL Ov004_IsRectTouched(const UiRect *rect);
extern BOOL Ov004_IsRectHeld(const UiRect *rect);
extern BOOL Ov004_IsAreaTouched(const UiArea *area);
/* Stylus position; FALSE if it is not on the screen. */
extern BOOL Ov004_GetStylusPoint(UiPoint *out);
/* Rectangle from a corner and a size. */
extern void Ov004_MakeRect(const UiPoint *corner, const UiPoint *size, UiRect *out);

/* Sprites. `index` -1 stands for every entry. */
extern UiSprite *Ov004_AllocSprite(int display, int count, int fromStart);
extern UiSprite *Ov004_CreateCellSprite(int display, int cell, int fromStart);
extern UiOam *Ov004_GetSpriteEntry(UiSprite *sprite, int index);
extern void Ov004_FreeSprite(UiSprite *sprite);
extern void Ov004_SetSpritePriority(UiSprite *sprite, int index, int priority);
extern void Ov004_SetSpritePosition(UiSprite *sprite, int index, int x, int y);
extern void Ov004_SetSpriteEffect(UiSprite *sprite, int index, int effect, int affine);
/* A cell's entries: added on their own, or copied to `out`. */
extern UiOam *Ov004_CreateCellEntry(int display, int cell);
extern void Ov004_CopyCell(int display, int cell, UiOam *dst);

/* Tasks: added to a list, removed from it. */
extern UiTask *Ov004_AddTask(int list, UiTaskFunc func, void *arg, u8 priority);
extern void Ov004_RemoveTask(int list, UiTask *task);
/* Has a task call another function from the next frame on. */
extern void Ov004_SetTaskFunc(UiTask *task, UiTaskFunc func);

/* memcmp. It only reads memory, and "pure" tells the compiler so: a pointer
 * read before a call is not read again after it. No form of Ov004_FindNewUsbConnector
 * without the attribute was found that matches. Ov004_ReportUsbConnectors and
 * Ov004_OpenAddressEntry rely on it as well, but would also match with the pointer
 * kept in a local variable. */
extern int memcmp(const void *left, const void *right, u32 count) __attribute__((pure));

/* Allocates zeroed memory. */
extern void *Ov004_AllocCleared(u32 size, int align);
/* Frees what `pointer` points at and clears it. */
extern void Ov004_FreeAndClear(void *pointer);

/* Text: the canvas of a display, drawing in a box, sending it to the screen. */
extern UiCanvas *Ov004_CreateDisplayCanvas(int display, int font);
extern void Ov004_DrawTextInBox(UiCanvas *canvas, int x, int y, int width, int height, int color,
                                int flags, const u16 *text);
extern void Ov004_MarkCanvasDirty(UiCanvas *canvas);

extern BOOL Ov004_OpenTopMessage(int message, int index, int digit);

#endif
