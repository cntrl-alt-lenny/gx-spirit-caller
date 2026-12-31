/* game/ov010_core.h: overlay 10, the tutorial and the duel puzzles.
 *
 * Both are lists on the lower screen that open and close like the folders of a file tree. In the
 * tutorial a row without others below it is a text to read, in the other list a puzzle: its name
 * comes up with the button "OK", which starts the duel in the duel scene of main. The upper
 * screen is a picture; beside a tutorial text about one card, it shows that card and its text.
 *
 * The trees, texts and sprites are in /DataRoom. The table of scenes in main (gSceneTable) calls
 * the two scenes "tutorial" and "duel puzzle". Which rows can be seen comes from main:
 * Tutorial_ListShown goes by the chapter of the story, and for a text about a card by whether the
 * player has that card; Puzzle_ListShown goes by the player's level.
 *
 * The parts for scroll bar, button, cursor, layers and title are also in overlay 15, the mail. The
 * overlay runs together with overlay 5, which has the tree and the list. */
#ifndef GAME_OV010_CORE_H_
#define GAME_OV010_CORE_H_

#include "../game/card_files.h"
#include "ov005_core.h"
#include "scene2d.h"

typedef ScrollBarArea Area;         /* left, top, right and bottom, in pixels */
typedef struct {
    short x, y, width, height;
} TileArea;

/* A scroll bar with values from min to max. Its base counts pixels: base.value is how far the
 * thumb is down. */
typedef struct {
    u16 priority : 2, charBase : 4, mosaic : 1, colours256 : 1, screenBase : 5, highSlot : 1,
        size : 2;
} Ov010BgControl;

enum { BAR_CELL_BACK, BAR_CELL_ON = 2, BAR_CELL_THUMB = 4, BAR_CELLS = 6 };  /* plain, touched */

typedef struct { u16 cells[2]; } Ov010ButtonCells;
typedef struct { u16 cells[BAR_CELLS]; } Ov010BarCells;
typedef struct RangeScrollBar {
    ScrollBar base;
    int max, min;                   /* 0x5c */
    int page;                       /* how much of it is on the screen */
    int value;
    int unk6c;
    u32 moved : 1;                  /* value has to be worked out again */
    u32 disabled : 1;               /* it does not move */
    u32 : 30;
    void *cells[BAR_CELLS];           /* 0x74 */
    int touched[SCROLL_AREAS + 1];  /* the areas, and the thumb where it is now */
} RangeScrollBar;                   /* 0xa4 bytes */
extern RangeScrollBar gOv010_ScrollBar;

extern RangeScrollBar *Ov010_ConstructScrollBar(RangeScrollBar *bar);
extern RangeScrollBar *Ov010_DestructScrollBar(RangeScrollBar *bar);
extern void Ov010_ClearGlobalScrollBars(RangeScrollBar *bar);
extern int Ov010_GetScrollValue(RangeScrollBar *bar);
extern void Ov010_SetScrollValue(RangeScrollBar *bar, int value);
extern void Ov010_SetScrollRange(RangeScrollBar *bar, int min, int max);
extern int Ov010_GetScrollMin(RangeScrollBar *bar);
extern int Ov010_GetScrollMax(RangeScrollBar *bar);
extern void Ov010_SetScrollPage(RangeScrollBar *bar, int page);
extern int Ov010_CanScroll(RangeScrollBar *bar);
enum { BAR_PART_BACK, BAR_PART_ON, BAR_PART_TRACK };    /* the track comes last */
extern void Ov010_PlaceScrollBarPart(RangeScrollBar *bar, int part, int x, int y);
extern void Ov010_SetScrollBarCells(RangeScrollBar *bar, CellBank *cellBank, u16 *cells);
/* This one, Ov010_UpdateButton and Ov010_UpdateCursor write their sprites to *out, which moves on,
 * and return how many there are. */
extern int Ov010_UpdateScrollBar(RangeScrollBar *bar, SpriteManager *manager, Sprite **out);
extern int Ov010_AddScrollBarSprite(RangeScrollBar *bar, int area, int cell, Sprite **out,
    int *room);

/* A button to touch. */
enum { BUTTON_PUSH, BUTTON_SWITCH };
enum { PUSH_UP, PUSH_DOWN, PUSH_LET_GO };                           /* states of the first */
enum { SWITCH_OFF, SWITCH_ON, SWITCH_TURNS_OFF, SWITCH_TURNS_ON };  /* and the second kind */
enum { CALL_NEVER, CALL_ON_RELEASE, CALL_ON_TOUCH };
typedef struct TouchButton {
    void *cells[2];                   /* plain, pressed */
    int kind;
    int state;
    int touched;
    void (*callback)(int state);
    int callWhen;
    short x, y;
    u16 width, height;
#ifdef __cplusplus
    TouchButton();                  /* both are empty */
    ~TouchButton();
#endif
} TouchButton;                      /* 0x24 bytes */
#ifndef __cplusplus
/* The same two by the names that the C++ compiler gives them. */
extern void _ZN11TouchButtonC1Ev(TouchButton *button);
extern void _ZN11TouchButtonD1Ev(TouchButton *button);
#endif
extern void Ov010_ClearButton(TouchButton *button);
extern void Ov010_SetButtonCallback(TouchButton *button, void (*callback)(int state), int callWhen);
extern void Ov010_SetButtonKind(TouchButton *button, int kind);
extern void Ov010_SetButtonArea(TouchButton *button, u16 x, u16 y, u16 width, u16 height);
extern void Ov010_SetButtonCells(TouchButton *button, CellBank *cellBank, u16 *cells);
extern int Ov010_UpdateButton(TouchButton *button, SpriteManager *manager, Sprite **out);
extern int Ov010_AddButtonSprite(TouchButton *button, Sprite **out, int *room);
extern int Ov010_IsButtonDown(TouchButton *button);

/* The blue bar over the chosen row of the list. */
#define CURSOR_FRAMES 5             /* for a move by one row */
enum { CURSOR_STILL = 1, CURSOR_GOES_UP, CURSOR_GOES_DOWN, CURSOR_TOUCHED };
typedef struct Cursor {
    CellAnimation animation;
    Area area;                      /* 0x54: of all rows */
    int row, min, max;
    int state;                      /* 0x68: CURSOR_... */
    short rowHeight;
    int timer;                      /* 0x70 */
    u32 disabled : 1, : 31;         /* it does not follow the touch */
#ifdef __cplusplus
    Cursor();                       /* both are empty */
    ~Cursor();
#endif
} Cursor;                           /* 0x78 bytes */
#ifndef __cplusplus
extern void _ZN6CursorC1Ev(Cursor *cursor);
extern void _ZN6CursorD1Ev(Cursor *cursor);
#endif
extern void Ov010_InitCursor(Cursor *cursor, AnimationBank *animationBank, CellBank *cellBank);
extern void Ov010_SetCursorArea(Cursor *cursor, const Area *area);
extern void Ov010_SetCursorRange(Cursor *cursor, int min, int max);
extern int Ov010_UpdateCursor(Cursor *cursor, int time, SpriteManager *manager, Sprite **out);
/* These two return 0 when the cursor is at the end already, so that the list has to move. */
extern int Ov010_MoveCursorUp(Cursor *cursor);
extern int Ov010_MoveCursorDown(Cursor *cursor);
extern void Ov010_SetCursorRow(Cursor *cursor, int row);

/* The layers, as this overlay counts them. */
enum { MAIN_BG0, MAIN_BG1, MAIN_BG2, MAIN_BG3, SUB_BG0, SUB_BG1, SUB_BG2, SUB_BG3 };
extern void *Ov010_GetLayerTiles(int layer);
extern u16 *Ov010_GetLayerMap(int layer);
extern void Ov010_ClearTiles(int layer, int first, int count);
extern void Ov010_ClearMap(int layer);
/* Writes the map for tiles that follow each other. */
extern void Ov010_WriteMap(int layer, const TileArea *area, int tile, int palette);

/* gOv010_BackgroundFiles */
enum {
    BG_FILE_ACADEMY, BG_FILE_TUTORIAL, BG_FILE_PUZZLE, BG_FILE_NORMAL, BG_FILE_MAIL,
    BG_FILE_DETAIL_BAR, BG_FILES
};
extern char *gOv010_BackgroundFiles[BG_FILES];
/* BG0 and BG1 take extended palette slot 2 or 3 with highSlot, else 0 or 1. */
extern void Ov010_LoadBackground(u32 layer, int highSlot, u32 file);

enum { TITLE_TUTORIAL = 1, TITLE_PUZZLE, TITLE_MAIL };
extern int Ov010_DrawTitle(int title, int layer, const TileArea *area, int tile, int palette);

/* The sprites of /DataRoom/parts. */
enum { FILE_NCGR, FILE_NCLR, FILE_NANR, FILE_NCER, SPRITE_FILES };
extern char *gOv010_SpriteFiles[SPRITE_FILES];
extern void Ov010_InitSpriteProxies(void);
extern void Ov010_LoadSpriteGraphics(int engine, int pictureOffset, int paletteOffset);
/* Loads both banks; the first two parameters receive the blocks to free. */
extern void Ov010_LoadSpriteBanks(void **animationFile, void **cellFile,
    AnimationBank **animationBank, CellBank **cellBank);
extern void Ov010_FreeSpriteBanks(void **animationFile, void **cellFile,
    AnimationBank **animationBank, CellBank **cellBank);

/* Cells of the sprites. The parts to touch have a second cell for that. */
enum {
    CELL_RETURN, CELL_RETURN_TOUCHED,
    CELL_BAR_BACK, CELL_BAR_BACK_TOUCHED, CELL_BAR_ON, CELL_BAR_ON_TOUCHED, CELL_BAR_THUMB,
    CELL_BAR_THUMB_TOUCHED,
    CELL_START, CELL_START_TOUCHED = 14,        /* a blue and a green bar for the text "OK" */
    CELL_BRANCH_OPEN, CELL_BRANCH_CLOSED, CELL_SOLVED, CELL_UNSOLVED,
    CELL_CARD_PAGE = 51, CELL_CARD_PAGE_TOUCHED
};
/* Animations: "NEW" in each language. */
enum { ANIMATION_NEW = 1, ANIMATION_NEW_GERMAN, ANIMATION_NEW_FRENCH, ANIMATION_NEW_ITALIAN,
    ANIMATION_NEW_SPANISH };
#define ICONS_PER_ROW 2

/* The scene: what the tutorial and the puzzles share. */
enum { MODE_TUTORIAL = 1, MODE_PUZZLES, MODE_3 };       /* nothing sets the last one */
#include "../game/card_text.h"
typedef struct {
    int mode;
    SpriteManager sprites;          /* of the upper screen */
    CardFiles gameText;               /* 0x20: the first word is the language */
    CardTextState *cardPage;             /* only written here */
    int cardWeight;                 /* 0x60: how much of the card can be seen, 0 to 16 */
    int fade, fadeLength;           /* of the whole scene, from or to black */
    SceneStep next;                 /* the scene that follows; 0: back to the one before */
} Scene;                            /* 0x70 bytes */
extern Scene gOv010_Scene;
extern Sprite gOv010_CardSprites[128];
extern SceneStep gOv010_TutorialSteps[], gOv010_PuzzleSteps[];

extern int Ov010_StartScene(int mode);
extern int Ov010_RunSteps(SceneStep *steps);
/* The steps, in order. */
extern int Ov010_StartTutorial(void);
extern int Ov010_StartPuzzles(void);
extern int Ov010_LoadGraphics(void);
extern int Ov010_FadeIn(void);
extern int Ov010_UpdateScene(void);
extern int Ov010_FadeOut(void);
extern int Ov010_FinishScene(void);

/* The card on the upper screen: its picture, and main's page with its text. */
extern int Ov010_ShowCard(int card);
extern void Ov010_UnpackCardPicture(int dest, void *file);
extern int Ov010_AddCardSprites(Sprite **out, int tile, int weight);

/* The list of both, in pixels, and a window of the lower screen as large as it. */
#define LIST_LEFT 12
#define LIST_TOP 36
#define LIST_BOTTOM 187
#define LIST_HEIGHT (LIST_BOTTOM - LIST_TOP)
#define BAR_X 228
#define SCREEN_FADE FRAMES(20)
#define PAGE_FADE FRAMES(16)
#define ROW_TIME FRAMES(8)          /* to scroll by one row */
#define SOUND_BRANCH 0x56           /* a branch opens or closes */

/* The tutorial. Each function of this part belongs to the step of the scene with that name. */
extern int Ov010_InitTutorial(void);
extern int Ov010_LoadTutorialGraphics(void);
extern int Ov010_FadeTutorialIn(void);
extern int Ov010_UpdateTutorial(void);
extern int Ov010_FadeTutorialOut(void);
extern int Ov010_FinishTutorial(void);
enum { TUTORIAL_FILE_INDEX, TUTORIAL_FILE_NAME, TUTORIAL_FILE_TEXT, TUTORIAL_FILES };
extern char *gOv010_TutorialFiles[TUTORIAL_FILES];  /* '#' stands for the letter of the language */
extern char gOv010_LanguageMark[];                  /* "#" */
extern const signed char gOv010_LanguageLetters[];        /* "JEGFIS" */

/* The puzzles, in the same way. */
extern int Ov010_InitPuzzles(void);
extern int Ov010_LoadPuzzleGraphics(void);
extern int Ov010_FadePuzzlesIn(void);
extern int Ov010_UpdatePuzzles(void);
extern int Ov010_FadePuzzlesOut(void);
extern int Ov010_FinishPuzzles(void);

/* Main */
extern int GXx_GetMasterBrightness_(volatile u16 *value);
/* CardText_SetVisible  shows or hides the card page */
/* CardText_HasMore  is there more text? */
/* CardText_TurnPage  turns the page */
/* CardText_Update  updates */
/* CardText_Draw  draws */

#endif /* GAME_OV010_CORE_H_ */
