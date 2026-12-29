#include "../game/ov002_turn.h"
#include "../game/ov002_selection.h"

int Ov002_RunSelectedAction(void) {
    if (DUEL.actionRunning == 0) {
        return 0;
    }
    Ov002_DispatchSelectedAction();
    if (DUEL.selectionDone == 0) {
        DUEL.actionRunning = 0;
    }
    return 1;
}
