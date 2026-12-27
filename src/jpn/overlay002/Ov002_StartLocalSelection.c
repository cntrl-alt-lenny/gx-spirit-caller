#include "../game/ov002_turn.h"

void Ov002_StartLocalSelection(int kind) {
    DUEL.selectionKind = kind;
    DUEL.selectionFilter = 0;
    DUEL.actionRunning = 0;
    DUEL.selectionDone = 0;
    DUEL.selectionPlayer = DUEL_INFO.localPlayer;
    DUEL.selectionCard = 0;
}
