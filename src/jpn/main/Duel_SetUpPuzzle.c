#include "../game/scene.h"

void Duel_SetUpPuzzle(int puzzle, int level) {
    gSharedState.duelStep = 0;
    gSharedState.duelists[0] = 0;
    gSharedState.duelists[1] = 0x1b;
    gSharedState.player = 0;
    gSharedState.firstPlayer = 0;
    gSharedState.controls[0] = 0;
    gSharedState.controls[1] = 1;
    gSharedState.duelType = 3;
    gSharedState.puzzle = puzzle;
    gSharedState.unkb84 = 0x30;
    gSharedState.opponentLevel = level;
}
