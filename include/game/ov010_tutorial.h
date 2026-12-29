/* Scene state for the tutorial. */
#ifndef GAME_OV010_TUTORIAL_H_
#define GAME_OV010_TUTORIAL_H_

#include "ov010_core.h"

typedef struct {
    char *tiles;
    u16 width, height;              /* tiles */
    short rows[MAP_COLUMNS];        /* which row of the picture each row of the map holds */
    short y, oldY;                  /* how far it is scrolled, in pixels */
    u16 speed, heldFrames;          /* of scrolling with the keys */
} TextPicture;

/* Icons of a row in Tutorial.iconCells. */
enum { ICON_OPEN, ICON_CLOSED, ICON_NEW, ICONS };

typedef struct Tutorial {
    int chosen;                     /* the item where the cursor goes when the list is drawn */
    int page;
    int fade, fadeLength;
    SpriteManager sprites;          /* 0x10 */
    RangeScrollBar *bar;
    int listScroll;                 /* while a text is open */
    TouchButton returnButton;       /* 0x34 */
    TouchButton cardButton;         /* 0x58: more of the card's text */
    Tree *tree;
    TreeList *list;
    Cursor cursor;                  /* 0x84 */
    int unkfc[22];
    void *animationFile, *cellFile; /* 0x154 */
    AnimationBank *animationBank;
    CellBank *cellBank;
    char *headings;                 /* 0x164: texts of the game, at gOv010_HeadingOffsets */
    int *nameOffsets;
    char *names;                    /* those of TUTO_Name */
    TextPicture text;               /* 0x170 */
    void *iconCells[ICONS];
    CellAnimation newIcon;          /* 0x1cc: "NEW" flashes */
    struct {
        u32 redraw : 1;
        u32 findCursor : 1;         /* puts the cursor on the chosen item */
        u32 back : 1;               /* the button or B */
        u32 nextCardText : 1;       /* the other button or Y */
        u32 confirm : 1;            /* A or a touch */
        u32 cardLoading : 1;        /* its text is still being drawn */
        u32 cardShown : 1;
        u32 : 25;
    } flags;                        /* 0x220 */
} Tutorial;

extern Tutorial gOv010_Tutorial;

#endif
