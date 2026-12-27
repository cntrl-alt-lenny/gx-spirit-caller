#include "../game/ov002_summon.h"

extern void Ov002_PrepareSummonChoice(int player, int copy, int choice, int options);

int Ov002_StartSelectedSummon(int normalOrSet, int special, int options) {
    Ov002_PrepareSummonChoice(TURN.selectedPlayer, TURN.selectedCopy,
            special ? CHOOSE_SPECIAL_SUMMON : normalOrSet, options);
    TURN.selectionDone = 0;
    return 1;
}
