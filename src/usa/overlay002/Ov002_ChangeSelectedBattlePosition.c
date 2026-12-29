#include "../game/ov002_turn.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_selection.h"

void Ov002_ChangeSelectedBattlePosition(int action) {
    if (action != 8 && action != 9) {
        goto skip;
    }
    Ov002_QueueChangePosition(
            TURN.selectedPlayer, TURN.selectedArea + TURN.selectedIndex, 0, 0, 0, 0);
skip:
    TURN.selectionDone = 0;
}
