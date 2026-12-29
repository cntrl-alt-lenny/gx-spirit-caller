/* Scene state for the puzzles. */
#ifndef GAME_OV010_PUZZLES_H_
#define GAME_OV010_PUZZLES_H_

#include "ov010_core.h"

enum { ICON_OPEN, ICON_CLOSED, ICON_SOLVED, ICON_UNSOLVED, ICON_NEW, ICONS };
#define TEXTS 77
#define DIFFICULTIES 3
typedef struct Puzzles {
    int page;
    int chosen;                     /* the item where the cursor goes when the list is drawn */
    int fadeLength, fade;
    int puzzle;                     /* 0x10: to start, or NO_PUZZLE */
    int level;                      /* for Duel_SetUpPuzzle; the name is a guess */
    SpriteManager sprites;          /* 0x18 */
    RangeScrollBar *bar;
    int unk38;
    TouchButton returnButton;       /* 0x3c */
    TouchButton startButton;        /* 0x60 */
    Tree *tree;
    TreeList *list;
    Cursor cursor;                  /* 0x8c */
    int unk104[22];
    void *animationFile, *cellFile; /* 0x15c */
    AnimationBank *animationBank;
    CellBank *cellBank;
    void *iconCells[ICONS];
    CellAnimation newIcon;          /* 0x180: "NEW" flashes */
    CardFiles gameText;               /* 0x1d4: the first word is the language */
    int textOffsets[TEXTS];
    char *texts;
    int difficultyOffsets[DIFFICULTIES];
    char *difficulties;             /* their names */
    struct {
        u32 redraw : 1;
        u32 findCursor : 1;         /* puts the cursor on the chosen item */
        u32 back : 1;               /* the button or B */
        u32 start : 1;              /* the other button */
        u32 confirm : 1;            /* A or a touch */
        u32 : 27;
    } flags;                        /* 0x358 */
} Puzzles;

extern Puzzles gOv010_Puzzles;

#endif
