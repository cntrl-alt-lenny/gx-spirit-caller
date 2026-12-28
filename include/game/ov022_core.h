/* game/ov022_core.h: overlay 22, the game over screen.
 *
 * Both backgrounds lose their colour, and on the upper screen the letters of the message grow in
 * one after the other, red at first. A white flash, then the scene waits for the B button or for
 * 900 frames. The files are in /Gameover; the table of scenes in main (gSceneTable) calls it
 * "game over". */
#ifndef GAME_OV022_CORE_H_
#define GAME_OV022_CORE_H_

#include "scene2d.h"

/* The letters of the message, from left to right. */
#define MESSAGE_LETTERS 13          /* "FIN DEL JUEGO", the longest */
#define SPACE -1

typedef struct {
    short letters[MESSAGE_LETTERS]; /* cells of game_over01, or SPACE */
    short length;
} Message;

enum { UPPER, LOWER };              /* the screens; the upper one has the main engine */
#define BG_COLOURS 0x100

typedef struct {
    int unk00[2];
    int fadeLength;                 /* 0x008 */
    int timer;                      /* down during a fade, up from 0 between them */
    SpriteList screens[2];          /* 0x010 */
    AnimationControl unusedControl; /* 0x848: set up, but never used */
    void *animationFile;            /* 0x874: loaded, but nothing plays it */
    void *cellFile;
    AnimationBank *animationBank;
    CellBank *cellBank;
    u16 colours[2][BG_COLOURS];     /* 0x884: of the backgrounds, as in the files */
    u16 shownColours[2][BG_COLOURS];    /* 0xc84 */
    void *cells[MESSAGE_LETTERS];     /* 0x1084 */
    int growLengths[MESSAGE_LETTERS];   /* 0x10b8: frames, 0 for a space */
    int arrivals[MESSAGE_LETTERS];  /* 0x10ec: when each letter has its full size */
    u16 letterColours[16];          /* 0x1120 */
    int messageWidth;               /* 0x1140: pixels */
    int unk1144[3];
    u32 coloursChanged : 1;         /* 0x1150: shownColours has to go to the video memory */
    u32 : 31;
} GameOver;                         /* 0x1154 bytes: Ov022_InitGameOver clears it in one call */

/* The variables of the overlay, in order. The compiler reaches some members of gOv022_GameOver
 * through the first variable; the code says gOv022_Allocator.gameOver there. */
typedef struct {
    Allocator allocator;
    int paletteProxy[5];
    int imageProxy[9];
    GameOver gameOver;              /* 0x48 */
} GameOverMemory;

extern GameOverMemory gOv022_Allocator;
extern int gOv022_PaletteProxy[5];
extern int gOv022_ImageProxy[9];
extern GameOver gOv022_GameOver;

extern const u16 gOv022_LetterWidths[30];           /* pixels, by cell */
extern const Message gOv022_Messages[LANGUAGES];

/* A place in the middle of gOv022_GameOver, for the flag at the end. The original code loads this
 * address, 0x1000 from the first variable. */
extern struct {
    char pad000[0x198];
    u32 coloursChanged : 1;
    u32 : 31;
} data_ov022_021acaa0;
extern const struct {               /* the same table as gOv022_Messages, 13 letters further on */
    short length;
    short letters[MESSAGE_LETTERS];
} gOv022_MessageLengths[];

/* The files. */
enum {
    FILE_UPPER_BG, FILE_LOWER_BG, FILE_NONE, FILE_NCGR, FILE_NCLR, FILE_NANR, FILE_NCER, FILES
};
extern char *gOv022_GameOverFilePaths[FILES];            /* their paths */

/* A step of the scene runs once a frame and returns 1 when it is finished. */
typedef int (*Ov022Step)(void);
extern Ov022Step gOv022_GameOverSteps[];

/* The steps, in order. */
extern int Ov022_InitGameOver(void);
extern int Ov022_LoadGameOverGraphics(void);
extern int Ov022_FadeInGameOver(void);
extern int Ov022_AnimateGameOver(void);
extern int Ov022_FadeOutGameOver(void);
extern int Ov022_FinishGameOver(void);

extern void Ov022_VBlank(void);
/* Loads background "file" to a layer. useSlot2: extended palette slot 2 or 3 for BG0 and BG1.
 * If colours is not 0, it gets a copy of the palette. */
extern void Ov022_LoadBackground(int file, int layer, int useSlot2, u16 *colours);
extern void Ov022_SetBackgroundSaturation(int saturation);
extern int Ov022_AddCellSprites(SpriteManager *manager, Sprite **out, const void *cell, int x, int y,
    int affine);

/* Colours. For the last two, countAndChange has the number of colours in the lower half and
 * 0x100 + the change in the upper half. */
extern void Ov022_Rgb555ToHsv(int rgb555, int *hue, int *saturation, int *value);
extern u16 Ov022_HsvToRgb555(int hue, int saturation, int value);
extern void Ov022_AdjustSaturation(u16 *src, u16 *dest, u32 countAndChange);
extern void Ov022_AdjustBrightness(u16 *src, u16 *dest, u32 countAndChange);

#endif /* GAME_OV022_CORE_H_ */
