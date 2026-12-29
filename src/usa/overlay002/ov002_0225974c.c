#include "../game/ov002_turn.h"
#include "../game/ov002_field_selection.h"

void Ov002_ClearSelectionAction(void) {
    DUEL.selectionKind = 0;
    DUEL.selectedAction = 0;
}
