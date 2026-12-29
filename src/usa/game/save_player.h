#ifndef GAME_SAVE_PLAYER_H_
#define GAME_SAVE_PLAYER_H_

#include "game/types.h"

typedef struct {
    u16 level;                      /* shown from 1, saved from 0 */
    u16 rest;                       /* not 0: the spirit cannot be chosen */
    int points;
} SavedSpirit;

/* Separate addresses within gSave. The spirit at index zero is spirit 1. */
typedef struct {
    char pad00[0x52];
    u16 level;
    u32 experience;
    u16 wifiLevel;
    u16 pad5a;
    u32 wifiExperience;
    char pad60[0x20];
    SavedSpirit spiritStates[16];
} SavedPlayer;

struct NamedDeck;
/* One player. The array spelling preserves the generated address calculation. */
extern SavedPlayer data_0210586c[];      /* gSave + 0xa00 */
extern struct NamedDeck gSave_NamedDeck;   /* gSave + 0xb00 */

#endif
