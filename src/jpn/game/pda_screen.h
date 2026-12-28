/* game/pda_screen.h: what the screens in the style of the player's PDA share: overlay 19, the list
 * of duelists, overlay 17, the closet, and overlay 16, the friend menu. All run together with
 * overlay 5, whose scroll bar they use.
 *
 * The main engine has the upper screen, the sub engine the lower one, which is touched. The sprites
 * are in /MyRoom/PDA/PDA_Obj. */
#ifndef GAME_PDA_SCREEN_H_
#define GAME_PDA_SCREEN_H_

#include "ov005_core.h"
#include "scene2d.h"

/* Texts of the game. */
enum { TEXT_OK = 0x1f, TEXT_LEVEL = 0x6ca };    /* the second one is "Lv.%d" */

/* The sprites of the screens: numbers of animations in PDA_Obj.LZnanr. */
enum {
    PDA_SELECTION,                  /* a blue bar behind the chosen row */
    PDA_ARROW_UP = 2,
    PDA_ARROW_DOWN,
    PDA_SCROLL_THUMB,
    PDA_WINS,                       /* a cup */
    PDA_LOSSES,                     /* a white flag */
    PDA_DRAWS,                      /* a person with both arms out */
    PDA_PLACE_UNKNOWN,              /* a question mark */
    PDA_PLACE_OUTSIDE,              /* the sun */
    PDA_PLACE_INSIDE,               /* a house */
    PDA_BUTTON_FRAME,               /* around the chosen button */
    PDA_GO,                         /* a running person: crossed out, plain, pressed */
    PDA_GO_FRAME,
    PDA_BACK,                       /* this and the next ones are plain or pressed */
    PDA_CLOTHES,
    PDA_DISK,                       /* crossed out, plain, pressed */
    PDA_SPIRIT,
    PDA_TITLE,
    PDA_OK,
    PDA_OK_JAPANESE,
    PDA_ERASE,                      /* one for each language */
    PDA_NO_SPIRIT = 27,             /* PDA_SPIRIT crossed out */
    PDA_ASLEEP,                     /* a sleeping face */
    PDA_SPRITES
};

typedef struct {
    AnimationBank *animationBank;
    CellBank *cellBank;
    CellAnimation *sprites[PDA_SPRITES];
    void *files[2];                 /* the ncer and the nanr */
} PdaSprites;                       /* 0x84 bytes */

/* The sprites of a person, a part of a person or a spirit. */
typedef struct {
    AnimationBank *animationBank;
    CellBank *cellBank;
    CellAnimation *sprites[19];
    void *files[2];
} FigureSprites;                    /* 0x5c bytes */

/* Where a button is, and how its sprite is sorted: sprites with a lower order are in front. */
typedef struct Button {
    u16 x, y;
    u8 width, height;
    u16 priority, order;
} Button;                           /* 10 bytes */

/* A window that comes down over the lower screen: the text is on BG0, the frame on BG1. */
enum { DIALOG_NO_BUTTON, DIALOG_OK, DIALOG_YES_NO };
enum { DIALOG_COMING, DIALOG_OPEN, DIALOG_GOING };
#define DIALOG_SECOND_LOOK 0x10     /* a flag beside the buttons: the other pair of pictures */
#define DIALOG_STEPS 8
#define SCREEN_HEIGHT 192
/* The place of the OK button. */
#define IS_ON_OK(x, y, buttonY) \
    ((x) >= 104 && (y) >= (buttonY) && (x) < 152 && (y) < (buttonY) + 18)
/* And those of YES and NO. */
#define IS_ON_YES(x, y, buttonY) \
    ((x) >= 48 && (y) >= (buttonY) && (x) < 96 && (y) < (buttonY) + 18)
#define IS_ON_NO(x, y, buttonY) \
    ((x) >= 160 && (y) >= (buttonY) && (x) < 208 && (y) < (buttonY) + 18)
enum { CHOICE_YES, CHOICE_NO };
typedef struct Dialog {
    int buttons;
    int state;
    int visible;
    int touched;                    /* the button is under the touched point */
    int choice;                     /* CHOICE_YES or CHOICE_NO, with DIALOG_YES_NO */
    int height;
    int buttonY;
    int step;
} Dialog;                           /* 0x20 bytes */

#endif /* GAME_PDA_SCREEN_H_ */
