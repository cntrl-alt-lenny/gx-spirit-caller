/* game/ov003_core.h: overlay 3, a game of rock, paper, scissors ("Janken") before a duel.
 *
 * Duel_RunScene in main starts it when it is not decided who begins. The player is on the lower
 * screen and the opponent on the upper one: name, deck, title or strength, and the figure. Then
 * both choose one of three coins, and the winner says who goes first. In a duel over wireless or
 * Wi-Fi the two consoles send each other their choices, and over Wi-Fi a clock runs.
 *
 * The files are in /Janken ("ue" upper, "sita" lower, "kati" win, "senkou" the first turn),
 * /MyRoom/PDA, /CharaMake and /Bustup. */
#ifndef GAME_OV003_CORE_H_
#define GAME_OV003_CORE_H_

#include "game/card_files.h"
#include "scene2d.h"
#include <nitro/os_time.h>

/* The sides: the player and the opponent. In the tables of main they have the numbers
 * side ^ gSharedState.player, as both consoles must have the same order there. */
enum { SIDE_PLAYER, SIDE_OPPONENT, SIDES };
#define SIDE_INDEX(side) (gSharedState.player ^ (side))
#define SIDE_ENGINE(side) ((side) != SIDE_PLAYER ? ENGINE_MAIN : ENGINE_SUB)
extern int gSharedState_DuelistIds[SIDES];            /* the duelist; 0 for a human player */
extern int gDuelPlayerControls[SIDES];            /* CONTROL_... */
extern int gSharedState_DuelWinsInMatch[SIDES];            /* duels won in this match */
extern s8 gSharedState_NameLanguages[SIDES];             /* the language of the next */
extern char gSharedState_PlayerNames[SIDES][26];       /* names */
extern s8 gSharedState_DeckLanguages[SIDES];
extern char gSharedState_DeckNames[SIDES][26];       /* decks */
enum { CONTROL_PLAYER, CONTROL_COMPUTER, CONTROL_REMOTE };

/* Duelists with something special, named as in ov019_core.h. */
enum {
    DUELIST_JADEN = 1,
    DUELIST_DON_ZALOOG = 55,
    DUELIST_CHAZZ_2 = 75,
    DUELIST_WINGED_KURIBOH = 92,    /* Jaden's spirit */
    DUELIST_OJAMA_YELLOW = 93       /* Chazz's */
};

/* JankenData.playerHand and so on. */
enum { HAND_ROCK, HAND_SCISSORS, HAND_PAPER, HANDS };
/* JankenData.order, and the rows of the choice. */
enum { ORDER_FIRST, ORDER_SECOND, ORDERS };
/* gSharedState.firstPlayer before this scene; after it 0 or 1. */
enum { FIRST_PLAYER_WINNER = 2, FIRST_PLAYER_PLAYER_SAYS, FIRST_PLAYER_OPPONENT_SAYS };

/* The number of the step, and the variables that follow it. */
typedef struct {
    SceneState scene;
    CardFiles gameText;
    int playerHand;                 /* 0x44 */
    int opponentHand;
    int order;                      /* 0x4c: of the player */
    int result;                     /* 1: the player won, 0: draw, -1: the opponent won */
    int handReceived;               /* 0x54: from the other console, and the next two */
    int orderReceived;
    int opponentDone;
} JankenData;
extern JankenData gOv003_SceneState;
extern CardFiles gOv003_GameText;              /* gOv003_SceneState.gameText, by its own address */
extern SceneStep gOv003_JankenSteps[];

/* Janken.state and Janken.step. */
enum { JANKEN_WIPE_IN, JANKEN_PLAY, JANKEN_WIPE_OUT };
enum {
    STEP_SLIDE_IN,                  /* the figures and the texts */
    STEP_START,
    STEP_COINS_IN,
    STEP_CHOOSE_HAND,
    STEP_HAND_CHOSEN,
    STEP_COIN_TO_EDGE,              /* the player's goes up, close to the opponent's */
    STEP_TURN_COIN,                 /* the opponent's hand becomes visible */
    STEP_RESULT,                    /* the winner's coin shines, the loser's leaves */
    STEP_DRAW,                      /* the coins go back */
    STEP_COIN_OUT,
    STEP_ORDER_IN,
    STEP_CHOOSE_ORDER,
    STEP_ORDER_CHOSEN,              /* the other row goes, and appears for the other side */
    STEP_WAIT,                      /* for the other console */
    STEP_FLASH,
    STEP_END
};

/* Sprite sets. Their files are parts of SpriteSet_Load. */
typedef struct {
    AnimationBank *animationBank;
    CellBank *cellBank;
    CellAnimation *sprites[1];
    void *files[2];
} ShineSprites;                     /* Coin_Kati */
typedef struct {
    AnimationBank *animationBank;
    CellBank *cellBank;
    CellAnimation *sprites[3];
    void *files[2];
} ClockSprites;                     /* Time_Obj: the clock, its digits, and red ones */
typedef struct {
    AnimationBank *animationBank;
    CellBank *cellBank;
    CellAnimation *sprites[4];
    void *files[2];
} ChoiceSprites;                    /* Coin_Cursor, SenkouBar_Obj, SenkouBar_Cursol */
typedef struct {
    AnimationBank *animationBank;
    CellBank *cellBank;
    CellAnimation *sprites[10];
    void *files[2];
} CoinSprites;                      /* Coin_Obj */

/* The animations of these sets. */
enum { COIN_BACK, COIN_HAND, COIN_TURN_TO_HAND = 4, COIN_TURN_BACK = 7 };   /* + HAND_... */
enum {
    COIN_CURSOR_RED, COIN_CURSOR_RED_CHOSEN, COIN_CURSOR_BLUE, COIN_CURSOR_BLUE_CHOSEN
};
/* Two bars for each side: + 1 for the chosen one, and the cursor for that pulses faster. */
enum { ORDER_BAR_BLUE, ORDER_BAR_RED = 2 };
enum { CLOCK_FACE, CLOCK_DIGITS, CLOCK_RED_DIGITS };

/* The pictures and colours of these sets in the memory for sprites. */
enum {
    CLOCK_PICTURE = 0xc00, CLOCK_COLOURS = 0,
    CURSOR_PICTURE = 0x2000, CURSOR_COLOURS = 0x40,
    SHINE_PICTURE = 0x2800, SHINE_COLOURS = 0x80,
    COIN_PICTURE = 0x3400, COIN_COLOURS = 0xa0,
    ORDER_BAR_PICTURE = 0x4c00, ORDER_BAR_COLOURS = 0xc0,
    ORDER_CURSOR_PICTURE = 0x5600, ORDER_CURSOR_COLOURS = 0x100
};
/* "FIRST TO GO" and "SECOND TO GO" are sprites as well, of 32 x 16 pixels. */
#define ORDER_TEXT_COLUMNS 16
#define ORDER_TEXT_SPRITES 4
#define ORDER_TEXT_TILE(order) (32 + (order) * 32)

/* A figure. Another duelist only has the first part, and sometimes a spirit. */
enum { PART_HAIR, PART_FACE, PART_CLOTHES, PART_DISK, PART_SPIRIT, PARTS };
typedef struct {
    AnimationBank *animationBanks[PARTS];
    CellBank *cellBanks[PARTS];
    CellAnimation *sprites[PARTS][18];
    void *files[PARTS][2];
} JankenFigure;                     /* 0x1b8 bytes */

typedef struct {
    ShineSprites shine;
    ChoiceSprites cursor;
    CoinSprites coin;
} CoinSet;                          /* 0x6c bytes */
typedef struct {
    ChoiceSprites bar, cursor;
} OrderSet;

typedef struct Janken {
    int state;
    int step;
    int phase;                      /* of the step */
    int timer;
    int hand;                       /* 0x10: under the cursor of the player ... */
    int opponentHand;               /* ... and of the opponent */
    int figureX;
    ClockSprites clock;             /* 0x1c */
    OrderSet orders[SIDES];         /* 0x38 */
    CoinSet coins[SIDES];           /* 0xb8 */
    JankenFigure figures[SIDES];    /* 0x190 */
    char pad500[0x14];              /* the end of the section */
} Janken;
extern Janken gOv003_Janken;

/* Places. */
#define COIN_X(hand) ((hand) * 56 + 112)
#define COIN_Y 164
#define COIN_MIDDLE_X 168
#define COIN_EDGE_Y 32
#define ORDER_ROW_HEIGHT 24
#define ORDER_ROW_Y(order) ((order) * ORDER_ROW_HEIGHT + 144)
#define ORDER_BAR_X 112
#define ORDER_CHOSEN_X 96

/* Areas on the touch screen: the three coins, then the two rows of the order. */
typedef struct JankenButton {
    u16 x, y;
    u8 width, height;
} JankenButton;
typedef struct {
    JankenButton list[HANDS + ORDERS];
    u8 pad1e[2];
} JankenButtons;
extern JankenButtons gOv003_Buttons;

/* The steps, in order. */
extern int Ov003_InitJanken(void);
extern int Ov003_UpdateJanken(void);
extern int Ov003_FinishJanken(void);

extern void Ov003_ConstructJanken(Janken *janken);
extern void Ov003_DestructJanken(Janken *janken);
extern int Ov003_LoadGraphics(Janken *janken);
extern int Ov003_FreeSprites(Janken *janken);
extern int Ov003_RunJanken(Janken *janken);         /* 1 when the scene is over */
extern int Ov003_AddSprites(Janken *janken);

/* The states and what the steps need. They return 1 when they are finished. */
extern int Ov003_WipeIn(Janken *janken);
extern int Ov003_PlayJanken(Janken *janken);
extern int Ov003_WipeOut(Janken *janken);
extern int Ov003_ChooseHand(Janken *janken);
extern int Ov003_ChooseOrder(Janken *janken);
extern int Ov003_IsTouchInRect(Janken *janken, JankenButton *button);
extern int Ov003_IsReleaseInRect(Janken *janken, JankenButton *button);

/* Texts. The first three also choose the letters for the language of the text. */
extern char *Ov003_GetPlayerName(Janken *janken, int side);
extern char *Ov003_GetDeckName(Janken *janken, int side);
extern char *Ov003_GetPlayerTitle(Janken *janken, int side);
extern void Ov003_WriteMap(Janken *janken, u16 *map, int tile, int width, int height,
    int palette);

/* Sprites */
extern void Ov003_WriteSpritePaths(SpriteFiles *files, char *path);
extern int Ov003_HasSpirit(Janken *janken, int duelist);
extern void Ov003_LoadFigure(Janken *janken, int side);
extern void Ov003_LoadFigurePart(Janken *janken, int side, int part, SpriteFiles *files);
extern void Ov003_AddFigure(Janken *janken, int side);
extern void Ov003_AddFigurePart(Janken *janken, int side, int part, int animation, int cell,
    int order, int priority);
extern void Ov003_AddCoins(Janken *janken);
extern void Ov003_AddOrderBars(Janken *janken);
extern void Ov003_AddOrderText(Janken *janken, int side, int order, int palette, int x);
extern void Ov003_AddClock(Janken *janken);
/* A frame of -1 plays the animation. */
extern void Ov003_AddSprite(Janken *janken, int engine, CellAnimation *sprite, int frame, int x,
    int y, int order, int priority, int pictureOffset, int paletteOffset);

/* The other console. */
enum { LINK_NONE, LINK_WIRELESS, LINK_WIFI };
enum { MESSAGE_HAND, MESSAGE_ORDER_CURSOR, MESSAGE_ORDER, MESSAGE_DONE };
#define MESSAGE_CHANNEL 4
extern int Ov003_ReceiveMessage(void);              /* 0 when the connection is lost */
extern int Ov003_SendOrder(Janken *janken, int order, int isFinal);
extern int Link_GetKind(void);                     /* LINK_... */
extern int Link_GetSignalStrength(void);                     /* the strength of the signal */
extern int Link_IsConnected(void);                     /* is it still connected? */
extern int Link_IsHost(void);                     /* is this console the first one? */
extern int Link_Send(int channel, void *data, int size);     /* sends */
extern int Link_Receive(int channel, void *out);               /* receives */

/* Random numbers: where they start, and the next one. */
extern void Runtime_SetRandomSeed(u32 seed);
extern int rand(void);

extern void G2d_RestartCellAnimation(CellAnimation *sprite);   /* starts its animation again */
extern int CellAnimation_IsPlaying(CellAnimation *sprite);    /* does it still play? */
extern int Duelist_IsSpirit(int id);              /* is it a spirit? */
extern int Duelist_GetStars(int duelist);              /* the number of stars, from 1 */
extern int Deck_LevelToStars(int level);             /* the same for a strength */
extern int Deck_FindByName(char *name);               /* the number of a deck */
extern u32 Deck_GetLevel(int index);                 /* its strength */

/* Texts of the game. */
enum {
    TEXT_FIRST_TO_GO = 0xcd,
    TEXT_SECOND_TO_GO = 0xce,
    TEXT_NAME = 0x6cc,
    TEXT_DECK = 0x6cd,
    TEXT_TITLE = 0x6ce,
    TEXT_STRENGTH = 0x6d0
};

/* Sound effects, as in scene2d.h. */
enum { SOUND_COIN = 0x37, SOUND_TIME_HURRY = 0x8e, SOUND_ZONE2 = 0x90 };

/* Texts and formats. */
typedef struct {
    char *texts[6];                 /* 0 to 5 black stars, white ones up to five */
} StrengthTexts;
extern const StrengthTexts gOv003_StrengthTexts;
typedef struct {
    int y[8];
} FloatOffsets;
extern const FloatOffsets gOv003_FloatOffsets;      /* pixels: a spirit goes up and down */
extern char gOv003_NcerFormat[], gOv003_NanrFormat[], gOv003_NcgrFormat[], gOv003_NclrFormat[];
extern char gOv003_HairNcerFormat[], gOv003_HairNanrFormat[], gOv003_HairNcgrFormat[],
    gOv003_HairNclrFormat[];
extern char gOv003_FaceNcerFormat[], gOv003_FaceNanrFormat[], gOv003_FaceNcgrFormat[],
    gOv003_FaceNclrFormat[];
extern char gOv003_WearNcerFormat[], gOv003_WearNanrFormat[], gOv003_WearNcgrFormat[],
    gOv003_WearNclrFormat[];
extern char gOv003_DiskNcerFormat[], gOv003_DiskNanrFormat[], gOv003_DiskNcgrFormat[],
    gOv003_DiskNclrFormat[];
extern char gOv003_BustupNcerFormat[], gOv003_BustupNanrFormat[], gOv003_BustupNcgrFormat[],
    gOv003_BustupNclrFormat[];
/* The same with "_j" and "_e" at the end: Don Zaloog has a Japanese picture and another one. */
extern char gOv003_BustupJNcerFormat[], gOv003_BustupJNanrFormat[], gOv003_BustupJNcgrFormat[],
    gOv003_BustupJNclrFormat[];
extern char gOv003_BustupENcerFormat[], gOv003_BustupENanrFormat[], gOv003_BustupENcgrFormat[],
    gOv003_BustupENclrFormat[];

/* Paths. */
extern char gOv003_PathJankenUeBg[], gOv003_PathJankenSitaBg[];
extern char gOv003_PathNameBar[], gOv003_PathNameBarBlue[];
extern char gOv003_PathTuyosaBar[];                 /* "tuyosa": strength */
extern char gOv003_PathChrfade[];                   /* the blinds that open and close the scene */
extern char gOv003_PathCoinObj[], gOv003_PathCoinCursor[], gOv003_PathCoinKati[];
extern char gOv003_PathSenkouBar[], gOv003_PathSenkouBarCursor[], gOv003_PathTimeObj[];
extern char gOv003_PathWfIcons[], gOv003_PathWlIcons[];     /* Wi-Fi and wireless */
extern char gOv003_PathKatiBosi[];                  /* the star of a duel won */

#endif /* GAME_OV003_CORE_H_ */
