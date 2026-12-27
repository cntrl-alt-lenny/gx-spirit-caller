#include "../game/ov002_turn.h"

void Ov002_SelectPhase(int phase) {
    DUEL.selectionKind = 0;
    DUEL.selectedAction = phase + PHASE_ACTION_BASE;
}
