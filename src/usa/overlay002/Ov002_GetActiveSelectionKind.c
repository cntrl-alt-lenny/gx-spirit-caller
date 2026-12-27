#include "../game/ov002_turn.h"

int Ov002_GetActiveSelectionKind(void) {
    return DUEL.selectionActive ? DUEL.selectionKind : 0;
}
