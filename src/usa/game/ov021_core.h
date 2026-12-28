/* game/ov021_core.h: overlay 21, the credits.
 *
 * On the upper screen the names scroll over pictures. On the touch screen the player can meanwhile
 * play a game of pairs: ten cards face down, two of each of five cards. Both use the
 * script player of main, which runs lists of commands for pictures and 3D cards; the scripts are
 * in main (gStaffRollScript for the roll, gStaffRollPairGameScript for the cards).
 *
 * The pictures are in /credit; the table of scenes in main (gSceneTable) calls it "credits". */
#ifndef GAME_OV021_CORE_H_
#define GAME_OV021_CORE_H_

#include "game/card_files.h"
#include "scene2d.h"
#include "script_player.h"
#include <nitro/gx_load.h>

/* gOv021_Credits.step, the index in gOv021_CreditsSteps; the steps set it themselves. */
enum { STEP_LOAD, STEP_FREE, STEP_START, STEP_FINISH, STEP_RUN, STEP_END };

typedef struct {
    int step;
    int unk4;                       /* cleared after each step, not used */
    int use3d;
} Credits;                          /* 0xc bytes */

/* The values that all scripts share; the script of the roll reads these two. */
enum { SHARED_ROLL_FLAGS, SHARED_ROLL_PICTURE = 2 };
enum {
    ROLL_NO_MORE_LINES = 1,
    ROLL_SHOW_PICTURE = 2,
    ROLL_HIDE_PICTURE = 4,
    ROLL_END = 8
};

/* The roll. A row is one line of text, 16 pixels high; the layer has 16 of them. */
#define ROLL_ROWS 16
#define ROLL_LINES 206
#define ROLL_TEXTS 80
#define ROLL_PICTURES 11
#define ROLL_FONT 12

typedef struct StaffRoll {
    Script *script;
    TextState text;                 /* 0x04 */
    int state;                      /* 0x38 */
    int timer;
    int shown;                      /* 0x40 */
    int lineCount;
    int nextLine;
    int nextRow;
    int scroll;                     /* 0x50: goes down one pixel in two frames */
    int scrollTimer;
    int scrolledPixels;             /* since the last new line */
    int frames;                     /* 0x5c */
    int framesAfterLines;
} StaffRoll;                        /* 0x64 bytes */

/* The game of pairs. */
#define PAIRS 5
#define COLUMNS 5
#define ROWS 2
#define TILES (2 * PAIRS)
#define CARD_LIST_SIZE 1100

typedef struct PairGame {
    Script *script;
    TextState text;                 /* 0x04 */
    int state;                      /* 0x38 */
    int stateDone;
    int timer;                      /* 0x40 */
    int column, row;                /* of the cursor */
    int score;                      /* pairs since the start */
    int delay;                      /* 0x50: before the first choice */
    u32 seed;
    int *cardList;                  /* the cards to pick from */
    int cardListCount;
    int cards[PAIRS];               /* 0x60: the cards of this round */
    int tiles[TILES];               /* 0x74: which of them lies where */
    int faceUp[TILES];              /* 0x9c */
    char paths[1 + PAIRS][0x20];    /* 0xc4: the back and the cards */
    int chosen[2];                  /* 0x184: tiles */
    int chosenCount;
    int pairsFound;                 /* 0x190: in this round */
    int isPair;
    int shown;
} PairGame;                         /* 0x19c bytes */

/* The 3D objects of the pair game's script, and the flags the script reacts to. */
enum {
    PAIR_OBJECT_CURSOR = 2,
    PAIR_OBJECT_MARK,               /* two: the effect on a pair that was found */
    PAIR_OBJECT_TILE = 5,           /* ten: the cards on the table */
    PAIR_OBJECT_PICTURE = 15        /* six: they load the back and the cards of the round */
};
enum {
    OBJECT_ON = 1,
    OBJECT_FACE_UP = 2,
    OBJECT_APPEAR = 4,
    OBJECT_LEAVE = 8,
    OBJECT_MOVE = 0x10,             /* to the new VALUE_X and VALUE_Y */
    OBJECT_TURN = 0x80,             /* to the side that OBJECT_FACE_UP says */
    OBJECT_LOAD = 0x100
};

/* The place of a tile, from the middle of the screen. */
#define TILE_X(column) (((column) - 2) * 72)
#define TILE_Y(row) ((row) == 0 ? 56 : -56)

extern Credits gOv021_Credits;
extern StaffRoll gOv021_StaffRoll;
extern PairGame gOv021_PairGame;
extern CardFiles gOv021_GameText;     /* the loaded texts of the game */
extern char gOv021_FontBuffer[];
extern int gOv021_RollLines[];      /* ROLL_LINES: the text of each line, -1 for an empty one */
extern int gOv021_RollPictures[ROLL_PICTURES];
extern char *gOv021_RollTextsJapanese[ROLL_TEXTS];
extern char *gOv021_RollTextsEnglish[ROLL_TEXTS];
extern const char gOv021_CardPathFormat[];          /* "/card128/%04d.5tx" */
extern const char gOv021_ScoreFormat[];             /* "%s: %d" */

/* A step of the scene. The result only clears Credits.unk4. */
typedef int (*Ov021Step)(void);
extern Ov021Step gOv021_CreditsSteps[];
extern int Ov021_LoadTexts(void);
extern int Ov021_FreeTexts(void);
extern int Ov021_StartCredits(void);
extern int Ov021_FinishCredits(void);
extern int Ov021_RunCredits(void);

extern int Ov021_InitScreens(int use3d);
extern int Ov021_CloseScreens(void);
extern int Ov021_UpdateScripts(void);
extern int Ov021_DrawScripts(void);

extern void Ov021_ConstructStaffRoll(StaffRoll *roll);
extern void Ov021_DestructStaffRoll(StaffRoll *roll);
extern int Ov021_InitStaffRoll(StaffRoll *roll);
extern int Ov021_EndStaffRoll(StaffRoll *roll);
extern int Ov021_UpdateStaffRoll(StaffRoll *roll);  /* returns 1 when it is over */
extern int Ov021_DrawStaffRoll(StaffRoll *roll);
extern int Ov021_OpenStaffRoll(StaffRoll *roll);
extern int Ov021_ScrollStaffRoll(StaffRoll *roll);
extern int Ov021_ShowStaffRoll(StaffRoll *roll, int shown);
extern int Ov021_InitStaffRollLayer(StaffRoll *roll);
extern int Ov021_DrawStaffRollLine(StaffRoll *roll, int row, int line);

extern void Ov021_ConstructPairGame(PairGame *game);
extern void Ov021_DestructPairGame(PairGame *game);
extern int Ov021_InitPairGame(PairGame *game);
extern int Ov021_EndPairGame(PairGame *game);
extern int Ov021_UpdatePairGame(PairGame *game);
extern int Ov021_DrawPairGame(PairGame *game);
extern int Ov021_DealCards(PairGame *game);     /* deals the cards of a round */
extern int Ov021_ChooseCard(PairGame *game);
extern int Ov021_CompareCards(PairGame *game);
extern int Ov021_TurnCard(PairGame *game);
extern int Ov021_PickCards(PairGame *game);
extern int Ov021_ShuffleCards(PairGame *game);
extern int Ov021_GetRandom(PairGame *game);
extern int Ov021_ShowPairGame(PairGame *game, int shown);
extern int Ov021_InitPairGameLayer(PairGame *game);
extern int Ov021_DrawCardName(PairGame *game);
extern int Ov021_DrawScore(PairGame *game);

#endif /* GAME_OV021_CORE_H_ */
