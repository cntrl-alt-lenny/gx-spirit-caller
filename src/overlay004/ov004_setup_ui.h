#ifndef OV004_SETUP_UI_H
#define OV004_SETUP_UI_H

/* Toolkit shared by the screens of Nintendo's Wi-Fi settings program, the ARM
 * code of overlay 004: buttons, stylus, sprites, text, sounds, tasks and the
 * switch from one screen to the next. */

#include "game/types.h"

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

/* One member of a table of points or rectangles, for the tables whose members
 * have symbols of their own: entry i is [i][0]. */
typedef u16 UiPointColumn[2];
typedef u16 UiRectColumn[4];

/* One hardware sprite entry. */
typedef struct {
    u32 attr01;
    u16 attr2;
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

/* A canvas text is drawn on. */
typedef struct UiCanvas UiCanvas;

/* A function called once per frame until it is removed, with the argument the
 * task was made with. */
typedef struct UiTask UiTask;
typedef void (*UiTaskFunc)(UiTask *task, void *arg);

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
extern void func_ov004_021e7958(UiScreenFunc screen);
/* Values handed from screen to screen: read the pair (either may be 0) ... */
extern void func_ov004_021e78e0(int *first, int *second);
/* ... and write it. */
extern void func_ov004_021e7908(int first, int second);
/* A second such pair. */
extern void func_ov004_021e7944(int first, int second);

/* Plays a sound effect. */
extern void func_ov004_021f8be8(int sound);

/* Buttons: pressed now, pressed or repeating, released. */
extern BOOL func_ov004_021ffd70(int keys);
extern BOOL func_ov004_021ffd4c(int keys);
extern BOOL func_ov004_021ffd28(int keys);

/* Stylus: touched inside now, held inside; the same for a corner and size. */
extern BOOL func_ov004_021ffc50(const UiRect *rect);
extern BOOL func_ov004_021ffcbc(const UiRect *rect);
extern BOOL func_ov004_021ffb30(const UiArea *area);
/* Stylus position; FALSE if it is not on the screen. */
extern BOOL func_ov004_021ffae8(UiPoint *out);
/* Rectangle from a corner and a size. */
extern void func_ov004_021ff510(const UiPoint *corner, const UiPoint *size, UiRect *out);

/* Sprites. `index` -1 stands for every entry. */
extern UiSprite *func_ov004_021fe510(int display, int count, int priority);
extern UiSprite *func_ov004_021fe7a8(int display, int cell, int priority);
extern UiOam *func_ov004_021fe478(UiSprite *sprite, int index);
extern void func_ov004_021fe484(UiSprite *sprite);
extern void func_ov004_021fe1b0(UiSprite *sprite, int index, int priority);
extern void func_ov004_021fe224(UiSprite *sprite, int index, int x, int y);
extern void func_ov004_021fe3b8(UiSprite *sprite, int index, int mode, int affine);
/* A cell's entries: added on their own, or copied to `out`. */
extern UiOam *func_ov004_021fe7f0(int display, int cell);
extern void func_ov004_021fe828(int display, int cell, UiOam *out);

/* Shows layers of a display (1 top, 0 bottom). */
extern void func_ov004_021ff890(int display, int layers);

/* Tasks: added to a list, removed from it. */
extern UiTask *func_ov004_02200b60(int list, UiTaskFunc func, void *arg, int priority);
extern void func_ov004_02200aac(int list, UiTask *task);
/* Has a task call another function from the next frame on. */
extern void func_ov004_02200acc(UiTask *task, UiTaskFunc func);

/* memcmp. It only reads, and the original was compiled knowing that: pointers
 * read before a call are not read again after it. */
extern int func_020a7440(const void *a, const void *b, u32 size) __attribute__((pure));

/* Allocates zeroed memory. */
extern void *func_ov004_021ff97c(u32 size, int align);
/* Frees what `pointer` points at and clears it. */
extern void func_ov004_021ff92c(void *pointer);

/* Text: the canvas of a display, drawing in a box, sending it to the screen. */
extern UiCanvas *func_ov004_021ff18c(int display, int font);
extern void func_ov004_021fee8c(UiCanvas *canvas, int x, int y, int width, int height, int color,
                                int flags, const u16 *text);
extern void func_ov004_021fedac(UiCanvas *canvas);

/* The message window of the top screen; FALSE if it is open already. */
extern BOOL func_ov004_021e3834(int message, int number, int digit);

#endif
