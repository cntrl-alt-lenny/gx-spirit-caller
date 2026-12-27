#include "../game/ov002_turn.h"

void func_ov002_02259204(int filter) {
    DUEL.selectionKind = 7;
    DUEL.selectionFilter = filter;
    DUEL.actionRunning = 0;
    DUEL.selectionDone = 0;
    DUEL.selectionPlayer = DUEL_INFO.localPlayer;
    DUEL.selectionCard = 0;
}
