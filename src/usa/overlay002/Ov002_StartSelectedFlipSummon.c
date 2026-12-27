#include "../game/ov002_turn.h"

extern void Ov002_StartFlipSummon(int player, int slot);

void Ov002_StartSelectedFlipSummon(void) {
    Ov002_StartFlipSummon(TURN.selectedPlayer, TURN.selectedArea + TURN.selectedIndex);
    TURN.selectionDone = 0;
}
