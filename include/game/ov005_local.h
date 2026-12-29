/* game/ov005_local.h: what only the files of overlay 5 share. */
#ifndef GAME_OV005_LOCAL_H_
#define GAME_OV005_LOCAL_H_

#include "game/runtime_length.h"
#include "game/link_packets.h"
#include "ov005_core.h"
#include "scene2d.h"

/* The list. */
extern void Ov005_ClearTreeListPage(TreeList *list, int page);
extern void Ov005_ClearLines(TreeList *list, int page, int y, int count);
extern void Ov005_ClearLinesWrapped(TreeList *list, int page, int y, int count);
extern void Ov005_ForgetDrawnRows(TreeList *list, int y, int except, int height);
extern char gOv005_JapaneseEllipsis[], gOv005_Ellipsis[];

/* The keyboard. The upper screen is only a picture with the question. */
typedef struct {
    int step;                       /* in gOv005_KeyboardSteps */
    int unk4;                       /* 0 at the start of each step */
    char *fontMemory;
    int fontMemorySize;
    int isTextEntered;
} KeyboardState;
extern KeyboardState gOv005_KeyboardState;
extern SceneStep gOv005_KeyboardSteps[];

/* A key is a letter; there are ten in a row, and six rows are on the screen. */
#define KEY_COLUMNS 10
#define KEY_ROWS 6
#define KEYS_X 16
#define KEYS_Y 26
#define KEY_WIDTH 21
#define KEY_HEIGHT 19

/* The keyboard has three pages, one for each tab. With the Japanese one, the first page has the
 * kana, each column of five a row of the kana table; such a key opens the page of its kanji. */
enum { PAGE_KANA, PAGE_LATIN, PAGE_SYMBOLS, PAGE_KANJI };       /* Japanese */
enum { PAGE_LETTERS, PAGE_ACCENTS };        /* the other languages; PAGE_SYMBOLS is the same */
#define PAGES 3
#define KANA_KEYS 50                /* the first five rows of PAGE_KANA */
#define KANJI_PAGE_KEYS 0x1a0

enum { SOUND_TAB = 0x56 };         /* another page */
enum { KEYBOARD_COMES, KEYBOARD_RUNS, KEYBOARD_GOES };
enum { INPUT_KEYS, INPUT_DIALOG, INPUT_DIALOG_CLOSES };
enum { BUTTON_LEFT, BUTTON_RIGHT, BUTTON_DELETE, BUTTON_OK, BUTTONS };

#define TEXT_SIZE 0x20
typedef struct Keyboard {
    int phase;                      /* KEYBOARD_... */
    int input;                      /* INPUT_... */
    u32 kind;                       /* KeyboardKind */
    int timer;
    int column, row;                /* 0x10: the key under the cursor; row 0 is the top one */
    int isOnButtons;                /* the cursor is on a button and not on a key */
    int button;                     /* BUTTON_... */
    int rows;                       /* 0x20: of the page */
    int scroll;                     /* the first row on the screen */
    u16 cursor;                     /* the letter of the text that the next key replaces */
    u16 pad2a;
    int thumbY;                     /* of the scroll bar */
    AnimationBank *animationBank;   /* 0x30 */
    CellBank *cellBank;
    CellAnimation *sprite;
    void *files[2];                 /* 0x3c: the ncer and the nanr */
    char *source;                   /* 0x44: the text of the caller */
    char text[TEXT_SIZE];           /* 0x48: two bytes for each letter in Japanese */
    u8 widths[TEXT_SIZE];           /* 0x68: pixels; not in Japanese */
    int isDone;                     /* 0x88: the caller gets the text */
    char kanjiPage[KANJI_PAGE_KEYS * 2];    /* 0x8c */
    int page;                       /* 0x3cc: PAGE_... */
    u16 kanaKey;                    /* that opened PAGE_KANJI: column * 5 + row */
    u16 pad3d2;
} Keyboard;                         /* 0x3d4 bytes */
extern Keyboard gOv005_Keyboard;

/* The longest text: in letters, and double in bytes. The code needs both forms. */
#define NAME_KINDS \
    (1 << KEYBOARD_NAME | 1 << KEYBOARD_FIRST_NAME | 1 << KEYBOARD_CONFIRMED_NAME)
#define IS_NAME(kind) ((kind) <= KEYBOARD_CONFIRMED_NAME && ((1U << (kind)) & NAME_KINDS))
#define MAX_LETTERS(keyboard) (IS_NAME((keyboard)->kind) ? 10 : 12)
static inline int getMaxLetters(Keyboard *keyboard) {
    int isName = 0;

    if (IS_NAME(keyboard->kind)) {
        isName = 1;
    }
    return isName ? 10 : 12;
}
#define LETTER_WIDTH 12             /* pixels, in Japanese; the most for the others */
#define SPACE_WIDTH 6

/* A Japanese letter: two bytes, the high one first. */
#define LETTER_AT(string) ((((const u8 *)(string))[0] << 8) + ((const u8 *)(string))[1])

/* Where a button is, and how its sprite is sorted: the same type as in pda_screen.h. */
typedef struct {
    u16 x, y;
    u8 width, height;
    u16 priority, order;
} Button;                           /* 10 bytes */

/* The two users read different parts of this 20-byte definition. */
typedef struct { u16 colours[4]; } KeyboardColours;
typedef struct {
    KeyboardColours cursor;
    Button key;                     /* key area, without its position */
    u16 pad12;
} KeyboardKeyStyle;

/* Places in gOv005_KeyboardButtons. */
enum {
    BUTTON_TABS,                    /* the pages */
    BUTTON_SCROLL = 3,              /* up and down */
    BUTTON_RETURN = 5,
    BUTTON_ACTIONS                  /* BUTTON_LEFT and so on */
};
extern Button gOv005_KeyboardButtons[];     /* one table of ten; the next label is only ours */
extern Button gOv005_KeyboardCommandButtons[];        /* the same table from BUTTON_RETURN on */
extern Button gOv005_KanjiPageEdge, gOv005_KanjiPageBack;       /* both leave PAGE_KANJI */

extern int Ov005_OpenKeyboard(Keyboard *keyboard);
extern int Ov005_CloseKeyboard(Keyboard *keyboard);     /* 1: the caller has the new text */
extern int Ov005_RunKeyboard(Keyboard *keyboard);
extern int Ov005_AddKeyboardSprites(Keyboard *keyboard);
extern int Ov005_LoadKeyboardGraphics(Keyboard *keyboard);
extern int Ov005_ReadKeyboardInput(Keyboard *keyboard);
extern int Ov005_IsTouchInRect(Keyboard *keyboard, Button *button);
extern int Ov005_IsReleaseInRect(Keyboard *keyboard, Button *button);
extern void Ov005_DrawKeyboardText(Keyboard *keyboard);
extern void Ov005_EraseLetter(Keyboard *keyboard);
extern int Ov005_TrimText(Keyboard *keyboard);          /* 0: only spaces */
extern int Ov005_GetWidthBefore(Keyboard *keyboard, int count);
extern int Ov005_MakeKanjiPage(Keyboard *keyboard, int kanaKey);
extern const char *Ov005_GetPageLetters(Keyboard *keyboard, u32 page);
extern int Ov005_DrawKeys(Keyboard *keyboard, u32 page);
extern int Ov005_SetUpKeyScrollBar(Keyboard *keyboard);
extern int Ov005_IsTextAllowed(Keyboard *keyboard, const char *text);
extern int Ov005_PressButton(Keyboard *keyboard, u32 button);   /* 1: the keyboard is finished */
extern int Ov005_PressKey(Keyboard *keyboard, int key);
extern int Ov005_PulseColours(Keyboard *keyboard, u16 *dest, const u16 *colours, int count,
    int unused);

extern const ScrollBarAreas gOv005_KeyScrollBarAreas;

extern const char gOv005_JapaneseLetters[][2];
extern char *gOv005_KanaOfKeys[KANA_KEYS];
extern const char gOv005_KanjiRanges[];
extern char gOv005_LetterSpace[], gOv005_LetterDollar[], gOv005_LetterAt[], gOv005_LetterZero[],
    gOv005_LetterZ[];

/* A window that comes down over the keyboard: the text is on BG0, the frame on BG1. */
enum { DIALOG_NO_BUTTON, DIALOG_OK, DIALOG_YES_NO };
#define DIALOG_BUTTONS 15           /* of flags */
#define DIALOG_SECOND_LOOK 16       /* the other pair of pictures */
enum { DIALOG_COMING, DIALOG_OPEN, DIALOG_GOING };
enum { CHOICE_YES, CHOICE_NO };
#define DIALOG_STEPS 8
#define SCREEN_HEIGHT 192
typedef struct {
    int state;
    int isTouched;                  /* a button is under the touched point */
    int choice;                     /* CHOICE_..., with DIALOG_YES_NO */
    int height;
    int buttonY;
    int step;
    int flags;
    int unk1c;
} Dialog;                           /* 0x20 bytes */
extern Dialog gOv005_Dialog;
extern int Ov005_OpenDialog(Dialog *dialog, int flags, char *text);
extern int Ov005_CloseDialog(Dialog *dialog);
extern int Ov005_UpdateDialog(Dialog *dialog);          /* 1 when the window is gone */
extern int Ov005_AddDialogSprites(Dialog *dialog);
/* The places of the buttons. */
#define DIALOG_BUTTON_HEIGHT 18
#define IS_ON_OK(x, y, top) \
    ((x) >= 104 && (y) >= (top) && (x) < 152 && (y) < (top) + DIALOG_BUTTON_HEIGHT)
#define IS_ON_YES(x, y, top) \
    ((x) >= 48 && (y) >= (top) && (x) < 96 && (y) < (top) + DIALOG_BUTTON_HEIGHT)
#define IS_ON_NO(x, y, top) \
    ((x) >= 160 && (y) >= (top) && (x) < 208 && (y) < (top) + DIALOG_BUTTON_HEIGHT)

/* Texts of the game. */
enum {
    TEXT_YES = 0x1d, TEXT_NO, TEXT_OK,
    TEXT_ENTER_NAME = 0xf2,
    TEXT_ENTER_DECK_NAME = 0xf4,
    TEXT_KEYS = 0xf7,               /* the letters, letters with accents, and symbols */
    TEXT_NAME_NOT_ALLOWED = 0xfa,
    TEXT_ENTER_RECIPE_NAME = 0xfc,
    TEXT_KEY_OK = 0xfd,
    TEXT_KEY_DELETE = 0xfe,
    TEXT_IS_THIS_OK = 0x6a8
};
/* Runtime_GetStringLength  length in bytes */
extern int Link_GetKind(void);             /* which kind of link: 0 none, 1 wireless, 2 Wi-Fi */
/* Link_GetSignalStrength  the strength of the signal */

extern const SpriteFiles gOv005_ButtonFiles;

#endif /* GAME_OV005_LOCAL_H_ */
