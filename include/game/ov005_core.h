/* game/ov005_core.h: overlay 5, the screen parts that other overlays use: a scroll bar, a list that
 * shows a tree of items, and a keyboard for names. ov005_local.h has what only overlay 5 needs. */
#ifndef GAME_OV005_CORE_H_
#define GAME_OV005_CORE_H_

#include "types.h"

typedef struct ScrollBarArea {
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

/* Roster and player screens copy these tables before drawing. */
#include "portrait_offsets.h"
typedef struct { ScrollBarArea areas[SCROLL_AREAS]; } ScrollBarAreas;

typedef struct ScrollBar {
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

/* Always clears gOv005_ScrollBar, even when overlays 10 and 15 pass their own bar. */
extern int Ov005_ClearGlobalScrollBar(ScrollBar *);
extern int Ov005_UpdateScrollBar(ScrollBar *bar);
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

typedef struct TreeFile {
    char tag[4];                    /* "ITTM" */
    int count;
    int size;
    TreeItem root;
    TreeItem items[1];
} TreeFile;

enum { ITEM_SHOWN = 1, ITEM_OPEN = 2, ITEM_NEW = 4 };       /* states of an item */
typedef struct Tree {
    void *file;                     /* 0 when the tree was not loaded from a file */
    TreeFile *header;
    TreeItem *items;
    void *end;                      /* of the tree file */
    u16 *states;                    /* one for each item */
    int shownCount;
    u32 changed : 1, : 31;          /* shownCount has to be counted again */
} Tree;                             /* 0x1c bytes */

/* A place among the children of an item. */
typedef struct ChildCursor {
    TreeItem *first;
    TreeItem *next;                 /* the first one again behind the last */
    int unk8;                       /* not used */
} ChildCursor;                      /* 0xc bytes */

#define NO_ICON 0x3fff
enum { LIST_STILL, LIST_GOES_UP, LIST_GOES_DOWN };

/* An item that the list shows, at any place; id 0 is behind the last one. */
typedef struct ListRow {
    char *text;
    int id;
    short drawnY;                   /* in the picture of 256 lines, -1 if it is not there */
    u16 level;                      /* below the root; each one is 16 pixels further right */
    u16 icons[2];                   /* ROW_ICON_... */
} ListRow;                          /* 0x10 bytes */
#define ROW_ICON_NUMBER 0x3fff      /* or NO_ICON */
#define ROW_ICON_FLAGS 0xc000

/* Where a row is on the screen. */
typedef struct {
    int id;
    ScrollBarArea area;
} ListRowArea;                      /* 0xc bytes */

/* An icon on the screen. */
typedef struct {
    u16 icon : 14;                  /* in iconCells, or NO_ICON */
    u16 flags : 2;                  /* always 0 */
    short x, y;
    short unk06;
    int unk08;                      /* 0; not used */
    char pad0c[0x54];
} ListIcon;                         /* 0x60 bytes */

typedef struct TreeList {
    Tree *tree;
    int unk04, unk08;
    ScrollBarArea window;           /* 0x0c: pixels */
    u16 width, height;              /* tiles; four rows of tiles more than the window */
    char *tiles[2];                 /* 0x18: of the two pages */
    int map;
    u16 palette;
    u16 unk26;
    ListRowArea *rowAreas;          /* 0x28: what the player touches */
    int *rowIds;                    /* the items in the rows on the screen */
    int x, y;                       /* 0x30: how far the list is scrolled, in pixels */
    u16 spriteCount;                /* 0x38: of the last frame */
    u16 iconSpacing;
    ListIcon *icons;
    void **iconCells;                 /* 0x40 */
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
    ListRow *rows;                  /* 0x60 */
    void (*onTouch)(int id, ScrollBarArea *row);
    struct SoundEntry *(*onScrolled)(void);        /* after a scroll by one row */
    /* The text of an item, and its icons: numbers in iconCells or NO_ICON. */
    char *(*getRow)(int id, int *icon1, int *icon2);
} TreeList;                         /* 0x70 bytes */

extern Tree gOv005_Tree;
extern TreeList gOv005_TreeList;

extern void Ov005_ClearGlobalTreeAndResetFields(Tree *tree);
extern void Ov005_FreeTree(Tree *tree);
extern void Ov005_LoadTree(Tree *tree, const char *path);
extern void Ov005_SetTreeFile(Tree *tree, TreeFile *file);      /* a tree that is in memory */
extern TreeFile *Ov005_MakeFlatTree(Tree *tree, int count);     /* one without branches */
extern int Ov005_GetTreeItemCount(Tree *tree);                  /* without the root */
/* How many items are shown: those with ITEM_SHOWN and only open ones above them. */
extern int Ov005_CountShownItems(Tree *tree, int levels);
extern int Ov005_GetChildCount(Tree *tree, int id);
/* Both return the id of a child, 0 if there is none. */
extern int Ov005_GetFirstChild(Tree *tree, int id, ChildCursor *cursor);
extern int Ov005_GetNextChild(Tree *tree, ChildCursor *cursor);
extern int Ov005_GetItemParent(Tree *tree, int id);
extern void Ov005_SetItemState(Tree *tree, int id, int state);          /* adds ITEM_... */
extern void Ov005_ClearItemState(Tree *tree, int id, int state);        /* takes it away */
extern u16 Ov005_GetItemState(Tree *tree, int id, u32 state);           /* tests it */
extern int Ov005_GetItemValue(Tree *tree, int id);
extern int Ov005_GetItemGroup(Tree *tree, int id);
extern void Ov005_SetItemValueAndGroup(Tree *tree, int id, int value, int group);

extern void Ov005_InitTreeList(TreeList *list, Tree *tree, const ScrollBarArea *window,
    int background, int palette, char *(*getRow)(int id, int *icon1, int *icon2));
extern void Ov005_ReadTreeRows(TreeList *list);                 /* asks for all rows again */
/* A scroll by one row, a touch, and the sprites of the icons. Returns 1 while the list scrolls. */
extern int Ov005_UpdateTreeList(TreeList *list, int time, void *manager, void *out);
extern void Ov005_SendTreeListScroll(TreeList *list);           /* writes the scroll register */
extern void Ov005_FreeTreeList(TreeList *list);
extern void Ov005_SetTreeListPosition(TreeList *list, int x, int y);
extern void Ov005_GetTreeListPosition(TreeList *list, int *x, int *y);
extern void Ov005_DrawTreeList(TreeList *list);
extern void Ov005_WriteTreeListMap(TreeList *list);
extern int Ov005_GetVisibleRowCount(TreeList *list);            /* on the screen */
extern int Ov005_GetRowHeight(TreeList *list);
extern int Ov005_GetItemInRow(TreeList *list, int row);         /* of the rows on the screen */
extern int Ov005_FindItemRow(TreeList *list, int id);   /* of all rows; -1 if it is not shown */
/* Both scroll by one row in the given time. */
extern void Ov005_ScrollTreeListUp(TreeList *list, int time);
extern void Ov005_ScrollTreeListDown(TreeList *list, int time);
extern void Ov005_SetTouchCallback(TreeList *list, void (*onTouch)(int id, ScrollBarArea *row));
struct SoundEntry;
extern void Ov005_SetScrollCallback(TreeList *list, struct SoundEntry *(*onScrolled)(void));
extern void Ov005_SetTreeListIcons(TreeList *list, int iconsPerRow, void **iconCells,
    void *animationBank, void *cellBank);

/* The keyboard: a scene of its own, on both screens, that changes a text. */
typedef enum {                      /* what it asks for */
    KEYBOARD_NAME,
    KEYBOARD_DECK,                  /* the name of a deck */
    KEYBOARD_RECIPE,                /* and of a recipe; these two may have 12 letters, not 10 */
    KEYBOARD_FIRST_NAME,            /* from here on the player cannot go back */
    KEYBOARD_CONFIRMED_NAME         /* asks "Is this OK?" at the end */
} KeyboardKind;
extern int Ov005_SetKeyboardText(char *text, int kind);         /* gets the new text as well */
extern int Ov005_SetKeyboardFontMemory(char *memory, int size); /* 0: it allocates its own */
extern int Ov005_RunKeyboardScene(void);        /* once a frame; returns 1 at the end */
extern int Ov005_IsTextEntered(void);           /* after it; 0 if the player went back */

#endif /* GAME_OV005_CORE_H_ */
