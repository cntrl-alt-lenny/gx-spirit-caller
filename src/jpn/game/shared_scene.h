#ifndef GAME_SHARED_SCENE_H_
#define GAME_SHARED_SCENE_H_

#include "../game/keys.h"
#include "../game/deck_cards.h"

/* A step of a scene runs once a frame and returns 1 when it is finished. */
typedef int (*SceneStep)(void);

/* The state that all scenes share; Main_Init clears it in one call. */
typedef struct {
    SceneStep scene;
    void (*vblank)(void);
    void (*wirelessCallback)(void);
    void (*soundCallback)(void);
    int (*poll)(void);
    u32 interruptFlags;
    int resetEnabled;
    int finishLoads;                /* drain the queues before the next frame */
    int vramMovesPending;           /* textures or palettes */
    int creditsByPassword;          /* the password scene started the credits, they return to it */
    int searchPlace;                /* 0x28: where Array_FindSorted stopped, or what it found */
    int vblanks;                   /* 0x2c: since the main loop last woke */
    int extraFrames;                /* 0x30: to catch up after a slow frame */
    int version;                    /* of the game; 0 is the Japanese one */
    int frame;                      /* 0x38: counts all the time */
    int result;                     /* of a scene: what the next one has to know */
    int choice;                     /* 0x40: more of the same */
    int unk044;                     /* saved with result and choice by Scene_Push */
    int goalDuelist;                /* 0x48: the map takes the player there */
    char pad04c[0xab4];
    Keys keys;                      /* 0xb00 */
    char padb60[4];
    int mode;                       /* 0xb64: index in the scene table */
    int unkb68;
    int step;                       /* 0xb6c: of the scene that runs */
    union { int part; u32 menuRow; };      /* part of a step, or the duel selection row */
    union { int unkb74, menuDrawn; };
    union { int unkb78; u32 menuDigit; };
    int music, lastMusic;           /* 0xb7c */
    u32 fieldBackground;           /* Ov002_LoadDuelField takes this modulo 49 */
    union { int duelType; u32 menuDuelType; };                   /* 0xb88: 0 a single duel, 1 a match */
    union { int puzzle; u32 menuPuzzle; };                     /* 0xb8c: the duel puzzle that was started last */
    u32 gameNumber;                 /* 0xb90: in a match, from 0 */
    int gamesWon[2];                /* 0xb94: in a match, by place in tables of two */
    int duelResult;                 /* 0xb9c: 0 before a duel ends; with 1 a puzzle is solved */
    int duelStep;                   /* 0xba0: of main's duel scene, Duel_RunScene */
    int opponentLevel;              /* 0xba4 */
    u32 opponentLooks;              /* 0xba8: LOOKS_... */
    int opponentFriend;             /* 0xbac: the record of a Wi-Fi friend, or -1 */
    int timedDuel;                  /* 0xbb0: the duel has a clock */
    int timeLimit;                  /* 0xbb4: of the duel, in frames; -1: none */
    /* 0xbb8: cleared when a duel starts; Ov002_StartScreenCommand sets it for the opponent's
     * Uria, Hamon or Raviel */
    int opponentSummonedUriaHamonOrRaviel;
    int duelists[2];               /* same pair in the wireless scenes */
    int deckIds[2];
    s8 nameLanguages[2];            /* 0xbcc: the two players, for a duel */
    char names[2][26];
    s8 deckNameLanguages[2];        /* 0xc02 */
    char deckNames[2][26];
    u32 random;                     /* 0xc38: the same on both consoles */
    int player;                     /* 0xc3c: 0 or 1, the place of this player in tables of two */
    int controls[2];                /* 0xc40: 0 this player, 1 the computer, 2 another console */
    int firstPlayer;                /* 0xc48: who begins the duel; from 2 on overlay 3 finds out */
    union {
        DeckCards decks[2];         /* 0xc4c: one per player in a duel */
        struct {
            char padc4c[0x108];
            int newCards;           /* 0xd54: copies received in a trade */
        };
    };
    int gameResult;             /* 0xe5c: of one game: 1 won, 2 lost, 3 drawn */
    union {
        char pade60[8];
        struct {
            char pade60Menu[4];
            unsigned paletteSwap : 1, aging : 1, : 30; /* aging also drives duel dialogue */
        };
    };
    u16 wifiExperience, experience, points;     /* 0xe68: before a duel, they come back after it */
    u16 pade6e;
} SharedState;                      /* 0xe70 bytes */
extern SharedState gSharedState;

#endif /* GAME_SHARED_SCENE_H_ */
