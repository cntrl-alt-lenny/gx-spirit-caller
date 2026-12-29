#ifndef GAME_DUEL_PLAYERS_H_
#define GAME_DUEL_PLAYERS_H_

#include "game/types.h"

/* Labels inside gSharedState, addressed separately in Duel_RunScene. */
extern int gSharedState_DuelistIds[2];   /* the duelist, 0 for a human player */
extern int gDuelPlayerControls[2];       /* CONTROL_... */
extern s8 gSharedState_NameLanguages[2];
extern char gSharedState_PlayerNames[2][26];

extern int gSharedState_DeckIndices[2];

#endif /* GAME_DUEL_PLAYERS_H_ */
