#include "../game/ov002_turn.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_selection.h"

void Ov002_ChangeSelectedBattlePosition(int action) {
    switch (action) {
    case 8:
    case 9:
        Ov002_QueueChangePosition(
                TURN.selectedPlayer, TURN.selectedArea + TURN.selectedIndex, 0, 0, 0, 0);
        break;
    }
    TURN.selectionDone = 0;
}
