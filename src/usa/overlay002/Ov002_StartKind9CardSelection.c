#include "../game/ov002_turn.h"
#include "../game/ov002_field_selection.h"

void Ov002_StartKind9CardSelection(int filter) {
    DUEL.selectionKind = 9;
    DUEL.selectionFilter = filter;
    DUEL.actionRunning = 0;
    DUEL.selectionDone = 0;
    DUEL.selectionPlayer = DUEL_INFO.localPlayer;
    DUEL.selectionCard = 0;
}
