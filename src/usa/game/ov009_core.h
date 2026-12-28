/* game/ov009_core.h: overlay 9, the card passwords.
 *
 * On the touch screen the player types the eight digits of a password on a keypad; the upper
 * screen shows them. If the password belongs to a card that can be had, the upper screen shows the
 * card and a dialog offers it for DP, the money of the game. One password starts the credits.
 *
 * The files are in /Password; the table of scenes in main (gSceneTable) calls it "password". */
#ifndef GAME_OV009_CORE_H_
#define GAME_OV009_CORE_H_

#include "game/card_files.h"
#include "scene2d.h"
#include "script_player.h"

/* The dialog on the touch screen. It slides in from above. */
enum { DIALOG_OK, DIALOG_YES_NO, DIALOG_NO_BUTTON };            /* type */
enum { DIALOG_SLIDES_IN, DIALOG_WAITS, DIALOG_SLIDES_OUT };     /* phase */
enum { CHOICE_YES, CHOICE_NO };
#define DIALOG_SLIDE_FRAMES 8

typedef struct {
    int answer;                     /* 1 after "yes" */
    int finished;                   /* set by the keypad: closes a dialog without a button */
    int type;
    int phase;
    int text;                       /* TEXT_, from TEXT_PASSWORDS on */
    int touched;                    /* the pen is on a button */
    int choice;
    int height;                     /* 0x1c: pixels */
    int buttonY;                    /* 0x20: from the top of the text */
    int slide;                      /* 0x24: 0 to DIALOG_SLIDE_FRAMES */
} Dialog;                           /* 0x28 bytes */

/* What Ov009_OpenDialog can say. */
enum { DIALOG_PRICE, DIALOG_NOT_AVAILABLE, DIALOG_CHECKING, DIALOG_ACQUIRED };

/* Texts of the game. */
enum { TEXT_YES = 29, TEXT_NO, TEXT_OK };
#define TEXT_PASSWORDS 0x1b8        /* the number of the first text of this scene is 2 more */
enum {
    TEXT_CHECKING = 2,
    TEXT_PRICE = 9,                 /* "You need %d DP to acquire this card. Will you pay?" */
    TEXT_TOO_EXPENSIVE,
    TEXT_NOT_AVAILABLE,
    TEXT_ACQUIRED
};

/* The buttons of the dialog, from its left edge and from buttonY. */
#define DIALOG_BUTTON_WIDTH 48
#define DIALOG_BUTTON_HEIGHT 18
#define OK_X 0x68
#define YES_X 0x30
#define NO_X 0xa0
#define IS_ON_DIALOG_BUTTON(x, y, left, top) \
    ((x) >= (left) && (y) >= (top) && (x) < (left) + DIALOG_BUTTON_WIDTH \
        && (y) < (top) + DIALOG_BUTTON_HEIGHT)

/* The upper screen: the digits, or the card. */
enum { DISPLAY_IDLE, DISPLAY_CHECKING, DISPLAY_RIGHT, DISPLAY_WRONG };

typedef struct Display {
    int state;
    int timer;
    Script *script;                 /* shows the picture of the card */
    int card;
    int cardShown;                  /* 0x10 */
    char path[0x20];                /* of the picture */
    AnimationBank *animationBank;   /* 0x34 */
    CellBank *cellBank;
    CellAnimation *animation;
    void *files[2];                 /* 0x40: ncer and nanr */
} Display;                          /* 0x48 bytes */

/* The keypad, and the state of the scene. The keys are numbered from the right and from below. */
#define DIGITS 8
#define NO_DIGIT 15
enum { KEYPAD_WAIT, KEYPAD_RUN, KEYPAD_LEAVE };                 /* state */
enum { STEP_TYPE, STEP_CHECK, STEP_RESULT, STEP_AGAIN };        /* step */

typedef struct Keypad {
    int price;                      /* of the card, 0 if it is not available */
    AnimationBank *animationBank;
    CellBank *cellBank;
    CellAnimation *animation;
    void *files[2];                 /* 0x10: ncer and nanr */
    u32 digits;                     /* 0x18: four bits each, the last one lowest */
    int position;                   /* of the next digit; 7 is the first */
    int card;                       /* 0x20 */
    int state;
    int step;
    Script *script;
    int timer;                      /* 0x30 */
    int column;                     /* 0 to 3, of the key that is chosen */
    int row;
    int besideKeys;                 /* 0x3c: the pen touches no key */
} Keypad;                           /* 0x40 bytes */

/* Ov009_GetKeyCode: 0 to 9, or one of these. The lower half is the number of the button. */
enum {
    KEY_CODE_LEFT = 0xfa, KEY_CODE_RIGHT, KEY_CODE_OK, KEY_CODE_ERASE_ALL, KEY_CODE_EMPTY,
    KEY_CODE_NONE
};

typedef struct {
    u16 x, y, width, height;
    u16 priority;                   /* of its sprites */
    u16 list;                       /* which list of sprites */
} Button;

/* Twenty contiguous records with independent labels. Digits occupy 0..9, the six buttons
 * 10..15, the money icon 16 and the money box 17. Left-column cursor positions 18 and 19
 * correspond to row 2 (unreachable) and row 3 (empty key). */
#define KEYS 12                     /* the small ones */
#define BUTTON_CURSOR 16            /* + row: where the cursor goes when there is no key */
extern Button gOv009_Buttons[10];
extern Button gOv009_LeftButton, gOv009_RightButton, gOv009_OkButton, gOv009_EraseAllButton;
extern Button gOv009_BackButton;
extern Button gOv009_PageButton;    /* the rest of the card's text, also with the Y button */
extern Button gOv009_MoneyIcon;
extern Button gOv009_MoneyBox[3];

/* The scene: which step runs. */
typedef struct {
    int step;
    int unk4;                       /* cleared after each step, not used */
} Password;
typedef int (*Ov009Step)(void);     /* returns 1 when the step is finished */
typedef struct {
    Ov009Step steps[4];    /* Three callbacks and a null terminator. */
    u32 pad[5];
} PasswordSteps;
extern PasswordSteps gOv009_PasswordSteps;

extern Dialog gOv009_Dialog;
extern Display gOv009_Display;
extern Keypad gOv009_Keypad;
extern Password gOv009_Password;
extern CardFiles gOv009_GameText;     /* the loaded texts of the game */
extern char gOv009_FontBuffer[];

extern const SpriteFiles gOv009_DisplayFiles, gOv009_KeypadFiles;

extern char gOv009_PathBgUe[], gOv009_PathCursorUe[];
extern char gOv009_CardPathFormat[];                /* "/card128/%04d.5bg" */
extern char gOv009_PathBgBackground[], gOv009_PathDialogBase01[], gOv009_PathObjNumDp[];
extern char gOv009_PathCursorSita[], gOv009_PathDialogUnite01[];

extern void Ov009_ConstructDialog(Dialog *dialog);
extern void Ov009_DestroyDialog(Dialog *dialog);
extern int Ov009_OpenDialog(Dialog *dialog, u32 message);
extern int Ov009_CloseDialog(Dialog *dialog);
extern int Ov009_UpdateDialog(Dialog *dialog);      /* returns 1 when it is gone */
extern int Ov009_DrawDialogCursor(Dialog *dialog);
extern int Ov009_LayOutDialog(Dialog *dialog, int type, int text);

extern void Ov009_ConstructDisplay(Display *display);
extern void Ov009_DestroyDisplay(Display *display);
extern int Ov009_InitDisplay(Display *display);
extern int Ov009_EndDisplay(Display *display);
extern int Ov009_UpdateDisplay(Display *display);
extern int Ov009_DrawDisplay(Display *display);
extern int Ov009_SetDisplayCard(Display *display, int card, int always);
extern int Ov009_SetDisplayCardShown(Display *display, int shown);
extern int Ov009_GetDisplayCard(Display *display);

extern void Ov009_ConstructKeypad(Keypad *keypad);
extern void Ov009_DestroyKeypad(Keypad *keypad);
extern int Ov009_InitKeypad(Keypad *keypad);
extern int Ov009_EndKeypad(Keypad *keypad);
extern int Ov009_UpdateKeypad(Keypad *keypad);      /* returns 1 when the scene is over */
extern int Ov009_DrawKeypad(Keypad *keypad);
extern int Ov009_LoadKeypadGraphics(Keypad *keypad);
extern int Ov009_IsButtonTouched(Keypad *keypad, Button *button);
extern int Ov009_RunKeypad(Keypad *keypad);         /* returns 1 to leave the scene */
extern void Ov009_FindTouchedKey(Keypad *keypad);
extern int Ov009_GetKeyCode(Keypad *keypad);
extern int Ov009_CheckPassword(Keypad *keypad);
extern int Ov009_IsCardAvailable(Keypad *keypad, int card);
extern int Ov009_GetCardPrice(Keypad *keypad, int card);
extern void Ov009_PulseColours(Keypad *keypad, u16 *dest, const u16 *colours, int count,
    int unused);

/* The number under which the scripts find the picture of the card. */
#define PATH_CARD 0x29
/* The value that all scripts share; the script of the scene waits for the flag. */
#define SHARED_FLAGS 0
#define SHARED_FLAG_END 1

/* The card that main shows with its text (/Duel2D/page_lr) */
extern void CardText_Init(int background, int foreground);       /* sets it up */
extern void CardText_SetVisible(int active);
extern void CardText_SetCard(int id);
extern int CardText_HasMore(void);                     /* is there more text? */
extern void CardText_TurnPage(void);                    /* turns the page */
extern int CardText_Update(void);                     /* updates */
extern int CardText_Draw(void);                     /* draws */

/* A cell of the animation that runs. */
#define CELL(object, n) ((object)->animation->cell + (n) * CELL_SIZE)

#endif /* GAME_OV009_CORE_H_ */
