#include "../game/scene.h"

extern int Duelist_ChooseDeck(int duelist, int unused);

/* Prepares gSharedState for a duel of the story against the computer. Duel_RunScene plays it. */
void Duel_SetUpStory(int duelist, int duelType, int value) {
    gSharedState.duelStep = 0;
    gSharedState.duelists[0] = 0;
    gSharedState.duelists[1] = duelist;
    gSharedState.deckIds[0] = 0;
    gSharedState.deckIds[1] = Duelist_ChooseDeck(duelist, 0);
    gSharedState.timedDuel = 0;
    gSharedState.timeLimit = -1;
    gSharedState.player = 0;
    gSharedState.firstPlayer = 2;
    gSharedState.controls[0] = 0;
    gSharedState.controls[1] = 1;
    gSharedState.random = 0;
    gSharedState.duelType = duelType;
    gSharedState.fieldBackground = value;
}
