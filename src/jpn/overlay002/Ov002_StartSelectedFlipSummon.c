#include "../game/ov002_turn.h"
#include "../game/ov002_summon.h"

void Ov002_StartSelectedFlipSummon(void) {
    Ov002_StartFlipSummon(TURN.selectedPlayer, TURN.selectedArea + TURN.selectedIndex);
    TURN.selectionDone = 0;
}
