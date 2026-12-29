/* game/ov015_core.h: overlay 15, the mail.
 *
 * The lower screen lists up to 80 messages, the newest first, each with a letter that is open or
 * closed and "NEW" at first. A row that is touched twice, or the A button, opens the message; the
 * button in the corner and B go back. The upper screen is only a picture.
 *
 * The files are in /Mail and /DataRoom. The table of scenes in main (gSceneTable) calls the scene
 * "mail"; it has a second one, "send mail", that does nothing and never ends.
 *
 * The parts for scroll bar, button, cursor, layers and title are also in overlay 10, the tutorial
 * and the duel puzzles, whose titles Ov015_DrawTitle still knows. They run together with
 * overlay 5, which has the list. */
#ifndef GAME_OV015_CORE_H_
#define GAME_OV015_CORE_H_

#include "ov005_core.h"
#include "scene2d.h"

typedef ScrollBarArea Area;         /* left, top, right and bottom, in pixels */
typedef struct {
    short x, y, width, height;
} TileArea;

/* A scroll bar with values from min to max. Its base counts pixels: base.value is how far the
 * thumb is down. */
enum { BAR_CELL_BACK, BAR_CELL_ON = 2, BAR_CELL_THUMB = 4, BAR_CELLS = 6 };  /* plain, touched */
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
extern RangeScrollBar gOv015_ScrollBar;

extern RangeScrollBar *Ov015_ConstructScrollBar(RangeScrollBar *bar);
extern RangeScrollBar *Ov015_DestructScrollBar(RangeScrollBar *bar);
extern void Ov015_ClearGlobalScrollBars(RangeScrollBar *bar);
extern int Ov015_GetScrollValue(RangeScrollBar *bar);
extern void Ov015_SetScrollValue(RangeScrollBar *bar, int value);
extern void Ov015_SetScrollRange(RangeScrollBar *bar, int min, int max);
extern int Ov015_GetScrollMin(RangeScrollBar *bar);
extern int Ov015_GetScrollMax(RangeScrollBar *bar);
extern void Ov015_SetScrollPage(RangeScrollBar *bar, int page);
extern int Ov015_CanScroll(RangeScrollBar *bar);
enum { BAR_PART_BACK, BAR_PART_ON, BAR_PART_TRACK };    /* the track comes last */
extern void Ov015_PlaceScrollBarPart(RangeScrollBar *bar, int part, int x, int y);
extern void Ov015_SetScrollBarCells(RangeScrollBar *bar, CellBank *cellBank, u16 *cells);
/* This one, Ov015_UpdateButton and Ov015_UpdateCursor write their sprites to *out, which moves on,
 * and return how many there are. */
extern int Ov015_UpdateScrollBar(RangeScrollBar *bar, SpriteManager *manager, Sprite **out);
extern int Ov015_AddScrollBarSprite(RangeScrollBar *bar, int area, int cell, Sprite **out,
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
} TouchButton;                      /* 0x24 bytes */
extern void Ov015_ConstructButton(TouchButton *button);
extern void Ov015_DestructButton(TouchButton *button);
extern void Ov015_ClearButton(TouchButton *button);
extern void Ov015_SetButtonCallback(TouchButton *button, void (*callback)(int state), int callWhen);
extern void Ov015_SetButtonKind(TouchButton *button, int kind);
extern void Ov015_SetButtonArea(TouchButton *button, u16 x, u16 y, u16 width, u16 height);
extern void Ov015_SetButtonCells(TouchButton *button, CellBank *cellBank, u16 *cells);
extern int Ov015_UpdateButton(TouchButton *button, SpriteManager *manager, Sprite **out);
extern int Ov015_AddButtonSprite(TouchButton *button, Sprite **out, int *room);
extern int Ov015_IsButtonDown(TouchButton *button);

/* The frame around the chosen row of the list. */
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
} Cursor;                           /* 0x78 bytes */
extern void Ov015_ConstructCursor(Cursor *cursor);
extern void Ov015_DestructCursor(Cursor *cursor);
extern void Ov015_InitCursor(Cursor *cursor, AnimationBank *animationBank, CellBank *cellBank);
extern void Ov015_SetCursorArea(Cursor *cursor, const Area *area);
extern void Ov015_SetCursorRange(Cursor *cursor, int min, int max);
extern int Ov015_UpdateCursor(Cursor *cursor, int time, SpriteManager *manager, Sprite **out);
/* These two return 0 when the cursor is at the end already, so that the list has to move. */
extern int Ov015_MoveCursorUp(Cursor *cursor);
extern int Ov015_MoveCursorDown(Cursor *cursor);
extern void Ov015_SetCursorRow(Cursor *cursor, int row);

/* The layers, as this overlay counts them. */
enum { MAIN_BG0, MAIN_BG1, MAIN_BG2, MAIN_BG3, SUB_BG0, SUB_BG1, SUB_BG2, SUB_BG3 };
extern void *Ov015_GetLayerTiles(int layer);
extern u16 *Ov015_GetLayerMap(int layer);
extern void Ov015_ClearTiles(int layer, int first, int count);
extern void Ov015_ClearMap(int layer);
/* Writes the map for tiles that follow each other. */
extern void Ov015_WriteMap(int layer, const TileArea *area, int tile, int palette);

/* gOv015_BackgroundFiles */
enum {
    BG_FILE_ACADEMY, BG_FILE_TUTORIAL, BG_FILE_PUZZLE, BG_FILE_NORMAL, BG_FILE_MAIL,
    BG_FILE_DETAIL_BAR, BG_FILES
};
extern char *gOv015_BackgroundFiles[BG_FILES];
/* BG0 and BG1 take extended palette slot 2 or 3 with highSlot, else 0 or 1. */
extern void Ov015_LoadBackground(u32 layer, int highSlot, u32 file);

enum { TITLE_TUTORIAL = 1, TITLE_PUZZLE, TITLE_MAIL };
extern int Ov015_DrawTitle(int title, int layer, const TileArea *area, int tile, int palette);

enum { FILE_NCGR, FILE_NCLR, FILE_NANR, FILE_NCER, SPRITE_FILES };
extern char *gOv015_SpriteFiles[SPRITE_FILES];
extern void Ov015_InitSpriteProxies(void);
extern void Ov015_LoadSpriteGraphics(int engine, int pictureOffset, int paletteOffset);
/* Loads both banks; the first two parameters receive the blocks to free. */
extern void Ov015_LoadSpriteBanks(void **animationFile, void **cellFile,
    AnimationBank **animationBank, CellBank **cellBank);

/* The mail itself. */
enum { MAIL_FILE_INDEX, MAIL_FILE_SUBJECT, MAIL_FILE_TEXT, MAIL_FILES };
extern const char *gOv015_MailFiles[MAIL_FILES];    /* '#' stands for the letter of the language */
extern SceneStep gOv015_MailSteps[];

/* The steps, in order. */
extern int Ov015_StartMail(void);
extern int Ov015_LoadMailGraphics(void);
extern int Ov015_FadeMailIn(void);
extern int Ov015_UpdateMail(void);
extern int Ov015_FadeMailOut(void);
extern int Ov015_FinishMail(void);

#endif /* GAME_OV015_CORE_H_ */
