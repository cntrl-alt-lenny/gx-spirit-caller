#ifndef OV004_SETUP_UI_H
#define OV004_SETUP_UI_H

/* Toolkit shared by the screens of Nintendo's Wi-Fi settings program, the ARM
 * code of overlay 004: buttons, stylus, sprites, text, sounds, tasks and the
 * switch from one screen to the next. */

#include "game/types.h"

typedef short s16;
typedef unsigned long long u64;

#define FALSE 0
#define TRUE 1

/* A corner, or the width and height of something. */
typedef struct {
    u16 x;
    u16 y;
} UiPoint;

/* Corners, both included. */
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
#define UI_OAM_PRIORITY_MASK 0xc00
#define UI_OAM_PRIORITY_SHIFT 10

/* Where a hardware entry is. The hardware's fields are unsigned; screens that
 * slide things past the upper edge keep signed coordinates. */
static inline void UiOam_GetPosition(const UiOam *oam, u32 *x, u32 *y) {
    *x = (oam->attr01 & UI_OAM_X_MASK) >> UI_OAM_X_SHIFT;
    *y = oam->attr01 & UI_OAM_Y_MASK;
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
typedef struct CharCanvas {
    u8 *charBase;
    int width;
    int height;
    u32 bpp;
    u32 param;
    void *drawGlyph;
    void (*clear)(struct CharCanvas *canvas, int color);
    void *clearArea;
} CharCanvas;

typedef struct {
    void *resource;
    u32 unk_04;
    u16 unk_08;
} Font;

typedef struct {
    CharCanvas *canvas;
    Font *font;
    int hSpace;
    int vSpace;
} TextCanvas;

/* A canvas text is drawn on: BG0 of a display, with a copy of its tiles in
 * memory and a task that sends it to the screen, or a sprite's tiles. */
typedef struct UiCanvas {
    CharCanvas canvas;
    TextCanvas text;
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

#define UI_SCREEN_HEIGHT 192

/* The screen function called from the next frame on. */
extern void func_ov004_021e7744(UiScreenFunc screen);
/* Values handed from screen to screen: read the pair (either may be 0) ... */
extern void func_ov004_021e76cc(int *first, int *second);
/* ... and write it. */
extern void func_ov004_021e76f4(int first, int second);
/* A second such pair. */
extern void func_ov004_021e7730(int first, int second);

/* Plays a sound effect. */
extern void func_ov004_021f8988(int sound);

/* Buttons: pressed now, pressed or repeating, released. */
extern BOOL func_ov004_021ffb10(int keys);
extern BOOL func_ov004_021ffaec(int keys);
extern BOOL func_ov004_021ffac8(int keys);

/* Stylus: touched inside now, held inside; the same for a corner and size. */
extern BOOL func_ov004_021ff9f0(const UiRect *rect);
extern BOOL func_ov004_021ffa5c(const UiRect *rect);
extern BOOL func_ov004_021ff8d0(const UiArea *area);
/* Stylus position; FALSE if it is not on the screen. */
extern BOOL func_ov004_021ff888(UiPoint *out);
/* Rectangle from a corner and a size. */
extern void func_ov004_021ff2b0(const UiPoint *corner, const UiPoint *size, UiRect *out);

/* Sprites. `index` -1 stands for every entry. */
extern UiSprite *func_ov004_021fe2b0(int display, int count, int priority);
extern UiSprite *func_ov004_021fe548(int display, int cell, int priority);
extern UiOam *func_ov004_021fe218(UiSprite *sprite, int index);
extern void func_ov004_021fe224(UiSprite *sprite);
extern void func_ov004_021fdf50(UiSprite *sprite, int index, int priority);
extern void func_ov004_021fdfc4(UiSprite *sprite, int index, int x, int y);
extern void func_ov004_021fe158(UiSprite *sprite, int index, int mode, int affine);
/* A cell's entries: added on their own, or copied to `out`. */
extern UiOam *func_ov004_021fe590(int display, int cell);
extern void func_ov004_021fe5c8(int display, int cell, UiOam *out);

/* Tasks: added to a list, removed from it. */
extern UiTask *func_ov004_02200900(int list, UiTaskFunc func, void *arg, u8 priority);
extern void func_ov004_0220084c(int list, UiTask *task);
/* Has a task call another function from the next frame on. */
extern void func_ov004_0220086c(UiTask *task, UiTaskFunc func);

/* memcmp. It only reads memory, and "pure" tells the compiler so: a pointer
 * read before a call is not read again after it. No form of func_ov004_021f9760
 * without the attribute was found that matches. func_ov004_021f9614 and
 * func_ov004_021ef684 rely on it as well, but would also match with the pointer
 * kept in a local variable. */
extern int func_020a734c(const void *a, const void *b, u32 size) __attribute__((pure));

/* Allocates zeroed memory. */
extern void *func_ov004_021ff71c(u32 size, int align);
/* Frees what `pointer` points at and clears it. */
extern void func_ov004_021ff6cc(void *pointer);

/* Text: the canvas of a display, drawing in a box, sending it to the screen. */
extern UiCanvas *func_ov004_021fef2c(int display, int font);
extern void func_ov004_021fec2c(UiCanvas *canvas, int x, int y, int width, int height, int color,
                                int flags, const u16 *text);
extern void func_ov004_021feb4c(UiCanvas *canvas);

/* The message window of the top screen; FALSE if it is open already. */
extern BOOL func_ov004_021e3620(int message, int number, int digit);

#endif
