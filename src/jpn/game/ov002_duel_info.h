#ifndef GAME_OV002_DUEL_INFO_H_
#define GAME_OV002_DUEL_INFO_H_

#include "deck_cards.h"

typedef struct {
    int randomSeed;
    int localPlayer;
    int playerType[2];
    int startingPlayer;             /* 0x10: as gSharedState.firstPlayer */
    union { char pad14[0x210]; DeckCards startingDecks[2]; };
    int winner;
    int result;
} Ov002DuelInfo;

extern Ov002DuelInfo gOv002_DuelInfo;

extern DeckCards gOv002_DuelInfo_StartingDecks[2];
extern DeckCards gOv002_DuelInfo_Player1StartingDeck[];

#endif
