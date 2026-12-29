#include "../game/story_events.h"
#include "../game/scene.h"

/* Prepares gSharedState for a duel puzzle, which the player begins. Duel_RunScene plays it. */
void Duel_SetUpPuzzle(int puzzle, int level) {
    gSharedState.duelStep = 0;
    gSharedState.duelists[0] = 0;
    gSharedState.duelists[1] = 27;
    gSharedState.player = 0;
    gSharedState.firstPlayer = 0;
    gSharedState.controls[0] = 0;
    gSharedState.controls[1] = 1;
    gSharedState.duelType = 3;
    gSharedState.puzzle = puzzle;
    gSharedState.fieldBackground = 48;
    gSharedState.opponentLevel = level;
}
