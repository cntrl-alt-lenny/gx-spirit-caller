#include "../game/ov002_turn.h"

extern int Ov002_QueueChangePosition(int player, int idx, int toggleFace, int minFlipKind, int sourceId,
        int other);

void Ov002_ChangeSelectedBattlePosition(int action) {
    if (action != 8 && action != 9) {
        goto skip;
    }
    Ov002_QueueChangePosition(
            TURN.selectedPlayer, TURN.selectedArea + TURN.selectedIndex, 0, 0, 0, 0);
skip:
    TURN.selectionDone = 0;
}
