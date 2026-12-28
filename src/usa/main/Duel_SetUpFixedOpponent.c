#include "../game/scene2d.h"

extern int Duelist_ChooseDeck(int duelist, int unused);

/* Set up a single duel with the computer controlling both decks. */
void Duel_SetUpFixedOpponent(int unused) {
    gSharedState.duelStep = 0;
    gSharedState.duelists[0] = 1;
    gSharedState.duelists[1] = 38;
    gSharedState.deckIds[0] = -1;
    gSharedState.deckIds[1] = Duelist_ChooseDeck(38, 0);
    gSharedState.timedDuel = 0;
    gSharedState.timeLimit = -1;
    gSharedState.random = 0;
    gSharedState.player = 0;
    gSharedState.firstPlayer = 2;
    gSharedState.controls[0] = 1;
    gSharedState.controls[1] = 1;
    gSharedState.duelType = 0;
    gSharedState.fieldBackground = 1;
}
