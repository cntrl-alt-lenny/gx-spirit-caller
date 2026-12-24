/* game/ov005_core.h: shared declarations for overlay 5, the screen parts that other overlays use:
 * a name keyboard, a list with a scroll bar, dialogs. */
#ifndef GAME_OV005_CORE_H_
#define GAME_OV005_CORE_H_

#include "game/types.h"

typedef struct {
    short left, top, right, bottom;
} ScrollBarArea;

/* What the player touches; the scroll bar moves as long as the touch lasts. */
enum {
    SCROLL_NONE,
    SCROLL_THUMB,
    SCROLL_BACK_ONE,                /* the arrow at the start */
    SCROLL_ON_ONE,                  /* the arrow at the end */
    SCROLL_BACK_PAGE,               /* the track before the thumb */
    SCROLL_ON_PAGE                  /* the track behind it */
};

enum {
    SCROLL_AREA_TRACK, SCROLL_AREA_BACK, SCROLL_AREA_ON,
    SCROLL_AREA_THUMB,              /* the thumb at value 0 */
    SCROLL_AREA_THUMB_END,          /* the thumb at the highest value */
    SCROLL_AREAS
};

typedef struct {
    int horizontal;
    int value;                      /* the first row on the screen */
    int max;
    int page;
    int offset;                     /* goes down when the value goes up */
    int active;
    int action;
    int timer;                      /* repeats an arrow or a page */
    int x, y;                       /* 0x20: where the thumb was touched */
    int savedOffset, savedValue;    /* offset and value at that time */
    int lastValue;
    union {
        ScrollBarArea areas[SCROLL_AREAS];
        struct {                    /* the same five */
            ScrollBarArea track, back, on, thumb, thumbEnd;
        };
    };
} ScrollBar;                        /* 0x5c bytes */
extern ScrollBar gOv005_ScrollBar;

/* Always clears gOv005_ScrollBar. Some callers give it a scroll bar; overlays 10 and 15 even give
 * one of their own, which does not change. */
extern int Ov005_ClearScrollBar();
extern int Ov005_UpdateScrollBar(ScrollBar *scrollBar);
extern int Ov005_GetScrollThumbPosition(ScrollBar *scrollBar);   /* in pixels, along the bar */

/* A tree of numbered items, and a list on the lower screen that shows it: one row of 16 pixels for
 * each item, those below an open one included. The names of the types come from this use. */
typedef struct {
    int id;                         /* 0 is the root */
    int parent;
    int next;                       /* the next child of the same parent, round and round */
    int children;                   /* their number */
    int group;
    int value;                      /* for the user of the tree: the number of a text */
    int unk18;
} TreeItem;                         /* 0x1c bytes */

typedef struct {
    char tag[4];                    /* "ITTM" */
    int count;
    int size;
    TreeItem root;
    TreeItem items[1];
} TreeFile;

enum { ITEM_SHOWN = 1, ITEM_OPEN = 2, ITEM_NEW = 4 };       /* states of an item */
typedef struct {
    void *file;                     /* 0 when the tree was not loaded from a file */
    TreeFile *header;
    TreeItem *items;
    void *end;                      /* of the tree file */
    u16 *states;                    /* one for each item */
    int shownCount;
    u32 changed : 1, : 31;          /* shownCount has to be counted again */
} Tree;                             /* 0x1c bytes */

#define NO_ICON 0x3fff
enum { LIST_STILL, LIST_GOES_UP, LIST_GOES_DOWN };
typedef struct {
    Tree *tree;
    int unk04, unk08;
    ScrollBarArea window;           /* 0x0c: pixels */
    u16 width, height;              /* tiles; four rows of tiles more than the window */
    int tiles[2];                   /* 0x18: of the two pages */
    int map;
    u16 palette;
    u16 unk26;
    void *rowAreas;                 /* 0x28: what the player touches */
    int *rowIds;                    /* the items in the rows on the screen */
    int x, y;                       /* 0x30: how far the list is scrolled, in pixels */
    u16 spriteCount;                /* 0x38: of the last frame */
    u16 iconSpacing;
    void *icons;
    int *iconCells;                 /* 0x40 */
    void *animationBank;
    void *cellBank;
    int timer, duration;            /* 0x4c: of a scroll by one row */
    int direction;                  /* LIST_... */
    int startY;
    u16 background : 2;             /* 0x5c: of the sub engine */
    u16 twoPages : 1;               /* draws into the page that is not on the screen */
    u16 page : 1;
    u16 iconsPerRow : 2;
    u16 levels : 4;                 /* how deep the tree may be */
    u16 : 6;
    u16 unk5e;
    void *rows;                     /* 0x60 */
    void (*onTouch)(int id, ScrollBarArea *row);
    int (*onScrolled)(void);        /* after a scroll by one row */
    /* The text of an item, and its icons: numbers in iconCells or NO_ICON. */
    char *(*getRow)(int id, int *icon1, int *icon2);
} TreeList;                         /* 0x70 bytes */

extern Tree data_ov005_021b1cb4;
extern TreeList data_ov005_021b1cdc;

extern void func_ov005_021aae28(Tree *tree);                /* clears it */
extern void func_ov005_021aae60(Tree *tree);                /* frees it */
extern TreeFile *func_ov005_021aaf2c(Tree *tree, int count);    /* makes a tree without branches */
extern int func_ov005_021ab028(Tree *tree, int levels);     /* how many items are shown */
extern void func_ov005_021ab24c(Tree *tree, int id, int state);     /* adds ITEM_... */
extern int func_ov005_021ab2c0(Tree *tree, int id);         /* its value */
extern int func_ov005_021ab2d4(Tree *tree, int id);         /* its group */
extern void func_ov005_021ab2e8(Tree *tree, int id, int value, int group);
extern void func_ov005_021ab308(TreeList *list, Tree *tree, const ScrollBarArea *window,
    int background, int palette, char *(*getRow)(int id, int *icon1, int *icon2));  /* sets up */
extern void func_ov005_021ab5cc(TreeList *list);            /* asks for all rows again */
/* A scroll by one row, a touch, and the sprites of the icons. Returns 1 while the list scrolls. */
extern int func_ov005_021ab778(TreeList *list, int time, void *manager, void *out);
extern void func_ov005_021aba20(TreeList *list);            /* writes the scroll register */
extern void func_ov005_021abb1c(TreeList *list);            /* frees it */
extern void func_ov005_021abb88(TreeList *list, int x, int y);      /* scrolls to there */
extern void func_ov005_021abb94(TreeList *list, int *x, int *y);    /* where it is */
extern void func_ov005_021abd7c(TreeList *list);            /* draws the rows */
extern void func_ov005_021ac814(TreeList *list);            /* writes the map */
extern int func_ov005_021ac87c(TreeList *list);             /* rows on the screen */
extern int func_ov005_021ac8c0(TreeList *list);             /* the height of a row */
extern int func_ov005_021ac8c8(TreeList *list, int row);    /* the item in it */
extern void func_ov005_021ac928(TreeList *list, int time);  /* scrolls up by one row */
extern void func_ov005_021ac95c(TreeList *list, int time);  /* and down */
extern void func_ov005_021ac9c4(TreeList *list, void (*onTouch)(int id, ScrollBarArea *row));
extern void func_ov005_021ac9cc(TreeList *list, int (*onScrolled)(void));
extern void func_ov005_021ac9d4(TreeList *list, int iconsPerRow, int *iconCells,
    void *animationBank, void *cellBank);

#endif /* GAME_OV005_CORE_H_ */
