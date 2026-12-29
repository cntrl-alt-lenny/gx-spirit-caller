#include "../game/ov002_turn.h"
#include "../game/ov002_ai.h"
#include "../game/ov002_field_selection.h"

void Ov002_StartKind7LocalSelection(Ov002AiFilter filter) {
    DUEL.selectionKind = 7;
    DUEL.selectionFilter = (int)filter;
    DUEL.actionRunning = 0;
    DUEL.selectionDone = 0;
    DUEL.selectionPlayer = DUEL_INFO.localPlayer;
    DUEL.selectionCard = 0;
}
