#include "../game/ov002_turn.h"
#include "../game/ov002_field_selection.h"

int Ov002_GetActiveSelectionKind(void) {
    return DUEL.selectionActive ? DUEL.selectionKind : 0;
}
