#include "../game/ov002_battle.h"
#include "../game/ov002_turn.h"

int Ov002_IsTargetPicked(void) {
    if (DUEL.selectionDone != 0 && DUEL.selectedAction == PICK_TARGET) {
        return 1;
    }
    return 0;
}
